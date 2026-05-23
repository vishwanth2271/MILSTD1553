#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"
#include "driver/gpio.h"

#define TXD_PIN 17
#define RXD_PIN 16
#define RTS_PIN 4

#define UART_PORT UART_NUM_1
#define BUF_SIZE 1024

void app_main(void)
{
    uart_config_t uart_config = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE
    };

    uart_driver_install(UART_PORT, BUF_SIZE, 0, 0, NULL, 0);
    uart_param_config(UART_PORT, &uart_config);

    uart_set_pin(
        UART_PORT,
        TXD_PIN,
        RXD_PIN,
        RTS_PIN,
        UART_PIN_NO_CHANGE
    );

    uart_set_mode(UART_PORT, UART_MODE_RS485_HALF_DUPLEX);

    while (1)
    {
        const char *msg = "CMD:RT1:HELLO\n";

        uart_write_bytes(UART_PORT, msg, strlen(msg));

        printf("Sent: %s", msg);

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}