/**
 * Lab 10 scenario 1: blink an external LED using sleep_ms (bare metal).
 */

#include "pico/stdlib.h"

#define LED_PIN 17  // external LED on GP17 (physical pin 22)

int main(void) {
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    while (true) {
        gpio_put(LED_PIN, 1);
        sleep_ms(500);
        gpio_put(LED_PIN, 0);
        sleep_ms(500);
    }
}
