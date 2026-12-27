# Design Document

## Project: C Register HAL

## 1. Overview

C Register HAL is a lightweight register abstraction layer written in C99.

The project provides reusable register manipulation utilities and a simulated GPIO peripheral to demonstrate register-level programming concepts commonly used in embedded systems.

The design separates register operations from GPIO-specific functionality to improve modularity and reusability.

## 2. System Architecture

The project is organised into three main layers:

### 2.1 Register Definitions

File: `include/gpio_regs.h`

Defines the simulated GPIO register block.

The structure contains three 32-bit registers:

| Register | Offset | Description |
|---|---:|---|
| CTRL | 0x00 | GPIO pin mode control |
| STATUS | 0x04 | GPIO status flags |
| DATA | 0x08 | GPIO input/output data |

Each register is declared as `volatile uint32_t`.

The structure represents a simplified peripheral layout. It is not mapped to a physical hardware address.

### 2.2 Register Access Layer

Files:
- `include/reg_bits.h`
- `include/reg_access.h`
- `src/reg_access.c`

This layer provides reusable register manipulation operations.

The bit utility macros generate masks for individual bits and bit fields.

The register access functions provide:

- Field validation.
- Register field updates.
- Register field extraction.
- Preservation of unrelated register bits.

The field update operation uses a read-modify-write sequence:

1. Read the current register value.
2. Clear the target field.
3. Insert the new field value.
4. Write the updated value back.

This operation is not atomic and requires external protection if used in concurrent or interrupt-driven environments.

### 2.3 GPIO Driver Layer

Files:
- `include/gpio.h`
- `src/gpio.c`

The GPIO driver provides a higher-level interface for configuring and accessing GPIO pins.

Its public API includes:

- `gpio_set_mode()`
- `gpio_write()`
- `gpio_read()`

Each GPIO pin is represented by one bit in the corresponding register.

The implementation validates pin numbers and input values before accessing the registers.

## 3. Data Representation

The simulated GPIO peripheral is represented by:

```c
typedef struct
{
    volatile uint32_t CTRL;
    volatile uint32_t STATUS;
    volatile uint32_t DATA;
} GPIO_TypeDef;
```

The register width is 32 bits, allowing the model to represent 32 GPIO pins.

The `volatile` qualifier ensures that compiler optimisations do not treat accesses to these members as ordinary accesses to non-volatile objects.

It does not guarantee atomicity, mutual exclusion or hardware-specific ordering.

## 4. Register Field Operations

For a field with width `width` and starting position `pos`, the implementation generates a mask covering the selected bits.

Before performing an operation, the implementation validates:

- Field width is between 1 and 32.
- Starting position is within the register.
- The field does not exceed the register boundary.
- The supplied value fits within the selected field.

The implementation handles a full-width 32-bit field separately in value validation to avoid shifting by 32 bits.

## 5. GPIO Operation Flow

### 5.1 GPIO Mode Configuration

`gpio_set_mode()` validates the peripheral pointer, pin number and requested mode.

It then updates the corresponding bit in the `CTRL` register.

### 5.2 GPIO Write

`gpio_write()` validates the peripheral pointer, pin number and digital level.

It updates the selected bit in the `DATA` register while preserving unrelated bits.

### 5.3 GPIO Read

`gpio_read()` validates the peripheral pointer and pin number, then extracts the selected bit from the `DATA` register.

## 6. Error Handling

The API uses return values to indicate success or invalid arguments.

| Function | Success | Error |
|---|---|---|
| `reg_set_field()` | 1 | 0 |
| `reg_get_field()` | Field value | `UINT32_MAX` |
| `gpio_set_mode()` | 1 | 0 |
| `gpio_write()` | 1 | 0 |
| `gpio_read()` | 0 or 1 | `UINT32_MAX` |

For `reg_get_field()` and `gpio_read()`, the error sentinel can overlap with a valid full-width field value. Callers requiring unambiguous error reporting should account for this API limitation.

## 7. Memory Management

The project uses statically allocated register structures in its host-based tests.

No dynamic memory allocation is required.

## 8. Testing Strategy

The test suite verifies:

- Bit and field mask generation.
- Register field operations.
- Full-width register operations.
- Preservation of unrelated bits.
- Invalid input handling.
- GPIO mode configuration.
- GPIO read and write operations.
- All 32 GPIO pins.

The project is tested using GCC on Windows and Ubuntu.

AddressSanitizer and UndefinedBehaviorSanitizer are used to detect memory-related errors and undefined behaviour during host-based testing.

## 9. Design Limitations

- The peripheral is simulated in host memory.
- No physical hardware mapping is provided.
- Register read-modify-write operations are not atomic.
- No interrupt or concurrency management is implemented.
- Only 32-bit registers are supported.
- The `STATUS` register is defined but not currently used by the GPIO API.

## 10. Future Improvements

Possible extensions include:

- Hardware-specific peripheral mapping.
- Additional peripheral drivers.
- Interrupt configuration and handling.
- Atomic or protected register access mechanisms.
- Support for different register widths.
- Hardware-in-the-loop testing.