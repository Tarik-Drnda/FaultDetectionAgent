// ESP32 USB-Serial Bridge
// Povezivanje: ESP32 GPIO16(RX2) <- STM32 PA9(TX1)
//              ESP32 GPIO17(TX2) -> STM32 PA10(RX1)

#include <HardwareSerial.h>

// Definiraj Serial2 na UART2
HardwareSerial SerialSTM32(2);  // UART2

#define STM32_BAUD 115200
#define RX_PIN 16
#define TX_PIN 17

void setup() {
    // USB Serial (ka PC-u)
    Serial.begin(115200);
    
    // Hardware Serial2 (ka STM32)
    SerialSTM32.begin(STM32_BAUD, SERIAL_8N1, RX_PIN, TX_PIN);
    
    Serial.println("ESP32 Bridge Ready");
}

void loop() {
    // STM32 -> PC
    while (SerialSTM32.available()) {
        Serial.write(SerialSTM32.read());
    }
    
    // PC -> STM32 (ako treba slati komande)
    while (Serial.available()) {
        SerialSTM32.write(Serial.read());
    }
}