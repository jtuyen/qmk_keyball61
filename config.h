#pragma once

#ifdef RGBLIGHT_ENABLE
    #define RGBLIGHT_SLEEP
    #define RGBLIGHT_LAYERS
    #define RGBLIGHT_SPLIT
    #define RGBLIGHT_EFFECT_RAINBOW_SWIRL
#endif

// A single key/trackball idle timer controls the OLEDs and underglow.
#define KEYBALL_LIGHTING_IDLE_TIMEOUT 300000UL // ms (5 minutes)
#define OLED_TIMEOUT 0 // Disable the driver's independent timeout and local key wake.
#define SPLIT_TRANSACTION_IDS_USER KEYBALL_LIGHTING_SYNC

#define TAP_CODE_DELAY 6

#define POINTING_DEVICE_AUTO_MOUSE_ENABLE

#define COMBO_COUNT 17
#define COMBO_SHOULD_TRIGGER
#define LEADER_TIMEOUT 350
#define LEADER_PER_KEY_TIMEOUT
