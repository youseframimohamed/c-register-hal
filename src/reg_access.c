#include "reg_access.h"
#include "reg_bits.h"

static uint8_t reg_field_is_valid(uint32_t width, uint32_t pos)
{
    if (width == 0U || width > 32U)
    {
        return 0U;
    }

    if (pos >= 32U)
    {
        return 0U;
    }

    if (width > (32U - pos))
    {
        return 0U;
    }

    return 1U;
}

uint8_t reg_set_field(
    volatile uint32_t *reg,
    uint32_t width,
    uint32_t pos,
    uint32_t value
)
{
    uint32_t mask;
    uint32_t current;

    if (reg == 0 || !reg_field_is_valid(width, pos))
    {
        return 0U;
    }

    if (width < 32U && value >= (UINT32_C(1) << width))
    {
        return 0U;
    }

    mask = MASK(width, pos);

    current = *reg;
    current &= ~mask;
    current |= (value << pos) & mask;

    *reg = current;

    return 1U;
}

uint32_t reg_get_field(
    const volatile uint32_t *reg,
    uint32_t width,
    uint32_t pos
)
{
    uint32_t mask;

    if (reg == 0 || !reg_field_is_valid(width, pos))
    {
        return UINT32_MAX;
    }

    mask = MASK(width, pos);

    return (*reg & mask) >> pos;
}