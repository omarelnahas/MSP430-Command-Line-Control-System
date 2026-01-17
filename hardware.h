/*
 * hardware.h
 *
 *  Created on: Jan 13, 2026
 *      Author: admin
 */

#ifndef HARDWARE_H_
#define HARDWARE_H_
void GPIO_init();
void init_shift_registers();
void set_led(unsigned char led_state);
void power_onoff_led(unsigned char enable_flag, int led_number);
void heater_control(unsigned char enable_flag);





#endif /* HARDWARE_H_ */
