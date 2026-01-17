/*
 * config.h
 *
 *  Created on: Dec 22, 2025
 *      Author: Omar Elnahas
 */

#ifndef CONFIG_H_
#define CONFIG_H_
#include <msp430g2553.h>

// LED config
#define LED_D1  1
#define LED_D2  2
#define LED_D3  3
#define LED_D4  4
#define LED_D5  BIT4 // Port 1
#define LED_D6  BIT5 // Port 1

// Buttons config
#define PB5 BIT3 // Port 1
#define PB6 BIT0 // Port 1

// shift register config
#define S02 BIT0 // Port 2
#define S12 BIT1 // Port 2
#define CK  BIT4 // Port 2
#define CLR BIT5 // Port 2
#define SR2 BIT6 // Port 2

// Heater config
#define HEATER BIT6 // Port 1



#endif /* CONFIG_H_ */