#ifndef GPIO_SHARED_H
#define GPIO_SHARED_H

#include <xparameters.h>
#include <xgpio.h>

#define LED_CHANNEL 1    // Channel number for the LED GPIO
#define LED_MASK 0x01    // Mask for the LED pin

// Declare the global GPIO instance
extern XGpio gpio;

// Helper functions for controlling the LED
//void led_on(void);
//void led_off(void);
//void led_toggle(void);


/*
// Turn the LED ON
void led_on(void) {
    XGpio_DiscreteWrite(&gpio, LED_CHANNEL, LED_MASK);
    xil_printf("LED ON\r\n");
}

// Turn the LED OFF
void led_off(void) {
    XGpio_DiscreteWrite(&gpio, LED_CHANNEL, 0x00);
    xil_printf("LED OFF\r\n");
}

// Toggle the LED state
void led_toggle(void) {
    static u8 led_state = 0; // Static variable to track LED state
    led_state ^= 1;         // Toggle the state

    if (led_state) {
        XGpio_DiscreteWrite(&gpio, LED_CHANNEL, LED_MASK);
        xil_printf("LED TOGGLED ON\r\n");
    } else {
        XGpio_DiscreteWrite(&gpio, LED_CHANNEL, 0x00);
        xil_printf("LED TOGGLED OFF\r\n");
    }
}*/

#endif // GPIO_SHARED_H
