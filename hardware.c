/*
 * hardware.c
 *
 *  Created on: Jan 13, 2026
 *      Author: admin
 */
 #include "hardware.h"
 #include "config.h"


void GPIO_init()
{
    // Select I/O function
    P1SEL &= ~(LED_D5 | LED_D6 | HEATER);
    P1SEL2 &= ~(LED_D5 | LED_D6 | HEATER);
    // Configure leds as output
    P1DIR |= (LED_D5 | LED_D6 | HEATER);
    P1OUT &= ~(LED_D5 | LED_D6 | HEATER); // Turn off LEDs and Heater
}
void init_shift_registers()
{

    P2SEL &= ~(S02 | S12 | CLR | CK | SR2);
    P2SEL2 &= ~(S02 | S12 | CLR | CK | SR2);
    P2DIR |= (S02 | S12 | CLR | CK | SR2);
    // Clear both shift registers
    P2OUT &= ~CLR;
    __delay_cycles(100);
    P2OUT |= CLR;

    // Set register to shift mode (S1=0, S0=1)
    P2OUT &= ~(S12);
    P2OUT |= (S02);

    // Shift in 4 zeros to turn off all LEDs
    P2OUT &= ~SR2;
    int i;
    for (i = 0; i < 4; i++) {
        P2OUT &= ~CK;
        P2OUT |= CK;
    }
}
void set_led(unsigned char led_state)
{
    // Set SREG2 to serial shift mode (S1=0, S0=1)
    P2OUT &= ~S12;
    P2OUT |= S02;
    int i;
    for ( i = 4; i >= 1; i--) {
        P2OUT &= ~CK;
        // Check if the ith bit in led_state is set
        unsigned char position = 1 << (i - 1);

        if (led_state & position) 
        {
            P2OUT |= SR2;  // Turn on this LED
        } 
        else {
            P2OUT &= ~SR2;  // Turn off this LED
        }
        P2OUT |= CK;
    }
    P2OUT &= ~CK;
}
void power_onoff_led(unsigned char enable_flag, int led_number)
{
    unsigned char led_bit;
    static unsigned char led_state = 0; // To track the state of LEDs 1-4
    switch(led_number)
    {
        case 1:
            led_state = enable_flag ? (led_state | 0x01) : (led_state & ~0x01); // Update state with bitwise operations (0b0001)
            set_led(led_state);
            return;
        case 2:
            led_state = enable_flag ? (led_state | 0x02) : (led_state & ~0x02); // Update state with bitwise operations (0b0010)
            set_led(led_state);
            return;
        case 3:
            led_state = enable_flag ? (led_state | 0x04) : (led_state & ~0x04); // Update state with bitwise operations (0b0100)
            set_led(led_state);
            return;
        case 4:
            led_state = enable_flag ? (led_state | 0x08) : (led_state & ~0x08); // Update state with bitwise operations (0b1000)
            set_led(led_state);
            return;
        case 5:
            led_bit = LED_D5;
            break;
        case 6:
            led_bit = LED_D6;
            break;
        default:
            return; // Invalid LED number
    }
    if (enable_flag)
    {
        P1OUT |= led_bit; // Turn on LED
    }
    else
    {
        P1OUT &= ~led_bit; // Turn off LED
    }
}
void heater_control(unsigned char enable_flag)
{
    if (enable_flag)
    {
        P1OUT |= HEATER; // Turn on Heater
    }
    else
    {
        P1OUT &= ~HEATER; // Turn off Heater
    }
}

