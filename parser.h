/*
 * parser.h
 *
 *  Created on: Jan 13, 2026
 *      Author: admin
 */

#ifndef PARSER_H_
#define PARSER_H_

typedef struct {
    char parameters[5][20]; // Array to hold up to 5 parameters
   // bool verbose;          // Verbose mode flag
} command_structure;

typedef struct {
    const char *name;
    int value;
} DeviceMap;

int device_string_to_number(const char *device_str, const DeviceMap *device_map, unsigned char map_size);
void to_lowercase(char *str);
void enable_disable_handler (unsigned char enable, const char *target, const char *device_id);
command_structure parse_command(char *cmd);




#endif /* PARSER_H_ */
