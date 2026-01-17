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
    GPIO_init();
    init_shift_registers();
    UART_sendChar(0x0C);
    UART_sendString("UART READY");
    //char str[]= "LED ON";
    //to_lowercase(str);
    //UART_sendString(str);


    while (1)
    {
        if (command_ready)
        {
            command_structure x = parse_command(rx_buffer);
            handle_device_control(x);
            command_ready = 0;

        }
    }
}
