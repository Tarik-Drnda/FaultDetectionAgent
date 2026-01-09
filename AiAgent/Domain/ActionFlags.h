#ifndef ACTION_FLAGS_H
#define ACTION_FLAGS_H

#include <stdint.h>

typedef enum {
    ACTION_NONE = 0,
    ACTION_SIGNAL_WARNING = 1 << 0,
    ACTION_ENTER_SAFE_MODE = 1 << 1,
    ACTION_RESET_ALLOWED = 1 << 2,
    ACTION_LOG_EVENT = 1 << 3
} ActionFlags;

#endif /* ACTION_FLAGS_H */
