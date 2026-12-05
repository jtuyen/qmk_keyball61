#pragma once

#ifdef RGBLIGHT_ENABLE
    #define RGBLIGHT_SLEEP
    #define RGBLIGHT_LAYERS
    #define RGBLIGHT_SPLIT
    #define RGBLIGHT_EFFECT_RAINBOW_SWIRL
#endif

// Both cutoffs use the same key/trackball activity clock.
#define KEYBALL_LIGHTING_IDLE_TIMEOUT 300000UL // underglow, ms (5 minutes)
#define KEYBALL_OLED_IDLE_TIMEOUT 60000UL       // OLEDs, ms (1 minute)
#define KEYBALL_OLED_FADE_DURATION 500UL        // ms, included in the OLED idle timeout
#define OLED_BRIGHTNESS 96
#define OLED_TIMEOUT 0 // Disable the driver's independent timeout and local key wake.

#define KEYBALL_OLED_SHIFT_INTERVAL 30000UL // ms between one-pixel steps on the secondary
#define KEYBALL_OLED_SHIFT_PIXELS 8         // maximum horizontal offset in either direction
#define SPLIT_TRANSACTION_IDS_USER KEYBALL_LIGHTING_SYNC

#define TAP_CODE_DELAY 6

#define POINTING_DEVICE_AUTO_MOUSE_ENABLE

#define COMBO_COUNT 17
#define COMBO_SHOULD_TRIGGER
#define LEADER_TIMEOUT 350
#define LEADER_PER_KEY_TIMEOUT
