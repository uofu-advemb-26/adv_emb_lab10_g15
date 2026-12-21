#include <hardware/gpio.h>
#include <stdio.h>

#include "FreeRTOS.h"
#include "projdefs.h"
#include "task.h"

#include "pico/stdlib.h"
#include "pico/multicore.h"
#include "pico/cyw43_arch.h"
#include "pico/stdlib.h"
#include "stdint.h"

bool on = false;

#define LED 10

#define MAIN_TASK_PRIORITY      ( tskIDLE_PRIORITY + 1UL )
#define BLINK_TASK_PRIORITY     ( tskIDLE_PRIORITY + 2UL )
#define MAIN_TASK_STACK_SIZE configMINIMAL_STACK_SIZE
#define BLINK_TASK_STACK_SIZE configMINIMAL_STACK_SIZE

int gpio_toggle(uint pin);

void blink_task(__unused void *params) {
    gpio_init(LED);
    gpio_set_dir(LED, GPIO_OUT);
    gpio_put(LED, 0);

    while (true) {
    vTaskDelay(pdMS_TO_TICKS(500));
    printf("Blinking LED on pin %d\n", LED);
    gpio_toggle(LED);
    }

    vTaskDelay(pdMS_TO_TICKS(500));
    printf("Blinking LED on pin %d\n", LED);

}

void main_task(__unused void *params) {
    xTaskCreate(blink_task, "BlinkThread",
                BLINK_TASK_STACK_SIZE, NULL, BLINK_TASK_PRIORITY, NULL);

    while(1){

    }
}


int gpio_toggle(uint pin) {
    if (gpio_get(pin)) {
        gpio_put(pin, 0);
    } else {
        gpio_put(pin, 1);
    }
    return 0;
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