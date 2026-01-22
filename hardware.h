/*
 * hardware.h
 *
 *  Created on: Jan 13, 2026
 *      Author: admin
 */

#ifndef HARDWARE_H_
#define HARDWARE_H_

void init_hardware();
void GPIO_init();
void init_shift_registers();
void adc_init();
void buzzer_output_mode();
void set_led(unsigned char led_state);
void power_onoff_led(unsigned char enable_flag, unsigned char led_number);
void heater_control(unsigned char enable_flag);
unsigned char read_shift_reg_buttons(unsigned char button_bit);
unsigned char read_button_state(unsigned char button_number);
unsigned int read_sensors(const char* sensor_type);
void play_tone(unsigned int frequency, unsigned int duration);





#endif /* HARDWARE_H_ */
