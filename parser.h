/*
 * parser.h
 *
 *  Created on: Jan 13, 2026
 *      Author: admin
 */

#ifndef PARSER_H_
#define PARSER_H_

typedef struct {
    char parameters[6][20]; // Array to hold up to 6 parameters
    unsigned char verbose;  // Verbose mode flag
    unsigned char command_length; // Number of parameters in the command
} command_structure;

typedef struct {
    const char *name;
    int value;
} DeviceMap;

int device_string_to_number(const char *device_str, const DeviceMap *device_map, unsigned char map_size);
void to_lowercase(char *str);
void to_uppercase(char *str);
unsigned char enable_disable_handler (unsigned char enable, const char *target, const char *device_id);
unsigned char handle_device_control(command_structure parsed_command);
command_structure parse_command(char *cmd);
void verbose_response_handler(command_structure parsed_command, unsigned char status);



#endif /* PARSER_H_ */
