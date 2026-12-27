#ifndef GPIO_REGS_H
#define GPIO_REGS_H

#include <stdint.h>

/*
 * Simulated GPIO register block.
 *
 * Each register is 32 bits wide.
 * The structure represents a simplified memory-mapped
 * GPIO peripheral.
 */
typedef struct
{
    volatile uint32_t CTRL;    /* 0x00: GPIO pin mode control */
    volatile uint32_t STATUS;  /* 0x04: GPIO status flags */
    volatile uint32_t DATA;    /* 0x08: GPIO input/output data */

} GPIO_TypeDef;

#endif /* GPIO_REGS_H */