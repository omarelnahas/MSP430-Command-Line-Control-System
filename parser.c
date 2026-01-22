/*
 * parser.c
 *
 *  Created on: Jan 13, 2026
 *      Author: admin
 */

#include "string.h"
#include "ctype.h"
#include "stdio.h"
#include "parser.h"
#include "uart.h"
#include "hardware.h"
#define TRUE 1
#define FALSE 0

UNKNOWN_ACTION_ERR_MSG = "ERROR Unknown Command: Please check your command. ";
UNKNOWN_TARGET_ERR_MSG = "ERROR Unknown Target: Please check your target device. ";
INVALID_LED_ID_ERR_MSG = "ERROR Invalid LED ID: Please renter command. ";
INVALID_BUTTON_ID_ERR_MSG = "ERROR Invalid Button ID: Please renter command. ";
INVALID_FRE_DURA_ERR_MSG = "ERROR Invalid Frequency or Duration: Please renter command. ";

const DeviceMap led_map[] = {
    {"d1", 1}, {"d2", 2}, {"d3", 3}, {"d4", 4}, {"d5", 5},
    {"d6", 6}
};

const DeviceMap button_map[] = {
    {"pb1", 1}, {"pb2", 2}, {"pb3", 3}, {"pb4", 4}, 
    {"pb5", 5}, {"pb6", 6}
};

// ========== Helper Functions ==========
int device_string_to_number(const char *device_str, const DeviceMap *device_map, unsigned char map_size)
{
    unsigned int i;
    for (i = 0 ; i < map_size ; i++) {
        if (strcmp(device_map[i].name, device_str) == 0)
            return device_map[i].value;
    }
    return -1;
}

void to_lowercase(char *str)
{
    while(*str)
    {
        *str = (char)tolower((unsigned char)*str);
        str++;
    }
}
void enable_disable_handler (unsigned char enable, const char *target, const char *device_id)
{
    if (strcmp(target, "led") == 0)
    {
        signed char led_number = device_string_to_number(device_id, led_map, sizeof(led_map)/sizeof(led_map[0]));
        if (led_number == -1)
        {
            UART_sendString(INVALID_LED_ID_ERR_MSG);
            return;
        }
        // Code to enable the LED with led_number
        power_onoff_led(enable, led_number);
        
    }
    else if (strcmp(target, "heater") == 0)
    {
        if (strcmp(device_id, "d7") != 0)
        {
            UART_sendString(UNKNOWN_ACTION_ERR_MSG);
            return;
        }
        heater_control(enable);
    }
    else 
    {
        UART_sendString(UNKNOWN_TARGET_ERR_MSG);
        return;
    }
}
// ========== Main Parsing and Handling Functions ==========
void handle_device_control(command_structure parsed_command)
{
    const char *action = parsed_command.parameters[0];
    const char *target = parsed_command.parameters[1];
    const char *device_id = parsed_command.parameters[2];

    if (strcmp(action, "enable") == 0)
    {
        enable_disable_handler (TRUE, target, device_id);
        return;
    }
    //==============================================================================

    else if (strcmp(action, "disable") == 0)
    {
        enable_disable_handler (FALSE, target, device_id);
        return;
    }

    //==============================================================================

    else if (strcmp(action, "read") == 0)
    {
        if (strcmp(target, "button") == 0)
        {
            signed char button_number = device_string_to_number(device_id, button_map, sizeof(button_map)/sizeof(button_map[0]));
            if (button_number == -1)
            {
                UART_sendString(INVALID_BUTTON_ID_ERR_MSG);
                return;
            }
            unsigned char button_state = read_button_state(button_number);
            if (button_state == 0)
            {
                UART_sendString("Button is NOT pressed.");
            }
            else
            {
                UART_sendString("Button is pressed.");
            }
            return;
        }
        else if (strcmp(target, "ldr") == 0 || strcmp(target, "ntc") == 0 || strcmp(target, "pot") == 0)
        {
            unsigned int sensor_value = read_sensors(target);
            char buffer[30];
            sprintf(buffer, "%s Value: %d", target, sensor_value);
            UART_sendString(buffer);
            return;
        }
        else 
        {
            UART_sendString(UNKNOWN_TARGET_ERR_MSG);
            return;
        }
    }

    //==============================================================================

    else if (strcmp(action, "play") == 0)
    {
        // command: play tone <frequency> for <duration>
        if (strcmp(target, "buzzer") != 0)
        {
            UART_sendString(UNKNOWN_TARGET_ERR_MSG);
            return;
        }
        unsigned int frequency = (unsigned int)atoi(parsed_command.parameters[2]);
        if (strcmp(parsed_command.parameters[3], "for") != 0)
        {
            UART_sendString(UNKNOWN_ACTION_ERR_MSG);
            return;
        }
        unsigned int duration = (unsigned int)atoi(parsed_command.parameters[4]);
        if (frequency == 0 || duration == 0)
        {
            UART_sendString(INVALID_FRE_DURA_ERR_MSG);
            return;
        }
        play_tone(frequency, duration);
        return;
    }
    else
    {
        UART_sendString(UNKNOWN_ACTION_ERR_MSG);
        return;
    }
}

command_structure parse_command(char *cmd)
{
    command_structure parsed_command;
    unsigned char index = 0;

    to_lowercase(cmd);
    char *token = strtok(cmd, " ");

    while (token != NULL && index < 5)
    {
        strcpy(parsed_command.parameters[index], token);
        index++;
        token = strtok(NULL, " ");
    }
    return parsed_command;
}




