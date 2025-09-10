#include "nrfx_gpiote.h"
#include "microbit_v2.h"

// button pressed since last iteration
//  0 means no button has been pressed
//  Otherwise set to BTN_A or BTN_B
uint8_t button_pressed;

// button press callback function
// you should not need to edit this, but you can if you want to
static void gpio_handler(nrfx_gpiote_pin_t pin, nrf_gpiote_polarity_t _unused) {
    // overwrite the current button pressed as this one
    // if multiple buttons have been pressed, only the most recent is saved
    button_pressed = (uint8_t)pin;
}

void buttons_init() {
    nrfx_gpiote_init();
    nrfx_gpiote_in_config_t in_config = NRFX_GPIOTE_CONFIG_IN_SENSE_LOTOHI(true); // high-accuracy mode
    nrfx_gpiote_in_init(BTN_A, &in_config, gpio_handler);
    nrfx_gpiote_in_event_enable(BTN_A, true); // enable interrupts for BTN_A
    nrfx_gpiote_in_init(BTN_B, &in_config, gpio_handler);
    nrfx_gpiote_in_event_enable(BTN_B, true); // enable interrupts for BTN_B
}

bool isButtonPressed() {
    return button_pressed != 0; 
}