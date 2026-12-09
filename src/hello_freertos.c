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

int count = 0;
bool on = false;

#define MAIN_TASK_PRIORITY      ( tskIDLE_PRIORITY + 1UL )
#define BLINK_TASK_PRIORITY     ( tskIDLE_PRIORITY + 2UL )
#define MAIN_TASK_STACK_SIZE configMINIMAL_STACK_SIZE
#define BLINK_TASK_STACK_SIZE configMINIMAL_STACK_SIZE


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

void gpio_interrupt(void *params) {
    gpio_init(GP15);
    gpio_set_dir(GP15, GPIO_IN);
    gpio_pull_down(GP15);
    gpio_set_irq_enabled_with_callback(GP15, GPIO_IRQ_EDGE_RISE, true, &gpio_interrupt);

    gpio_init(GP17);
    gpio_set_dir(GP17, GPIO_OUT);

    while (true) {
        tight_loop_contents();
    }
}

void main_task(__unused void *params) {
    xTaskCreate(blink_freertos, "BlinkThread",
                BLINK_TASK_STACK_SIZE, NULL, BLINK_TASK_PRIORITY, NULL);
}

int main( void )
{
    stdio_init_all();
    const char *rtos_name;
    rtos_name = "FreeRTOS";
    TaskHandle_t task;
    xTaskCreate(main_task, "MainThread",
                MAIN_TASK_STACK_SIZE, NULL, MAIN_TASK_PRIORITY, &task);
    vTaskStartScheduler();
    return 0;
}
