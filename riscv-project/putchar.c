#include "soc_uart.h"

void _putchar(char character) {
    uart_putc(character);
}
