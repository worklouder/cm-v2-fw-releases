#include "usb_wake.h"
#include <assert.h>

int main(void)
{
    struct usb_wake state = {0};

    // Normal battery startup and manual sleep do not enable automatic polling.
    assert(usb_wake_delay_us(&state, false, false) == 0);

    // The hub can return during any quick check or hours after the last one.
    usb_wake_begin(&state);
    for (int i = 0; i < 3; ++i)
        assert(usb_wake_delay_us(&state, false, false) == 2000000);
    for (int i = 0; i < 1800; ++i)
        assert(usb_wake_delay_us(&state, false, false) == 16000000);
    assert(usb_wake_delay_us(&state, true, false) == 0);
    assert(usb_wake_delay_us(&state, false, false) == 0);

    // A new unplug starts a fresh sequence. An early return cancels it.
    usb_wake_begin(&state);
    assert(usb_wake_delay_us(&state, false, false) == 2000000);
    assert(usb_wake_delay_us(&state, true, false) == 0);
    assert(!state.waiting_for_power);

    // The rear button can still start the device on battery.
    usb_wake_begin(&state);
    assert(usb_wake_delay_us(&state, false, true) == 0);
    assert(usb_wake_delay_us(&state, false, false) == 0);
    return 0;
}
