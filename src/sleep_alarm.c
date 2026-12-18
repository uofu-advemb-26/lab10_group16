/**
 * Lab 10 scenario 5: sleep demo, woken by a timer alarm.
 * Based on pico-playground sleep/hello_sleep/hello_sleep_alarm.c
 * Copyright (c) 2020 Raspberry Pi (Trading) Ltd. SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdio.h>

#include "pico/stdlib.h"
#include "pico/sleep.h"

static volatile bool awake;  // set from the alarm interrupt

static void alarm_sleep_callback(uint alarm_id) {
    printf("alarm woke us up\n");
    uart_default_tx_wait_blocking();
    awake = true;
    hardware_alarm_set_callback(alarm_id, NULL);
    hardware_alarm_unclaim(alarm_id);
}

int main(void) {
    stdio_init_all();
    printf("Hello Alarm Sleep!\n");

    while (true) {
        printf("Awake for 10 seconds\n");
        sleep_ms(1000 * 10);

        printf("Switching to XOSC\n");
        uart_default_tx_wait_blocking();

        // Run from the crystal oscillator while asleep to save power.
        // UART is reconfigured from here.
        sleep_run_from_xosc();
        awake = false;

        printf("Sleeping for 10 seconds\n");
        uart_default_tx_wait_blocking();

        if (sleep_goto_sleep_for(10000, &alarm_sleep_callback)) {
            // Should not get here until the alarm fires
            while (!awake) {
                printf("Should be sleeping\n");
            }
        }

        // Re-enable clock sources and generators.
        sleep_power_up();
    }
}
