# Requirements Document

## Project: C Register HAL

## 1. Overview

C Register HAL is a lightweight register abstraction layer written in C99 for embedded systems.

The project provides reusable register manipulation functions and a simulated GPIO peripheral based on 32-bit registers.

## 2. Functional Requirements

### REQ-01: Register Representation

The system shall represent a GPIO peripheral using a structure containing 32-bit registers.

### REQ-02: Volatile Register Access

The register members shall use the `volatile` qualifier to represent hardware register access semantics.

### REQ-03: Bit Mask Generation

The system shall provide a macro for generating a single-bit mask for bit positions from 0 to 31.

### REQ-04: Field Mask Generation

The system shall provide a macro for generating a bit-field mask within a 32-bit register.

### REQ-05: Register Field Write

The system shall provide a function to update a register bit field without modifying unrelated bits.

### REQ-06: Register Field Read

The system shall provide a function to extract a bit-field value from a register.

### REQ-07: GPIO Mode Configuration

The system shall support configuring each GPIO pin as input or output.

### REQ-08: GPIO Digital Write

The system shall support setting or clearing individual GPIO data bits.

### REQ-09: GPIO Digital Read

The system shall support reading the stored digital level of an individual GPIO pin.

### REQ-10: Input Validation

The system shall reject invalid pointers, pin numbers, field widths, field positions and out-of-range field values.

### REQ-11: Bit Preservation

Register field updates shall preserve all bits outside the selected field.

## 3. Non-Functional Requirements

### NFR-01: Language Standard

The project shall be implemented using ISO C99.

### NFR-02: Static Memory

The implementation shall not require dynamic memory allocation.

### NFR-03: Portability

The code shall be compilable using compatible GCC toolchains on Windows and Linux.

### NFR-04: Compiler Warnings

The project shall compile with the following warning options enabled:

- `-Wall`
- `-Wextra`
- `-Wpedantic`
- `-Werror`

### NFR-05: Testability

The project shall provide a host-based unit test suite covering register operations and GPIO functionality.

### NFR-06: Sanitizer Compatibility

The test suite shall support execution with AddressSanitizer and UndefinedBehaviorSanitizer.

## 4. Constraints and Limitations

- The GPIO peripheral is simulated in host memory.
- The implementation does not directly control physical hardware.
- Register read-modify-write operations are not guaranteed to be atomic.
- Interrupt handling and concurrent access protection are outside the current project scope.
- The register abstraction is limited to 32-bit registers.

## 5. Acceptance Criteria

The project shall be considered acceptable when:

1. All source files compile successfully using C99.
2. All unit tests pass on Windows and Linux.
3. No sanitizer errors are reported during the sanitizer test run.
4. Invalid inputs are handled according to the API return-value conventions.
5. Updates to register fields preserve unrelated bits.
6. The project documentation describes its functionality, usage and limitations.