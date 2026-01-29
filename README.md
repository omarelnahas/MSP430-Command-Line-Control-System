# MSP430 Command Line Control System

A UART-based command-line interface for comprehensive MSP430G2553 peripheral control, including LEDs, sensors, buttons, heater, and buzzer.

**Author:** Omar Elnahas  
**Target:** MSP430G2553  
**Communication:** UART @ 9600 baud

---

## Table of Contents

- [Quick Start](#quick-start)
- [Features](#features)
- [Command Reference](#command-reference)
- [Hardware Configuration](#hardware-configuration)
- [Project Structure](#project-structure)
- [Error Handling](#error-handling)
- [Development](#development)

---

## Quick Start

### Prerequisites

- MSP430G2553 microcontroller
- Code Composer Studio (CCS)
- Serial terminal (9600 baud, 8N1)

### Building

1. Open project in Code Composer Studio
2. Build project (Ctrl+B)
3. Flash to MSP430G2553

### First Commands

Connect via serial terminal and try:
```bash
enable led d1          # Turn on LED D1
read button pb1        # Check button PB1 state
read ldr               # Read light sensor
play buzzer 1000 for 500   # Play 1kHz tone for 500ms
```

Add `-v` flag for verbose feedback:
```bash
enable led d1 -v       # Returns: "LED D1 is ON."
```

---

## Features

### Core Functionality

- ✅ **8 LED Control** - Individual control of LEDs D1-D6, D8-D9
- ✅ **6 Button Reading** - State detection for PB1-PB6
- ✅ **3 Analog Sensors** - LDR (light), NTC (temperature), Potentiometer
- ✅ **Tone Generation** - Configurable frequency and duration buzzer
- ✅ **Heater Control** - On/off control for heating element
- ✅ **Verbose Mode** - Optional detailed feedback with `-v` flag
- ✅ **Error Messages** - Clear error reporting for invalid commands

### Technical Features

- UART serial communication (9600 baud)
- Shift register GPIO expansion
- ADC10 for analog sensing
- Timer-based tone generation
- Interrupt-driven command reception
- Case-insensitive command parsing

---

## Command Reference

### Command Structure

```
<action> <target> [device_id] [parameters] [-v]
```

**Flags:**
- `-v` - Verbose mode (optional, adds detailed feedback)

### LED Control

Control individual LEDs (D1-D6, D8-D9):

```bash
enable led <id>        # Turn on LED
disable led <id>       # Turn off LED
```

**Examples:**
```bash
enable led d1          # Turn on D1
disable led d3 -v      # Turn off D3 with feedback: "LED D3 is OFF."
enable led d8          # Turn on D8
```

**Valid IDs:** d1, d2, d3, d4, d5, d6, d8, d9

---

### Heater Control

Control heating element (D7):

```bash
enable heater d7       # Turn on heater
disable heater d7      # Turn off heater
```

**Examples:**
```bash
enable heater d7 -v    # Returns: "Heater is ON."
disable heater d7      # Turn off heater
```

---

### Button Reading

Read button states (PB1-PB6):

```bash
read button <id>       # Read button state
```

**Examples:**
```bash
read button pb1        # Returns: "State: 0" (not pressed) or "State: 1" (pressed)
read button pb5 -v     # Returns: "Button PB5 state read successfully. State: PRESSED"
```

**Valid IDs:** pb1, pb2, pb3, pb4, pb5, pb6

---

### Sensor Reading

Read analog sensor values (0-1023):

```bash
read <sensor>          # Read sensor value
```

**Available Sensors:**
- `ldr` - Light Dependent Resistor (P1.0/A0)
- `ntc` - Negative Temperature Coefficient thermistor (P1.3/A3)
- `pot` - Potentiometer (P1.7/A7)

**Examples:**
```bash
read ldr               # Returns: "Value: 512"
read ntc -v            # Returns: "NTC sensor read successfully. Value: 768"
read pot               # Returns: "Value: 256"
```

---

### Buzzer/Tone Control

Play tones with specified frequency and duration:

```bash
play buzzer <frequency> for <duration>
```

**Parameters:**
- `<frequency>` - Frequency in Hz (recommended 400-3000)
- `<duration>` - Duration in milliseconds

**Examples:**
```bash
play buzzer 1000 for 500       # 1kHz for 500ms
play buzzer 1000hz for 500ms   # Same as above (hz/ms units accepted)
play buzzer 2000 for 250 -v    # 2kHz for 250ms with feedback
```

**Note:** The command parser accepts flexible number formatting:
- Units (hz, ms) are optional and ignored: `1000hz` = `1000`
- Example: `play buzzer 1000hz for 500ms` works the same as `play buzzer 1000 for 500`

---

## Hardware Configuration

### Pin Assignments

| Pin | Function | Device | Type | Notes |
|-----|----------|--------|------|-------|
| **Port 1** | | | | |
| P1.0 | ADC (A0) | Light Sensor (LDR) | Analog Input | Connect to LDR |
| P1.1 | UART RX | Serial Interface | Input |
| P1.2 | UART TX | Serial Interface | Output |
| P1.3 | ADC (A3) | Temperature (NTC) | Analog Input | Connect to U_NTC |
| P1.4 | GPIO | LED D5 | Output | Connect to LED gn |
| P1.5 | GPIO | LED D6 | Output | Connect to LED rt |
| P1.6 | GPIO | Heater Control | Output | Connect to HEATER |
| P1.7 | ADC (A7) | Potentiometer | Analog Input | Connect to U_POT |
| **Port 2** | | | |
| P2.0 | Shift Register | SR Control Signals | Output | Connect to S0(2) |
| P2.1 | Shift Register | SR Control Signals | Output | Connect to S1(2) |
| P2.2 | Shift Register | SR Control Signals | Output | Connect to S0(1) |
| P2.3 | Shift Register | SR Control Signals | Output | Connect to S1(1) |
| P2.4 | Shift Register | SR Control Signals | Output | Connect to CK |
| P2.5 | Shift Register | SR Control Signals | Output | Connect to /CLR |
| P2.6 | Shift Register | SR Control Signals | Output | Connect to SR(2) |
| P2.7 | Shift Register | SR Data Input (QD1) | Input | Connect to QD(1) |
| **Port 3** | | | |
| P3.0 | GPIO | Button PB6 | Input (Pull-up) | Connect to PB6 |
| P3.3 | GPIO | Button PB5 | Input (Pull-up) | Connect to PB5 |
| P3.4 | GPIO | LED D8 | Output | Connect to DAC_IN |
| P3.5 | GPIO | LED D9 | Output | Connect to REL_ID |
| P3.6 | Timer (TA0.2) | Buzzer Output | PWM Output | Connect to BUZZER |

**Please also activate JP2, JP3, JP4, JP5.**

### Shift Register Configuration

**Control Signals (Port 2):**
- **S02, S12** - Mode selection for register 2
- **S01, S11** - Mode selection for register 1
- **CK** - Clock signal for synchronization
- **CLR** - Clear/reset signal
- **SR2** - Serial data input for LEDs
- **QD1** - Parallel data output for buttons

**Devices via Shift Registers:**
- LEDs D1-D4 (output shift register)
- Buttons PB1-PB4 (input shift register)

---

## Project Structure

### Source Files

```
.
├── main.c              # Main program loop and initialization
├── uart.c/h            # UART communication module
├── parser.c/h          # Command parsing and execution
├── hardware.c/h        # Hardware abstraction layer
└── config.h            # Pin definitions and configuration
```

### Module Overview

#### `main.c`
- Initializes all hardware modules
- Main event loop for command processing
- Manages verbose response handling

#### `uart.c/h`
- UART initialization (9600 baud)
- Character/string transmission
- Interrupt-driven reception
- 64-byte RX buffer management
- Command-ready signaling

#### `parser.c/h`
- Command parsing and tokenization
- Device name to ID mapping
- Command execution dispatcher
- Verbose response formatting
- Error message generation

#### `hardware.c/h`
- GPIO initialization
- Shift register control
- ADC configuration and reading
- Buzzer/timer control
- Button state reading
- LED control functions

#### `config.h`
- Pin definitions
- Device ID mappings
- Error message strings
- Hardware constants

---

## Error Handling

### Error Messages

| Error Message | Cause | Solution |
|--------------|-------|----------|
| `ERROR Unknown Command` | Invalid action or syntax | Check command format |
| `ERROR Unknown Target` | Invalid target device | Use valid target (led, heater, button, ldr, ntc, pot, buzzer) |
| `ERROR Invalid LED ID` | LED number out of range | Use d1-d6, d8-d9 |
| `ERROR Invalid Button ID` | Button number out of range | Use pb1-pb6 |
| `ERROR Invalid Frequency or Duration` | Invalid buzzer parameters | Provide valid frequency (Hz) and duration (ms) |

### Command Validation

Commands are validated for:
- Valid action keywords (enable, disable, read, play)
- Valid target devices
- Correct device IDs
- Proper parameter format
- Expected parameter count

---

## Development

### Building in Code Composer Studio

1. Import project into CCS workspace
2. Ensure MSP430G2553 target is selected
3. Build project: **Project → Build All**
4. Flash: **Run → Debug**

### Design Patterns

**Device Mapping:**
```c
const DeviceMap led_map[] = {
    {"d1", 1}, {"d2", 2}, {"d3", 3}, ...
};
```

**Command Structure:**
```c
typedef struct {
    char parameters[6][20];
    unsigned char verbose;
    unsigned char command_length;
} command_structure;
```

### Key Implementation Details

**Case Insensitivity:**
- All commands converted to lowercase during parsing
- Allows flexible input: `ENABLE LED D1` = `enable led d1`

**Buffer Management:**
- Commands terminated by CR or LF
- Buffer flushed after each command
- Prevents command overlap

**Shift Register Operation:**
- **Parallel Load Mode:** S1=1, S0=1 (read buttons)
- **Shift Mode:** S1=0, S0=1 (control LEDs)
- Clock pulse required for each bit shift

**Timer Configuration:**
- **Timer A0:** PWM generation for buzzer (TA0.2)
- **Timer A1:** 1ms tick for duration timing

**ADC Operation:**
- 10-bit resolution (0-1023)
- 16-cycle sample and hold
- Channel selection via INCH bits

---

## Usage Examples

### Basic LED Sequence

```bash
enable led d1          # Turn on D1
enable led d2          # Turn on D2
enable led d3          # Turn on D3
disable led d1         # Turn off D1
disable led d2         # Turn off D2
disable led d3         # Turn off D3
```

### Sensor Monitoring

```bash
read ldr -v           # Check light level
read ntc -v           # Check temperature
read pot -v           # Check potentiometer position
```

### Interactive Button Check

```bash
read button pb1 -v    # Check if button 1 is pressed
read button pb2 -v    # Check if button 2 is pressed
```

### Melody Example

```bash
play buzzer 262 for 250    # C4
play buzzer 294 for 250    # D4
play buzzer 330 for 250    # E4
play buzzer 349 for 250    # F4
play buzzer 392 for 500    # G4 (longer)
```

### Heater Control with Sensors

```bash
enable heater d7 -v        # Turn on heater
read ntc -v                # Monitor temperature
disable heater d7 -v       # Turn off heater
```



## Dependencies

- **MSP430G2553 Device Headers** - Register definitions
- **Code Composer Studio** - Development environment
- **Standard C Library** - string.h, ctype.h, stdio.h

---


## Support

For issues or questions:
- Check command syntax in [Command Reference](#command-reference)
- Verify hardware connections match [Pin Assignments](#pin-assignments)
- Review [Error Messages](#error-messages) for troubleshooting

**Serial Terminal Settings:**
- Baud Rate: 9600
- Data Bits: 8
- Parity: None
- Stop Bits: 1
- Flow Control: None