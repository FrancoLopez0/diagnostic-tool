#include "communication.h"

void send(char *buffer){
    #ifdef UART_ON
        uart_puts(uart0, buffer);
    #else
        printf(buffer);
    #endif
}