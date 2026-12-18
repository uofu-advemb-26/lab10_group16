/**
 * Lab 10 scenario 6: dormant demo, woken by a rising edge on a GPIO.
 * Based on pico-playground sleep/hello_dormant/hello_dormant_gpio.c
 * Copyright (c) 2020 Raspberry Pi (Trading) Ltd. SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdio.h>

#include "pico/stdlib.h"
#include "pico/sleep.h"

#define WAKE_GPIO 10  // drive GP10 high (0-3.3 V) to wake

int main(void) {
    stdio_init_all();
    printf("Hello Dormant GPIO!\n");

    printf("Test starting in 10s\n");
    sleep_ms(10000);

    while (true) {
        printf("Switching to XOSC\n");
        uart_default_tx_wait_blocking();

        // Dormant mode requires running from the crystal oscillator first.
        // UART is reconfigured from here.
        sleep_run_from_xosc();

        printf("Going dormant until GPIO %d goes edge high\n", WAKE_GPIO);
        uart_default_tx_wait_blocking();

        sleep_goto_dormant_until_edge_high(WAKE_GPIO);

        // Re-enable clock sources and generators.
        sleep_power_up();
        printf("Now awake for 10s\n");
        sleep_ms(1000 * 10);
    }
}
