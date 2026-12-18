/**
 * Lab 10 scenario 4: toggle the LED from a GPIO interrupt driven by the
 * signal generator; the main loop sleeps in WFI between interrupts.
 */

#include "pico/stdlib.h"
#include "hardware/sync.h"  // __wfi()

#define LED_PIN 17  // external LED on GP17 (physical pin 22)
#define IRQ_PIN 15  // signal generator input on GP15 (0-3.3 V only!)

static void gpio_callback(uint gpio, uint32_t events) {
    (void)gpio;
    (void)events;
    gpio_xor_mask(1u << LED_PIN);
}

int main(void) {
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    gpio_init(IRQ_PIN);
    gpio_set_dir(IRQ_PIN, GPIO_IN);
    gpio_pull_down(IRQ_PIN);
    gpio_set_irq_enabled_with_callback(IRQ_PIN, GPIO_IRQ_EDGE_RISE, true,
                                       &gpio_callback);

    while (true) {
        __wfi();
    }
}
