/*
 * uart.h
 *
 *  Created on: Jan 11, 2026
 *      Author: admin
 */

#ifndef UART_H_
#define UART_H_

#define RX_BUFFER_SIZE 64

extern volatile char rx_buffer[RX_BUFFER_SIZE];
extern volatile unsigned int rx_index;
extern volatile unsigned char command_ready;

void UART_init();
void UART_sendChar(char c);
void UART_sendString(const char *str);



#endif /* UART_H_ */
