/**
 * Copyright (c) 2022 Raspberry Pi (Trading) Ltd.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdio.h>

#include "FreeRTOS.h"
#include "task.h"

#include "pico/stdlib.h"
#include "pico/multicore.h"
#include "pico/cyw43_arch.h"
#include "pico/stdlib.h"
int count = 0;
bool on = false;

#define LED 10
#define MAIN_TASK_PRIORITY      ( tskIDLE_PRIORITY + 1UL )
#define BLINK_TASK_PRIORITY     ( tskIDLE_PRIORITY + 2UL )
#define MAIN_TASK_STACK_SIZE configMINIMAL_STACK_SIZE
#define BLINK_TASK_STACK_SIZE configMINIMAL_STACK_SIZE

int gpio_toggle(uint pin);


int main( void )
{
    stdio_init_all();
    gpio_init(LED);
    gpio_set_dir(LED, GPIO_OUT);
    gpio_put(LED, 0);

    while (true) {
        sleep_ms(500);
        gpio_toggle(LED);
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