#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>
#include "gpio_regs.h"

typedef enum
{
    GPIO_MODE_INPUT = 0,
    GPIO_MODE_OUTPUT = 1
} GpioMode;

/*
 * Configure the operating mode of a GPIO pin.
 *
 * Returns:
 * 1: Success
 * 0: Invalid arguments
 */
uint8_t gpio_set_mode(
    GPIO_TypeDef *gpio,
    uint32_t pin,
    GpioMode mode
);

/*
 * Write a digital level to a GPIO pin.
 *
 * Returns:
 * 1: Success
 * 0: Invalid arguments
 */
uint8_t gpio_write(
    GPIO_TypeDef *gpio,
    uint32_t pin,
    uint32_t level
);

/*
 * Read the digital level of a GPIO pin.
 *
 * Returns:
 * 0 or 1: Pin level
 * UINT32_MAX: Invalid arguments
 */
uint32_t gpio_read(
    const GPIO_TypeDef *gpio,
    uint32_t pin
);

#endif /* GPIO_H */