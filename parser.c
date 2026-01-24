/*
 * parser.c
 *
 *  Created on: Jan 13, 2026
 *      Author: admin
 */
// TODD: check if invalid words came after command error will be raiesd
#include "string.h"
#include <ctype.h>
#include <stdio.h>
#include "parser.h"
#include "uart.h"
#include "hardware.h"
#include "config.h"
#define TRUE 1
#define FALSE 0

// ========== Device Maps ==========
unsigned int value = 0;

const DeviceMap led_map[] = {
    {"d1", 1}, {"d2", 2}, {"d3", 3}, {"d4", 4}, {"d5", 5},
    {"d6", 6}, {"d8", 8}, {"d9", 9}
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
void to_uppercase(char *str)
{
    while(*str)
    {
        *str = (char)toupper((unsigned char)*str);
        str++;
    }
}
unsigned char enable_disable_handler (unsigned char enable, const char *target, const char *device_id)
{
    if (strcmp(target, "led") == 0)
    {
        signed char led_number = device_string_to_number(device_id, led_map, sizeof(led_map)/sizeof(led_map[0]));
        if (led_number == -1)
        {
            UART_sendString(INVALID_LED_ID_ERR_MSG);
            return FALSE;
        }
        // Code to enable the LED with led_number
        power_onoff_led(enable, led_number);
        return TRUE;
    }
    else if (strcmp(target, "heater") == 0)
    {
        if (strcmp(device_id, "d7") != 0)
        {
            UART_sendString(UNKNOWN_ACTION_ERR_MSG);
            return FALSE;
        }
        heater_control(enable);
        return TRUE;
    }
    else 
    {
        UART_sendString(UNKNOWN_TARGET_ERR_MSG);
        return FALSE;
    }
}
// ========== Main Parsing and Handling Functions ==========
unsigned char handle_device_control(command_structure parsed_command)
{
    const char *action = parsed_command.parameters[0];
    const char *target = parsed_command.parameters[1];
    const char *device_id = parsed_command.parameters[2];

    if (strcmp(action, "enable") == 0)
    {
        // command : enable <target> <device_id>
        if (parsed_command.command_length > 3)
        {
            UART_sendString(UNKNOWN_ACTION_ERR_MSG);
            return FALSE;
        }
        return enable_disable_handler (TRUE, target, device_id);
    }
    //==============================================================================

    else if (strcmp(action, "disable") == 0)
    {
        // command : disable <target> <device_id>
        if (parsed_command.command_length > 3)
        {
            UART_sendString(UNKNOWN_ACTION_ERR_MSG);
            return FALSE;
        }
        return enable_disable_handler (FALSE, target, device_id);
    }

    //==============================================================================

    else if (strcmp(action, "read") == 0)
    {
        // command: read button <button_id>
        if (strcmp(target, "button") == 0)
        {
            if (parsed_command.command_length > 3)
            {
                UART_sendString(UNKNOWN_ACTION_ERR_MSG);
                return FALSE;
            }
            signed char button_number = device_string_to_number(device_id, button_map, sizeof(button_map)/sizeof(button_map[0]));
            if (button_number == -1)
            {
                UART_sendString(INVALID_BUTTON_ID_ERR_MSG);
                return FALSE;
            }
            unsigned char button_state = read_button_state(button_number);
            value = button_state;
            UART_printValue("State: ", button_state);
            return TRUE;
        }
        else if (strcmp(target, "ldr") == 0 || strcmp(target, "ntc") == 0 || strcmp(target, "pot") == 0)
        {
            // command: read <sensor type> 
            if (parsed_command.command_length > 2)
            {
                UART_sendString(UNKNOWN_ACTION_ERR_MSG);
                return FALSE;
            }
            unsigned int sensor_value = read_sensors(target);
            value = sensor_value;
            UART_printValue("Value: ", sensor_value);
            return TRUE;
        }
        else 
        {
            UART_sendString(UNKNOWN_TARGET_ERR_MSG);
            return FALSE;
        }
    }

    //==============================================================================

    else if (strcmp(action, "play") == 0)
    {
        // command: play buzzer <frequency> for <duration>
        if (parsed_command.command_length > 5)
        {
            UART_sendString(UNKNOWN_ACTION_ERR_MSG);
            return FALSE;
        }
        if (strcmp(target, "buzzer") != 0)
        {
            UART_sendString(UNKNOWN_TARGET_ERR_MSG);
            return FALSE;
        }
        unsigned int frequency = (unsigned int)atoi(parsed_command.parameters[2]);
        if (strcmp(parsed_command.parameters[3], "for") != 0)
        {
            UART_sendString(UNKNOWN_ACTION_ERR_MSG);
            return FALSE;
        }
        unsigned int duration = (unsigned int)atoi(parsed_command.parameters[4]);
        if (frequency == 0 || duration == 0)
        {
            UART_sendString(INVALID_FRE_DURA_ERR_MSG);
            return FALSE;
        }
        play_tone(frequency, duration);
        return TRUE;
    }
    else
    {
        UART_sendString(UNKNOWN_ACTION_ERR_MSG);
        return FALSE;
    }
}
command_structure parse_command(char *cmd)
{
    command_structure parsed_command;
    unsigned char index = 0;

    to_lowercase(cmd);
    char *token = strtok(cmd, " ");

    while (token != NULL && index < 6)
    {
        strcpy(parsed_command.parameters[index], token);
        index++;
        token = strtok(NULL, " ");
    }
    if (index > 0 && strcmp(parsed_command.parameters[index - 1], "-v") == 0)
    {
        parsed_command.verbose = 1;
        parsed_command.parameters[index - 1][0] = '\0'; // Remove -v from parameters
        index--;
    }
    else
    {
        parsed_command.verbose = 0;
    }
    parsed_command.command_length = index;
    return parsed_command;
}
void verbose_response_handler(command_structure parsed_command, unsigned char status)
{
    if (status) // Command succeeded
    {
        char *action = parsed_command.parameters[0];
        char *target = parsed_command.parameters[1];
        char *device_id = parsed_command.parameters[2];

        if (strcmp(action, "enable") == 0)
        {
            if (strcmp(target, "led") == 0)
            {
                to_uppercase(device_id);
                char buffer[30];
                sprintf(buffer, LED_ON_MSG, device_id);
                UART_sendString(buffer);
            }
            else if (strcmp(target, "heater") == 0)
            {
                UART_sendString(HEATER_ON_MSG);
            }
        }
        else if (strcmp(action, "disable") == 0)
        {
            if (strcmp(target, "led") == 0)
            {
                to_uppercase(device_id);
                char buffer[30];
                sprintf(buffer, LED_OFF_MSG, device_id);
                UART_sendString(buffer);
            }
            else if (strcmp(target, "heater") == 0)
            {
                UART_sendString(HEATER_OFF_MSG);
            }
        }
        else if (strcmp(action, "read") == 0)
        {
            if (strcmp(target, "button") == 0)
            {
                to_uppercase(device_id);
                char buffer[40];
                sprintf(buffer, READ_BUTTON_MSG, device_id, value ? "PRESSED" : "NOT PRESSED");
                UART_sendString(buffer);
            }
            else if (strcmp(target, "ldr") == 0 || strcmp(target, "ntc") == 0 || strcmp(target, "pot") == 0)
            {
                to_uppercase(target);
                UART_sendStringNoNewLine(target);
                UART_sendStringNoNewLine(READ_SENSOR_MSG);
                UART_sendInt(value);
                UART_sendString(""); // New line
            }
        }
        else if (strcmp(action, "play") == 0)
        {
            unsigned int frequency = (unsigned int)atoi(parsed_command.parameters[2]);
            unsigned int duration = (unsigned int)atoi(parsed_command.parameters[4]);
            UART_sendInt(frequency);
            UART_sendStringNoNewLine(" Hz tone played for ");
            UART_sendInt(duration);
            UART_sendString(" ms.");
        }
    }
}