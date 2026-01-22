# Exercise 7 - MSP430G2553 Device Control System

**Author:** Omar Elnahas  
**Created:** December 2025 - January 2026  
**Target Microcontroller:** MSP430G2553

## Project Overview

This project implements a comprehensive device control system for the MSP430G2553 microcontroller. The system provides UART-based command parsing and control for multiple peripheral devices including LEDs, buttons, a heater, sensors, and a buzzer. It uses shift registers for extended I/O capabilities and includes ADC support for analog sensor readings.

## Features

- **UART Communication** - Serial communication interface at 9600 baud for command input/output
- **LED Control** - Support for 6 LEDs (D1-D6) with individual on/off control
- **Heater Control** - On/off control for a heater device (D7)
- **Button Input** - Support for 6 buttons (PB1-PB6) with state reading
- **Sensor Support** - Analog input channels for:
  - Light sensor (LDR)
  - Temperature sensor (NTC)
  - Potentiometer
- **Shift Register Control** - Serial shift registers for extended GPIO capability
- **Buzzer/Audio Output** - Tone generation with configurable frequency and duration
- **Command Parsing** - Flexible command structure for device control

## Project Structure

### Core Source Files

#### `main.c`
Entry point of the application. Initializes all hardware modules and implements the main event loop.

**Key Functions:**
- `main()` - Initializes peripherals and handles command processing

**Main Loop Flow:**
1. Waits for `command_ready` flag
2. Parses received UART command
3. Executes corresponding device control action
4. Clears the command flag for next iteration

---

#### `uart.h` / `uart.c`
UART communication module for serial data transmission and reception.

**Configuration:**
- Baud Rate: 9600
- Clock Source: SMCLK
- RX Pin: P1.1
- TX Pin: P1.2
- RX Buffer Size: 64 bytes

**Exported Functions:**
- `UART_init()` - Initializes UART peripheral with proper baud rate and interrupts
- `UART_sendChar(char c)` - Sends a single character
- `UART_sendString(const char *str)` - Sends a null-terminated string, appends CR+LF

**Global Variables:**
- `volatile char rx_buffer[64]` - Circular buffer for received data
- `volatile unsigned int rx_index` - Current index in RX buffer
- `volatile unsigned char command_ready` - Flag indicating complete command received

---

#### `parser.h` / `parser.c`
Command parsing and device control logic.

**Data Structures:**

```c
typedef struct {
    char parameters[5][20];  // Up to 5 parameters, 20 chars each
} command_structure;

typedef struct {
    const char *name;
    int value;
} DeviceMap;
```

**Supported Commands:**

| Action | Target | Device ID | Description |
|--------|--------|-----------|-------------|
| `enable` | `led` | d1-d6 | Turn on specific LED |
| `disable` | `led` | d1-d6 | Turn off specific LED |
| `enable` | `heater` | d7 | Turn on heater |
| `disable` | `heater` | d7 | Turn off heater |

**Example Commands:**
```
enable led d1    // Turn on LED D1
disable led d3   // Turn off LED D3
enable heater d7 // Turn on heater
```

**Key Functions:**
- `command_structure parse_command(char *cmd)` - Parses command string into structure
- `void handle_device_control(command_structure parsed_command)` - Executes device control action
- `void enable_disable_handler(unsigned char enable, const char *target, const char *device_id)` - Handler for enable/disable commands
- `int device_string_to_number(const char *device_str, const DeviceMap *device_map, unsigned char map_size)` - Maps device names to numbers
- `void to_lowercase(char *str)` - Converts string to lowercase for case-insensitive parsing

**Device Maps:**
- `led_map` - Maps "d1" through "d6" to LED numbers 1-6
- `button_map` - Maps "pb1" through "pb6" to button numbers 1-6

---

#### `hardware.h` / `hardware.c`
Low-level hardware abstraction and peripheral control.

**GPIO Configuration:**
- **Port 1:**
  - P1.4, P1.5: LEDs D5, D6 (Output)
  - P1.6: Heater control (Output)
  - P1.0, P1.3, P1.7: ADC inputs (Sensors)
  
- **Port 2:**
  - Shift register control pins (Output)
  - P2.7: Shift register data input (Input)
  
- **Port 3:**
  - P3.0, P3.3: Buttons PB5, PB6 (Input with pull-ups)
  - P3.6: Buzzer/Timer output

**Key Functions:**

- `void init_hardware()` - Initializes all hardware modules
- `void GPIO_init()` - Configures GPIO pins for LEDs, buttons, and heater
- `void init_shift_registers()` - Initializes shift registers for extended LED control
- `void adc_init()` - Configures ADC10 for analog sensor input
- `void buzzer_output_mode()` - Sets up timer output for buzzer control
- `void set_led(unsigned char led_state)` - Controls shift register LEDs
- `void power_onoff_led(unsigned char enable_flag, unsigned char led_number)` - Turns LED on/off
- `void heater_control(unsigned char enable_flag)` - Controls heater output
- `unsigned char read_shift_reg_buttons(unsigned char button_bit)` - Reads button from shift register
- `unsigned char read_button_state(unsigned char button_number)` - Reads button state
- `unsigned int read_sensors(const char* sensor_type)` - Reads ADC sensor values
- `void play_tone(unsigned int frequency, unsigned int duration)` - Generates buzzer tone

---

#### `config.h`
Centralized hardware configuration and pin definitions.

