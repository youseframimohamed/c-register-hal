#ifndef REG_BITS_H
#define REG_BITS_H

#include <stdint.h>

/*
 * Generate a single-bit mask.
 *
 * Valid range: bit position 0 to 31.
 */
#define BIT(n) (UINT32_C(1) << (n))

/*
 * Generate a field mask.
 *
 * width: field width (1 to 32).
 * pos:   starting bit position (0 to 31).
 *
 * The field must fit entirely within a 32-bit register.
 *
 * UINT32_MAX avoids shifting 1U by 32 when width is 32.
 */
#define MASK(width, pos) \
    ((UINT32_MAX >> (32U - (width))) << (pos))

#endif /* REG_BITS_H */