/*
 * parser.c
 *
 *  Created on: Jan 13, 2026
 *      Author: admin
 */

#include "string.h"
#include "ctype.h"
#include <stdbool.h>
#include "parser.h"
#include "uart.h"
#include "hardware.h"
#define TRUE 1
#define FALSE 0

UNKNOWN_ACTION_ERR_MSG = "ERROR Unknown Command: Please check your command. ";
UNKNOWN_TARGET_ERR_MSG = "ERROR Unknown Target: Please check your target device. ";
INVALID_LED_ID_ERR_MSG = "ERROR Invalid LED ID: Please renter command. ";

typedef struct {
    const char *name;
    int value;
} DeviceMap;

const DeviceMap device_map[] = {
    {"d1", 1}, {"d2", 2}, {"d3", 3}, {"d4", 4}, {"d5", 5},
    {"d6", 6}
};

// ========== Helper Functions ==========
int device_string_to_number(const char *device_str)
{
    unsigned int i;
    for (i = 0 ; i < 9; i++) {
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
// ========== Main Parsing and Handling Functions ==========
void handle_device_control(command_structure parsed_command)
{
    const char *action = parsed_command.parameters[0];
    const char *target = parsed_command.parameters[1];
    const char *device_id = parsed_command.parameters[2];

    if (strcmp(action, "enable") == 0)
    {
        if (strcmp(target, "led") == 0)
        {
            int led_number = device_string_to_number(device_id);
            if (led_number == -1)
            {
                UART_sendString(INVALID_LED_ID_ERR_MSG);
                return;
            }
            // Code to enable the LED with led_number
            power_onoff_led(TRUE, led_number);
            
        }
        else if (strcmp(target, "heater") == 0)
        {
            if (strcmp(device_id, "d7") != 0)
            {
                UART_sendString(UNKNOWN_ACTION_ERR_MSG);
                return;
            }
            heater_control(TRUE);
        }
        else 
        {
            UART_sendString(UNKNOWN_TARGET_ERR_MSG);
            return;
        }

    //==============================================================================

    }
    else if (strcmp(action, "disable") == 0)
    {
        if (strcmp(target, "led") == 0)
        {
            int led_number = device_string_to_number(device_id);
            if (led_number == -1)
            {
                UART_sendString(INVALID_LED_ID_ERR_MSG);
                return;
            }
            // Code to enable the LED with led_number
            power_onoff_led(FALSE, led_number);
            return;
        }
        else if (strcmp(target, "heater") == 0)
        {
            if (strcmp(device_id, "d7") != 0)
            {
                UART_sendString(UNKNOWN_ACTION_ERR_MSG);
                return;
            }
            heater_control(FALSE);
        }
        else 
        {
            UART_sendString(UNKNOWN_TARGET_ERR_MSG);
            return;
        }
    }

    //==============================================================================

    else if (strcmp(action, "read") == 0)
    {
        // command for button
    }

    //==============================================================================

    else if (strcmp(action, "play") == 0)
    {
        // command for temperature sensor
    }

    else
    {
        UART_sendString(UNKNOWN_ACTION_ERR_MSG);
        return;
    }
    // action contains "enable" or "disable" for use in device control logic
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




