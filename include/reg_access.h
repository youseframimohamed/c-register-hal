#ifndef REG_ACCESS_H
#define REG_ACCESS_H

#include <stdint.h>

/*
 * Set a bit field inside a 32-bit register.
 *
 * Returns:
 * 1: Success
 * 0: Invalid arguments
 */
uint8_t reg_set_field(
    volatile uint32_t *reg,
    uint32_t width,
    uint32_t pos,
    uint32_t value
);

/*
 * Read a bit field from a 32-bit register.
 *
 * Returns:
 * Field value on success.
 * UINT32_MAX on invalid arguments.
 */
uint32_t reg_get_field(
    const volatile uint32_t *reg,
    uint32_t width,
    uint32_t pos
);

#endif /* REG_ACCESS_H */