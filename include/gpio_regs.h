#ifndef GPIO_REGS_H
#define GPIO_REGS_H

#include <stdint.h>

/*
 * Simulated GPIO register block.
 *
 * In real memory-mapped hardware, register values may change outside
 * normal program execution.
 *
 * The volatile qualifier tells the compiler to perform actual reads
 * and writes instead of optimising accesses away or caching values.
 *
 * volatile does not guarantee atomicity or provide interrupt/thread
 * protection. Appropriate synchronisation may still be required.
 */
typedef struct
{
    volatile uint32_t CTRL;
    volatile uint32_t STATUS;
    volatile uint32_t DATA;
} GPIO_TypeDef;

#endif