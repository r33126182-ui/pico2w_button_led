#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"

#define BUTTON_PIN 15 //creates name for GPIO pin 15 instead of gpio_get(15)

int main() {
    stdio_init_all(); // initializes standard input/output

    if (cyw43_arch_init()) {
        return -1;
    } //this initializes the wireless chip system

    gpio_init(BUTTON_PIN); // preparies GPIO15 for use
    gpio_set_dir(BUTTON_PIN, GPIO_IN); // sets GPIO15 as an input pin
    gpio_pull_up(BUTTON_PIN); //activate's pico's internal pull-up resistor 

    while (true) {
        bool button_pressed = !gpio_get(BUTTON_PIN);
        if (button_pressed) {
            cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 1); // Turn on LED
        } else {
            cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 0); // Turn off LED
        }

        sleep_ms(100); //wait 100ms before repeating the loop
    }    
}