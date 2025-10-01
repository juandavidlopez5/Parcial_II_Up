#include <stdint.h>
#include "printf.h"
#include "soc_emu_gpio.h"
#include "soc_uart.h"

__attribute__((section(".sdata"))) char wr_buffer[256] = "";

void delay(volatile uint32_t count) {
    while (count--) {
        __asm__ volatile("nop");
    }
}

void main(void) {
    volatile uint8_t sw_value = 1;

    emu_gpio_init();
    uart_init(115200); // Initialize UART

    emu_gpio_write_port(sw_value);
    sprintf_(wr_buffer, "GPIO State: 0x%08X\n\r", sw_value);
    uart_puts(wr_buffer); // Output gpio state
    uart_puts("Press u key to increment the counter\n");
    uart_puts("Press d key to decrement the counter\n");
    uart_puts("Press cntrl+a x to exit qemu\n");
    while (1) {
        while (uart_tstc())  // Check if data is available
        {
            char c = uart_getc();  // Read character
            if (c == 'u') {
                if (sw_value < 0xFF) sw_value++;  // Increment with clamp
            } else if (c == 'd') {
                if (sw_value > 0) sw_value--;  // Decrement with clamp
            }
            emu_gpio_write_port(sw_value);  // Write to LEDs
            sprintf_(wr_buffer, "GPIO State: 0x%08X\n\r", sw_value);
            uart_puts(wr_buffer); // Output gpio state
        }
    }
}
