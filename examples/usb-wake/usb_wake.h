#ifndef USB_WAKE_H
#define USB_WAKE_H

#include <stdbool.h>
#include <stdint.h>

// Keep this state in retained memory across deep sleep. Clear it on cold boot.
struct usb_wake {
    bool waiting_for_power;
    uint8_t quick_checks_left;
};

// Call on a confirmed USB power loss when sleep on unplug is enabled.
// A battery-only startup or a host disconnect with VBUS high is not an unplug.
static inline void usb_wake_begin(struct usb_wake *state)
{
    state->waiting_for_power = true;
    state->quick_checks_left = 3;
}

// Call before the first sleep and on each wake, before starting LEDs or radio.
// Zero leaves sleep and wake decisions to the normal firmware path.
// Otherwise keep the hardware wake sources armed, set a timer for the
// returned interval and enter deep sleep. Recheck VBUS even on a USB edge.
static inline uint32_t usb_wake_delay_us(struct usb_wake *state,
                                        bool vbus_present, bool rear_button)
{
    if (!state->waiting_for_power)
        return 0;

    if (vbus_present || rear_button) {
        *state = (struct usb_wake){0};
        return 0;
    }

    if (state->quick_checks_left > 0) {
        --state->quick_checks_left;
        return 2000000;
    }
    return 16000000;
}

#endif
