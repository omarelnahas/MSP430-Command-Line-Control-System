/*
 * uart.c
 *
 *  Created on: Jan 11, 2026
 *      Author: admin
 */
#include <msp430g2553.h>
#include <uart.h>


volatile char rx_buffer[RX_BUFFER_SIZE];
volatile unsigned int rx_index = 0;
volatile unsigned char command_ready = 0;

void UART_init()
{
    // Configure UART pins
    P1SEL  |= (BIT1 | BIT2);  // P1.1 = RX, P1.2 = TX
    P1SEL2 |= (BIT1 | BIT2);

    UCA0CTL1 |= UCSSEL_2; // Clock from SMCLK, hold in reset

    // 9600 Baud rate
    // N = 1,000,000/9600 = 104.17
    UCA0BR0 = 104;
    UCA0BR1 = 0;
    UCA0MCTL = UCBRS0; // Modulation

    UCA0CTL1 &= ~UCSWRST; // Take USCI out of reset

    // Enable RX interrupt
    IE2 |= UCA0RXIE;
}
void UART_sendChar(char c)
{
    while (!(IFG2 & UCA0TXIFG)); // Wait for TX buffer ready
    UCA0TXBUF = c;
}
void UART_flushRxBuffer()
{
    memset((void*)rx_buffer, 0, RX_BUFFER_SIZE);  // Clear buffer
}
void UART_sendString(const char *str)
{
    while (*str)
    {
        UART_sendChar(*str++);
    }
    // send \r (CR)
    UART_sendChar(0x0D);
    // send \n (LF)
    UART_sendChar(0x0A);
}
void UART_sendStringNoNewLine(const char *str)
{
    while (*str)
    {
        UART_sendChar(*str++);
    }
}
void UART_sendInt(unsigned int value)
{
    char buf[10];
    int i = 0;

    if (value == 0)
    {
        UART_sendChar('0');
        return;
    }

    while (value > 0)
    {
        buf[i++] = (value % 10) + '0';
        value /= 10;
    }

    while (i > 0)
    {
        UART_sendChar(buf[--i]);
    }
}
void UART_printValue(const char *var_name, unsigned int value)
{
    UART_sendStringNoNewLine(var_name);
    UART_sendInt(value);
    UART_sendString(""); // New line
}

#pragma vector=USCIAB0RX_VECTOR
__interrupt void USCI0RX_ISR(void)
{
    char received = UCA0RXBUF;

    if (received == '\n' || received == '\r')   // End of command
    {
        rx_buffer[rx_index] = '\0';  // Null-terminate string
        rx_index = 0;
        command_ready = 1;
    }
    else
    {
        if (rx_index < RX_BUFFER_SIZE - 1)
        {
            rx_buffer[rx_index++] = received;
        }
    }
}



