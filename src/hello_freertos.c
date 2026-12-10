/**
 * Copyright (c) 2022 Raspberry Pi (Trading) Ltd.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#pragma GCC optimize ("O0")

#include <stdio.h>

#include "FreeRTOS.h"
#include "task.h"

#include "pico/stdlib.h"
#include "pico/multicore.h"
#include "pico/cyw43_arch.h"
#include "pico/sleep.h"
#include "hardware/sync.h"

int count = 0;
bool on = false;
volatile static bool awake;  //volatile because interrupt handler can change it

#define MAIN_TASK_PRIORITY      ( tskIDLE_PRIORITY + 1UL )
#define BLINK_TASK_PRIORITY     ( tskIDLE_PRIORITY + 2UL )
#define MAIN_TASK_STACK_SIZE configMINIMAL_STACK_SIZE
#define BLINK_TASK_STACK_SIZE configMINIMAL_STACK_SIZE

#define GP17 17 // LED output
#define GP15 15 // interrupt input
#define WAKE_GPIO 10 // dormant wake pin


void blink_sleep_ms(void *params) {
    gpio_init(GP17);
    gpio_set_dir(GP17, GPIO_OUT);

    while (true) {
        gpio_put(GP17, on);
        sleep_ms(500);
        gpio_put(GP17, !on);
        sleep_ms(500);
    }
}

void blink_freertos(void *params) {
    gpio_init(GP17);
    gpio_set_dir(GP17, GPIO_OUT);

    while (true) {
        gpio_put(GP17, on);
        vTaskDelay(500 / portTICK_PERIOD_MS);
        gpio_put(GP17, !on);
        vTaskDelay(500 / portTICK_PERIOD_MS);
    }
}

void busy_loop(void *params) {
    while(1) {
        uint32_t k;
        for (int i = 0; i < 30; i++) {
            uint32_t j = 0;
            j = ((~j >> i) + 1) * 27644437;
            k = j;
        }
    }
}

void gpio_callback(uint gpio, uint32_t events) {
    gpio_xor_mask(1u << GP17);
}

void gpio_interrupt(void *params) {
    gpio_init(GP17);
    gpio_set_dir(GP17, GPIO_OUT);

    gpio_init(GP15);
    gpio_set_dir(GP15, GPIO_IN);
    gpio_pull_down(GP15);
    gpio_set_irq_enabled_with_callback(GP15, GPIO_IRQ_EDGE_RISE, true, gpio_callback);

    while (true) {
        __wfi();
    }
}

static void alarm_sleep_callback(uint alarm_id) {
    printf("alarm woke us up\n");
    uart_default_tx_wait_blocking();
    awake = true;
    hardware_alarm_set_callback(alarm_id, NULL);
    hardware_alarm_unclaim(alarm_id);
}

void hello_sleep_alarm(void *params) {

    stdio_init_all();
    printf("Hello Alarm Sleep!\n");

    do {
        printf("Awake for 10 seconds\n");
        sleep_ms(1000 * 10);

        printf("Switching to XOSC\n");

        // Wait for the fifo to be drained so we get reliable output
        uart_default_tx_wait_blocking();

        // Set the crystal oscillator as the dormant clock source, UART will be reconfigured from here
        // This is only really necessary before sending the pico dormant but running from xosc while asleep saves power
        sleep_run_from_xosc();
        awake = false;

        // Go to sleep until the alarm interrupt is generated after 10 seconds
        printf("Sleeping for 10 seconds\n");
        uart_default_tx_wait_blocking();

        if (sleep_goto_sleep_for(10000, &alarm_sleep_callback)) {
            // Make sure we don't wake
            while (!awake) {
                printf("Should be sleeping\n");
            }
        }

        // Re-enabling clock sources and generators.
        sleep_power_up();
    } while(true);

}


void hello_dormant_gpio(void *params) {
    stdio_init_all();
    printf("Hello Dormant GPIO!\n");

    printf("Test starting in 10s\n");
    sleep_ms(10000);

    while(true) {
        printf("Switching to XOSC\n");
        uart_default_tx_wait_blocking();

        // Set the crystal oscillator as the dormant clock source, UART will be reconfigured from here
        // This is necessary before sending the pico into dormancy
        sleep_run_from_xosc();

        printf("Going dormant until GPIO %d goes edge high\n", WAKE_GPIO);
        uart_default_tx_wait_blocking();

        // Go to sleep until we see a high edge on GPIO 10
        sleep_goto_dormant_until_edge_high(WAKE_GPIO);

        // Re-enabling clock sources and generators.
        sleep_power_up();
        printf("Now awake for 10s\n");
        sleep_ms(1000 * 10);
    }

}



void main_task(__unused void *params) {
    //xTaskCreate(blink_freertos, "BlinkThread",BLINK_TASK_STACK_SIZE, NULL, BLINK_TASK_PRIORITY, NULL);
}

int main( void )
{
    blink_sleep_ms(NULL);

    return 0;


    // Get rid of scheduler????


    // stdio_init_all();
    // const char *rtos_name;
    // rtos_name = "FreeRTOS";
    // TaskHandle_t task;
    // xTaskCreate(main_task, "MainThread",
    //             MAIN_TASK_STACK_SIZE, NULL, MAIN_TASK_PRIORITY, &task);
    // vTaskStartScheduler();
    // return 0;
}
