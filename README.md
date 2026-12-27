# C Register HAL

A lightweight register abstraction layer written in C99, featuring a simulated GPIO peripheral.

**Author:** Yousef Rami  
**GitHub:** [youseframimohamed](https://github.com/youseframimohamed)

## Overview

C Register HAL provides a simple hardware abstraction layer for register-level operations in embedded systems.

The project implements a simulated GPIO peripheral and a set of reusable register utilities for manipulating individual bits and bit fields within 32-bit registers.

It demonstrates fundamental embedded C concepts, including:

- Memory-mapped register representation.
- `volatile` register access.
- Bit manipulation and masking.
- Register field operations.
- GPIO configuration and digital I/O.
- Input validation and defensive programming.

## Features

- 32-bit register abstraction.
- Bit and field mask generation.
- Register field read and write operations.
- GPIO input and output mode configuration.
- Digital GPIO read and write operations.
- Validation of register fields, pin numbers and input values.
- Preservation of unrelated register bits.
- No dynamic memory allocation.

## Project Structure

```text
c-register-hal/
|-- include/
|   |-- gpio.h
|   |-- gpio_regs.h
|   |-- reg_access.h
|   `-- reg_bits.h
|-- src/
|   |-- gpio.c
|   `-- reg_access.c
|-- tests/
|   `-- test_hal.c
|-- .gitignore
|-- Makefile
`-- README.md
```

## Hardware Model

The project uses a simulated GPIO register block containing three 32-bit registers:

| Register | Offset | Bits | Description |
|---|---:|---:|---|
| CTRL | `0x00` | `0..31` | Configures GPIO pin modes |
| STATUS | `0x04` | Reserved | Reserved register |
| DATA | `0x08` | `0..31` | Stores GPIO input/output levels |

Each bit in `CTRL` and `DATA` represents one GPIO pin, allowing the peripheral to model 32 independent pins.

The register structure uses `volatile` members to represent hardware register access semantics.

**Note:** This project uses simulated registers in host memory. It is not connected to physical hardware.

## Software Architecture

The project is organised into four layers:

```text
+--------------------------------+
|          Application           |
+--------------------------------+
                |
                v
+--------------------------------+
|       GPIO Driver (gpio.c)     |
+--------------------------------+
                |
                v
+--------------------------------+
|       Register Helpers         |
|         (reg_access.c)         |
+--------------------------------+
                |
                v
+--------------------------------+
|          Register Map          |
|         (gpio_regs.h)          |
|      Volatile Register Block   |
+--------------------------------+
```

Each layer has a distinct responsibility:

- **Application:** Uses the public GPIO interface.
- **GPIO Driver:** Implements GPIO configuration and digital I/O.
- **Register Helpers:** Provides reusable register bit-field operations.
- **Register Map:** Defines the simulated GPIO register structure.

## API Overview

### Register Operations

| Function | Description |
|---|---|
| `reg_set_field()` | Updates a register bit field |
| `reg_get_field()` | Reads a register bit field |

### GPIO Operations

| Function | Description |
|---|---|
| `gpio_set_mode()` | Configures a GPIO pin as input or output |
| `gpio_write()` | Sets or clears a GPIO output bit |
| `gpio_read()` | Reads the stored GPIO data bit |

### GPIO Modes

```c
GPIO_MODE_INPUT
GPIO_MODE_OUTPUT
```

## Build and Test

### Requirements

- GCC compiler.
- GNU Make or MinGW Make.
- C99-compatible compiler.

### Build

```bash
make
```

### Run Tests

```bash
make test
```

### Clean Build Files

```bash
make clean
```

On Windows, use:

```powershell
mingw32-make clean
mingw32-make test
```

## Sanitizer Testing

AddressSanitizer and UndefinedBehaviorSanitizer testing is supported on Linux/WSL.

Run:

```bash
make sanitize
```

MinGW does not support this Makefile target in the current setup.

## Test Coverage

The test suite covers:

- Bit and field mask generation.
- Register field read and write operations.
- Full-width 32-bit register fields.
- Preservation of unrelated register bits.
- Invalid register arguments.
- GPIO input and output configuration.
- GPIO digital read and write operations.
- All 32 GPIO pins.

The test suite currently contains eight test groups.

Tests use the C `assert` macro for verification. Defining `NDEBUG` disables assertions, so the test suite must be compiled without `NDEBUG`.

## Design Limitations

- The GPIO peripheral is simulated and does not access physical hardware.
- Register read-modify-write operations are not atomic.
- No interrupt handling or concurrency protection is implemented.
- The register abstraction is designed for 32-bit registers.

## Future Improvements

- Add support for additional GPIO peripherals.
- Introduce hardware-specific register mapping.
- Add interrupt configuration and handling.
- Add support for different register widths.
- Introduce hardware-specific testing.

## Licence

This project is released under the MIT Licence.