**LED Definitions:**
- `LED_D1` through `LED_D4` - Shift register LEDs
- `LED_D5`, `LED_D6` - Port 1 direct LEDs (BIT4, BIT5)

**Button Definitions:**
- `PB1` through `PB4` - Shift register buttons
- `PB5`, `PB6` - Port 3 direct buttons

**Shift Register Pins:**
- Serial Output Lines: `S02`, `S12`, `S01`, `S11`
- Control Signals: `CK` (Clock), `CLR` (Clear), `SR2` (Serial Input), `QD1` (Parallel Input)

**Other Components:**
- Heater: `HEATER` (P1.6)
- Sensors: `U_LDR` (P1.0), `U_NTC` (P1.3), `U_POT` (P1.7)
- Buzzer: `BUZZER` (P3.6)

---

### Supporting Files

#### `lnk_msp430g2553.cmd`
Linker script for MSP430G2553 memory layout and section definitions.

#### `targetConfigs/MSP430G2553.ccxml`
Target configuration file for Code Composer Studio (CCS) debugger.

---

## Hardware Architecture

### Pin Allocation Summary

| Port | Pin | Function | Type | Device |
|------|-----|----------|------|--------|
| P1.0 | A0 | ADC Input | Analog | Light Sensor (LDR) |
| P1.1 | RXD | UART RX | Input | Serial Interface |
| P1.2 | TXD | UART TX | Output | Serial Interface |
| P1.3 | A3 | ADC Input | Analog | Temperature Sensor (NTC) |
| P1.4 | - | GPIO Output | Output | LED D5 |
| P1.5 | - | GPIO Output | Output | LED D6 |
| P1.6 | - | GPIO Output | Output | Heater Control |
| P1.7 | A7 | ADC Input | Analog | Potentiometer |
| P2.0-P2.6 | - | Shift Register | Output | SR Control |
| P2.7 | - | Shift Register | Input | SR Data Input |
| P3.0 | - | GPIO Input | Input | Button PB5 |
| P3.3 | - | GPIO Input | Input | Button PB6 |
| P3.6 | TA0.2 | PWM/Buzzer | Output | Buzzer Output |

---

## Usage Guide

### Compilation

The project is configured for Code Composer Studio (CCS). Build using the provided makefile in the Debug directory.

### Device Control Commands

Commands are sent via UART at 9600 baud with the format:
```
<action> <target> <device_id>
```

**Supported Actions:**
- `enable` - Activate device
- `disable` - Deactivate device

**Supported Targets:**
- `led` - Light-emitting diode
- `heater` - Heating element

**Device IDs:**
- LEDs: `d1`, `d2`, `d3`, `d4`, `d5`, `d6`
- Heater: `d7`

### Example Sequences

**Turn on LED D1:**
```
enable led d1
```

**Turn off LED D3:**
```
disable led d3
```

**Turn on Heater:**
```
enable heater d7
```

**Turn off Heater:**
```
disable heater d7
```

---

## Key Implementation Details

### Shift Register Operation

Shift registers are used to expand output capabilities. The system supports:
- **Mode Selection:** `S1`, `S0` pins control shift vs. parallel mode
- **Clock Signal:** `CK` pin synchronizes data shift
- **Clear Signal:** `CLR` pin resets register state
- **Data Input:** `SR2` pin provides serial data

### Timer Operations

- **Timer A0:** Configured for PWM output on P3.6 for buzzer tone generation
- **Timer A1:** Generates 1ms interrupts for millisecond counter (`millis` variable)

### ADC Conversion

- **Clock Source:** SMCLK
- **Sample & Hold Time:** 16 cycles
- **Input Channels:** P1.0 (A0), P1.3 (A3), P1.7 (A7)

---

## Error Messages

| Error | Cause | Recovery |
|-------|-------|----------|
| `ERROR Unknown Command` | Invalid action or syntax | Check command format |
| `ERROR Unknown Target` | Invalid target device | Use 'led' or 'heater' |
| `ERROR Invalid LED ID` | LED number out of range | Use d1 through d6 |
| `ERROR Invalid Button ID` | Button number out of range | Use pb1 through pb6 |
| `ERROR Invalid Frequency or Duration` | Invalid tone parameters | Check frequency/duration values |

---

## Development Notes

### Case Insensitivity
All commands are converted to lowercase during parsing, allowing for flexible input:
- `ENABLE LED D1` ✓
- `Enable LED d1` ✓
- `enable led d1` ✓

### Buffer Management
- RX buffer is 64 bytes for command storage
- Command is marked ready on newline character reception
- Buffer is cleared after command processing

### Extensibility
The device mapping system using `DeviceMap` structures allows easy addition of:
- New device types
- Additional buttons or sensors
- Extended control capabilities

---

## Future Enhancements

- Add support for sensor value read commands
- Implement button read functionality
- Add tone/buzzer control commands
- Expand parser to support additional parameters
- Add configuration persistence (FLASH storage)
- Implement error logging
- Add verbose mode for detailed command feedback

---

## Dependencies

- **MSP430G2553 Header Files** - Peripheral register definitions
- **Code Composer Studio** - IDE and compiler
- **Standard C Library** - string.h, ctype.h, stdio.h

---

## Version History

| Version | Date | Author | Changes |
|---------|------|--------|---------|
| 1.0 | Jan 22, 2026 | Omar Elnahas | Initial implementation with LED and heater control |

---

## License

Educational project for microcontroller exercise.

---

## Contact

**Author:** Omar Elnahas  
**Project:** Exercise 7 - MSP430G2553 Device Control System
