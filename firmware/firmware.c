#include <stdio.h>
#include <string.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "hardware/uart.h"

// I2C defines
// This example will use I2C0 on GPIO8 (SDA) and GPIO9 (SCL) running at 400KHz.
// Pins can be changed, see the GPIO function select table in the datasheet for information on GPIO assignments
#define I2C_PORT i2c0
#define I2C_SDA  20
#define I2C_SCL  21

// UART defines
// By default the stdout UART is `uart0`, so we will use the second one
#define UART_ID uart0
#define BAUD_RATE 9600

// Use pins 4 and 5 for UART1
// Pins can be changed, see the GPIO function select table in the datasheet for information on GPIO assignments
#define UART_TX_PIN 0
#define UART_RX_PIN 1

typedef bool status_t;

typedef struct{
    char name[20];
    i2c_inst_t *port;
    uint8_t addr;
    uint8_t read;
    status_t status;
}check_i2c_t;

check_i2c_t mpu6050 = {
    .addr = 0x69,
    .name = "mpu6050",
    .port = i2c0,
    .read = 0x75,
    .status = false
};

check_i2c_t qmc5883l = {
    .addr = 0x0D,
    .name = "qmc5883l",
    .port = i2c0,
    .read = 0x0D,
    .status = false
};

check_i2c_t ds1307 = {
    .addr = 0x68,
    .name = "ds1307",
    .port = i2c0,
    .read = 0x00,
    .status = false
};

#define DEVICE_CANT 3
check_i2c_t* checkout_list[DEVICE_CANT] = {&mpu6050, &ds1307, &qmc5883l};

static inline status_t _read_i2c(i2c_inst_t *i2c_port, uint8_t addr, uint8_t dst){
    return i2c_read_blocking(i2c_port, addr, &dst, 1, false)>=0;
}

static status_t check_i2c(check_i2c_t* instance){
    instance->status = _read_i2c(instance->port, instance->addr, instance->read);
    return instance->status;
}

status_t check_list(void){

    // printf("Escanenado modulos...\n");

    for(int i=0; i<DEVICE_CANT; i++){
        check_i2c(checkout_list[i]);
    }
}

void print_diagnostic(){
    char buff[64];
    strcpy(buff,"=============================\n");
    uart_puts(uart0,buff);
    strcpy(buff,"          I2C DEVICES        \n");
    uart_puts(uart0,buff);    
    strcpy(buff,"=============================\n");
    uart_puts(uart0,buff);

    for(int i=0; i<DEVICE_CANT;i++){
        sprintf(buff,checkout_list[i]->status?"- %s OK \n":"- %s ERROR\n", checkout_list[i]->name);
        uart_puts(uart0,buff);
    }
}

int main()
{
    stdio_init_all();

    // I2C Initialisation. Using it at 400Khz.
    i2c_init(I2C_PORT, 400*1000);
    
    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);
    // For more examples of I2C use see https://github.com/raspberrypi/pico-examples/tree/master/i2c

    // Set up our UART
    uart_init(UART_ID, BAUD_RATE);
    // // Set the TX and RX pins by using the function select on the GPIO
    // // Set datasheet for more information on function select
    gpio_set_function(UART_TX_PIN, GPIO_FUNC_UART);
    gpio_set_function(UART_RX_PIN, GPIO_FUNC_UART);
    
    // Use some the various UART functions to send out data
    // In a default system, printf will also output via the default UART
    
    // Send out a string, with CR/LF conversions
    // uart_puts(UART_ID, " Hello, UART!\n");
    
    // For more examples of UART use see https://github.com/raspberrypi/pico-examples/tree/master/uart

    check_list();

    #define MAX_LEN 64
    char buffer[MAX_LEN];
    int index = 0;

    while (true) {
        // printf("Hello, world!\n");

        if (uart_is_readable(UART_ID)) {
            char c = uart_getc(UART_ID);

            if (c == '\n' || c == '\r') {
                // Fin de cadena detectado
                buffer[index] = '\0';  // Terminar la cadena
                
                if(strcmp(buffer, "diag")==0){
                    print_diagnostic();
                }

                uart_puts(UART_ID, buffer);

                // Reiniciar índice para la próxima cadena
                index = 0;
            } else {
                if (index < MAX_LEN - 1) {
                    buffer[index++] = c;
                } else {
                    // Buffer lleno, reiniciar para no desbordar
                    buffer[index] = '\0';
                    index = 0;
                }
            }
        }

        sleep_ms(100);
        // check_list();
    }
}
