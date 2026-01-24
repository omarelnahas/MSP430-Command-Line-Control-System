#define NO_TEMPLATE_ISR
#define NO_TEMPLATE_UART

#include <templateEMP.h>
#include "uart.h"
#include "parser.h"
#include "hardware.h"



int main(void)
{
    initMSP();
    UART_init();
    init_hardware();
    UART_sendString("UART READY");


    while (1)
    {
        if (command_ready)
        {
            unsigned char status = 0;
            command_structure command = parse_command(rx_buffer);
            status = handle_device_control(command);
            if (command.verbose)
            {
                verbose_response_handler(command, status);
            }
            command_ready = 0;
            UART_flushRxBuffer();
        }
    }
}
