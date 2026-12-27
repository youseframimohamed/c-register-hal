#include "gpio.h"
#include "reg_access.h"

uint8_t gpio_set_mode(
    GPIO_TypeDef *gpio,
    uint32_t pin,
    GpioMode mode
)
{
    if (gpio == 0 || pin >= 32U)
    {
        return 0U;
    }

    if (mode != GPIO_MODE_INPUT && mode != GPIO_MODE_OUTPUT)
    {
        return 0U;
    }

    return reg_set_field(
        &gpio->CTRL,
        1U,
        pin,
        (uint32_t)mode
    );
}

uint8_t gpio_write(
    GPIO_TypeDef *gpio,
    uint32_t pin,
    uint32_t level
)
{
    if (gpio == 0 || pin >= 32U || level > 1U)
    {
        return 0U;
    }

    return reg_set_field(
        &gpio->DATA,
        1U,
        pin,
        level
    );
}

uint32_t gpio_read(
    const GPIO_TypeDef *gpio,
    uint32_t pin
)
{
    if (gpio == 0 || pin >= 32U)
    {
        return UINT32_MAX;
    }

    return reg_get_field(
        &gpio->DATA,
        1U,
        pin
    );
}