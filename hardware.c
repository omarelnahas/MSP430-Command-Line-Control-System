/*
 * hardware.c
 *
 *  Created on: Jan 13, 2026
 *      Author: admin
 */
 #include "hardware.h"
 #include "config.h"

volatile unsigned int millis = 0;

void GPIO_init()
{
    // Select I/O function
    P1SEL &= ~(LED_D5 | LED_D6 | HEATER);
    P1SEL2 &= ~(LED_D5 | LED_D6 | HEATER);
    // Configure leds as output
    P1DIR |= (LED_D5 | LED_D6 | HEATER);
    P1OUT &= ~(LED_D5 | LED_D6 | HEATER); // Turn off LEDs and Heater
    // Configure Port 3 Buttons as input
    P3SEL &= ~(PB5 | PB6);
    P3SEL2 &= ~(PB5 | PB6);
    P3DIR &= ~(PB5 | PB6);
    // Set D8 and D9 as output
    P3DIR |= (LED_D8 | LED_D9); 
    P3OUT &= ~(LED_D8 | LED_D9); // Turn off D8 and D9
    // Enable pull-up resistors on Port 3 buttons
    P3REN |= (PB5 | PB6);
    P3OUT |= (PB5 | PB6);
}
void adc_init()
{
    ADC10CTL0 = ADC10ON | ADC10SHT_2;  // ADC on, 16x sample+hold
    ADC10AE0 |= U_LDR | U_NTC | U_POT; // Enable P1.0, P1.3, P1.7 as analog input
}
void init_shift_registers()
{

    P2SEL &= ~(S02 | S12 | CLR | CK | SR2 | S01 | S11 | QD1);
    P2SEL2 &= ~(S02 | S12 | CLR | CK | SR2 | S01 | S11 | QD1);
    P2DIR |= (S02 | S12 | CLR | CK | SR2 | S01 | S11);
    P2DIR &= ~QD1;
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
void buzzer_output_mode()
{
    P3SEL  |= BUZZER;
    P3SEL2 &= ~BUZZER;
    P3DIR  |= BUZZER;
    // Timer_A0 configuration for buzzer
    TA0CCTL2 = OUTMOD_3;
    TA0CTL = TASSEL_2 + MC_1;
    // Timer_A1 configuration for millis counter
    TA1CCR0 = 1000 - 1;        // 1ms period (1000 cycles at 1MHz)
    TA1CCTL0 = CCIE;           // Enable CCR0 interrupt
    TA1CTL = TASSEL_2 + MC_1;  // SMCLK, Up mode
}
void init_hardware()
{
    GPIO_init();
    init_shift_registers();
    adc_init();
    buzzer_output_mode();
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
void power_onoff_led(unsigned char enable_flag, unsigned char led_number)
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
        case 8:
            led_bit = LED_D8;
            break;
        case 9:
            led_bit = LED_D9;
            break;
        default:
            return; // Invalid LED number
    }
    if (enable_flag)
    {
        if (led_number == 5 || led_number == 6)
            P1OUT |= led_bit; // Turn on LED
        else
            P3OUT |= led_bit; // Turn on LED
    }
    else
    {
        if (led_number == 5 || led_number == 6)
            P1OUT &= ~led_bit; // Turn off LED
        else
            P3OUT &= ~led_bit; // Turn off LED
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
unsigned char read_shift_reg_buttons(unsigned char button_bit)
{
    // Set SREG1 to parallel load mode (S1=1, S0=1)
    P2OUT |= (S11 | S01);
    // set SERG2 input as don't care
    P2OUT &= ~(S02 | S12);

    // Clock to load parallel inputs
    P2OUT &= ~CK;
    P2OUT |= CK;

    // Switch to shift mode (S1=0, S0=1)
    P2OUT &= ~S11;
    P2OUT |= S01;

    // Shift out 4 bits to read button states
    unsigned char button_states = 0;
    int i;
    for (i = 4; i >= 1; i--) {
        P2OUT &= ~CK;
        // Read the QD1 pin
        if (P2IN & QD1) {
            button_states |= (1 << (i - 1));
        }
        P2OUT |= CK;
    }
    P2OUT &= ~CK;

    // Check if the specified button is pressed (active low)
    if (button_states & button_bit) {
        return 1; // Button is not pressed
    } else {
        return 0; // Button is pressed
    }
}
unsigned char read_button_state(unsigned char button_number)
{
    unsigned char button_bit;
    switch(button_number)
    {
        case 1:
            return read_shift_reg_buttons(PB1);
        case 2:
            return read_shift_reg_buttons(PB2);
        case 3:
            return read_shift_reg_buttons(PB3);
        case 4:
            return read_shift_reg_buttons(PB4);
        case 5:
            button_bit = PB5;
            break;
        case 6:
            button_bit = PB6;
            break;
        default:
            return; // Invalid button number
    }
    if (P3IN & button_bit)
    {
        return 0; // Button is not pressed
    }
    else
    {
        return 1; // Button is pressed
    }
}
unsigned int read_sensors(const char* sensor_type)
{
    unsigned int channel = 0;
    
    if (strcmp(sensor_type, "ldr") == 0)
    {
        channel = INCH_0; // Use channel 0 (P1.0)
    }
    else if (strcmp(sensor_type, "ntc") == 0)
    {
        channel = INCH_3; // Use channel 3 (P1.3)
    }
    else if (strcmp(sensor_type, "pot") == 0)
    {
        channel = INCH_7; // Use channel 7 (P1.7)
    }
    else
    {
        return 0; // Invalid sensor type
    }
    
    // Disable conversion before changing channel
    ADC10CTL0 &= ~ENC;
    __delay_cycles(100);
    
    // Clear INCH bits (15-12) and set new channel
    ADC10CTL1 = (ADC10CTL1 & 0x0FFF) | channel;
    __delay_cycles(100);  // Wait for channel to settle
    
    // Enable and start conversion
    ADC10CTL0 |= ENC | ADC10SC;
    __delay_cycles(1000);
    while (ADC10CTL0 & ADC10BUSY);  // Wait for completion
    
    unsigned int result = ADC10MEM;
    ADC10CTL0 &= ~ENC;
    
    return result;
}
void play_tone(unsigned int frequency, unsigned int duration)
{
    if (frequency == 0)
    {
        // Silence
        TA0CCR2 = 0;
    }
    else
    {
        unsigned int period = 1000000 / frequency; // in microseconds
        TA0CCR2 = period / 2; // 50% duty cycle
        TA0CCR0 = period - 1;
    }

    // Wait for the specified duration
    unsigned int start = millis;
    while (millis - start < duration);

    // Stop the tone
    TA0CCR2 = 0;
}

/* --------------------------------------------------------- */
/* Interrupts                                                 */
/* --------------------------------------------------------- */
#pragma vector=TIMER1_A0_VECTOR
__interrupt void Timer_A0_ISR(void)
{
    millis++;
}

