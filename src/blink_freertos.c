/**
 * Lab 10 scenario 2: blink an external LED from a FreeRTOS task.
 */

#include "FreeRTOS.h"
#include "task.h"

#include "pico/stdlib.h"

#define LED_PIN 17  // external LED on GP17 (physical pin 22)

#define BLINK_TASK_PRIORITY   (tskIDLE_PRIORITY + 1UL)
#define BLINK_TASK_STACK_SIZE configMINIMAL_STACK_SIZE

static void blink_task(__unused void *params) {
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    while (true) {
        gpio_put(LED_PIN, 1);
        vTaskDelay(pdMS_TO_TICKS(500));
        gpio_put(LED_PIN, 0);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
    // A task must never return; this loop never exits.
}

int main(void) {
    xTaskCreate(blink_task, "Blink", BLINK_TASK_STACK_SIZE,
                NULL, BLINK_TASK_PRIORITY, NULL);
    vTaskStartScheduler();

    // Only reached if the scheduler couldn't start (e.g. out of heap).
    while (true) {
        tight_loop_contents();
    }
}
