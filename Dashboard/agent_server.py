from flask import Flask, render_template, request, jsonify
from flask_socketio import SocketIO, emit
from flask_cors import CORS
import serial
import serial.tools.list_ports
import threading
import time
import json
from datetime import datetime

app = Flask(__name__)
app.config['SECRET_KEY'] = 'stm32-agent-secret'
CORS(app)
socketio = SocketIO(app, cors_allowed_origins="*")

# Global variables
serial_port = None
serial_thread = None
running = False
connected = False

# Statistics
stats = {
    'total_ticks': 0,
    'normal_count': 0,
    'warning_count': 0,
    'critical_count': 0,
    'current_state': 'DISCONNECTED',
    'temperature': 0,
    'voltage': 0,
    'last_update': None,
    'learning_stats': {
        'threshold_adjustments': 0,
        'baseline_temp': 0,
        'baseline_voltage': 0
    }
}

# History buffers
temperature_history = []
voltage_history = []
state_history = []
log_buffer = []
MAX_HISTORY = 100
MAX_LOGS = 200

def list_serial_ports():
    """List all available COM ports"""
    ports = serial.tools.list_ports.comports()
    return [{'port': p.device, 'description': p.description} for p in ports]

def parse_agent_message(line):
    """Parse message from STM32 agent"""
    try:
        # Expected format: [Tick 123] State: WARNING | Temp: 45.2 C | Voltage: 3.3 V | Actions: 0x09
        
        # Extract tick number
        if '[Tick' in line:
            tick = int(line.split('[Tick')[1].split(']')[0].strip())
            stats['total_ticks'] = tick
            
        # Extract state
        if 'State:' in line:
            state = line.split('State:')[1].split('|')[0].strip()
            stats['current_state'] = state
            
            # Update state counters
            if state == 'NORMAL':
                stats['normal_count'] += 1
            elif state == 'WARNING':
                stats['warning_count'] += 1
            elif state == 'CRITICAL':
                stats['critical_count'] += 1
                
            state_history.append({
                'timestamp': datetime.now().strftime('%H:%M:%S'),
                'state': state
            })
            if len(state_history) > MAX_HISTORY:
                state_history.pop(0)
        
        # Extract temperature
        if 'Temp:' in line:
            temp_str = line.split('Temp:')[1].split('C')[0].strip()
            temp = float(temp_str)
            stats['temperature'] = temp
            
            temperature_history.append({
                'timestamp': datetime.now().strftime('%H:%M:%S'),
                'value': temp
            })
            if len(temperature_history) > MAX_HISTORY:
                temperature_history.pop(0)
        
        # Extract voltage
        if 'Voltage:' in line:
            volt_str = line.split('Voltage:')[1].split('V')[0].strip()
            voltage = float(volt_str)
            stats['voltage'] = voltage
            
            voltage_history.append({
                'timestamp': datetime.now().strftime('%H:%M:%S'),
                'value': voltage
            })
            if len(voltage_history) > MAX_HISTORY:
                voltage_history.pop(0)
        
        stats['last_update'] = datetime.now().strftime('%Y-%m-%d %H:%M:%S')
        
        return True
    except Exception as e:
        print(f"Parse error: {e}")
        return False

def serial_reader():
    """Background thread to read serial data"""
    global running, connected, serial_port
    
    while running:
        try:
            if serial_port and serial_port.is_open:
                if serial_port.in_waiting > 0:
                    line = serial_port.readline().decode('utf-8', errors='ignore').strip()
                    if line:
                        # Add to log buffer
                        log_entry = {
                            'timestamp': datetime.now().strftime('%H:%M:%S'),
                            'message': line
                        }
                        log_buffer.append(log_entry)
                        if len(log_buffer) > MAX_LOGS:
                            log_buffer.pop(0)
                        
                        # Parse and update stats
                        if parse_agent_message(line):
                            # Emit update to all connected clients
                            socketio.emit('agent_update', {
                                'stats': stats,
                                'log': log_entry,
                                'temp_history': temperature_history[-20:],
                                'volt_history': voltage_history[-20:],
                                'state_history': state_history[-10:]
                            })
        except Exception as e:
            print(f"Serial read error: {e}")
            connected = False
            time.sleep(1)
        
        time.sleep(0.01)

# Routes
@app.route('/')
def index():
    return render_template('dashboard.html')

@app.route('/api/ports')
def get_ports():
    """Get list of available COM ports"""
    return jsonify(list_serial_ports())

@app.route('/api/connect', methods=['POST'])
def connect():
    """Connect to STM32 via selected COM port"""
    global serial_port, serial_thread, running, connected
    
    data = request.json
    port = data.get('port')
    baud = data.get('baud', 115200)
    
    try:
        # Close existing connection
        if serial_port and serial_port.is_open:
            serial_port.close()
        
        # Open new connection
        serial_port = serial.Serial(port, baud, timeout=1)
        connected = True
        
        # Start reader thread
        if not running:
            running = True
            serial_thread = threading.Thread(target=serial_reader, daemon=True)
            serial_thread.start()
        
        return jsonify({'success': True, 'message': f'Connected to {port}'})
    except Exception as e:
        return jsonify({'success': False, 'message': str(e)})

@app.route('/api/disconnect', methods=['POST'])
def disconnect():
    """Disconnect from STM32"""
    global serial_port, connected
    
    try:
        if serial_port and serial_port.is_open:
            serial_port.close()
        connected = False
        stats['current_state'] = 'DISCONNECTED'
        return jsonify({'success': True, 'message': 'Disconnected'})
    except Exception as e:
        return jsonify({'success': False, 'message': str(e)})

@app.route('/api/command', methods=['POST'])
def send_command():
    """Send command to STM32"""
    global serial_port
    
    data = request.json
    command = data.get('command')
    
    try:
        if serial_port and serial_port.is_open:
            # Send command (you can define protocol)
            serial_port.write(f"{command}\r\n".encode())
            return jsonify({'success': True, 'message': f'Command sent: {command}'})
        else:
            return jsonify({'success': False, 'message': 'Not connected'})
    except Exception as e:
        return jsonify({'success': False, 'message': str(e)})

@app.route('/api/stats')
def get_stats():
    """Get current statistics"""
    return jsonify({
        'stats': stats,
        'connected': connected,
        'temp_history': temperature_history[-50:],
        'volt_history': voltage_history[-50:],
        'state_history': state_history[-20:],
        'logs': log_buffer[-100:]
    })

@app.route('/api/reset', methods=['POST'])
def reset_stats():
    """Reset statistics"""
    global stats, temperature_history, voltage_history, state_history, log_buffer
    
    stats['total_ticks'] = 0
    stats['normal_count'] = 0
    stats['warning_count'] = 0
    stats['critical_count'] = 0
    temperature_history = []
    voltage_history = []
    state_history = []
    log_buffer = []
    
    return jsonify({'success': True, 'message': 'Statistics reset'})

if __name__ == '__main__':
    print("=" * 60)
    print("STM32 Fault Detection Agent - Web Dashboard")
    print("=" * 60)
    print("\nStarting server...")
    print("Open browser at: http://localhost:5000")
    print("\nPress Ctrl+C to stop")
    print("=" * 60)
    
    socketio.run(app, host='0.0.0.0', port=5000, debug=True, allow_unsafe_werkzeug=True)