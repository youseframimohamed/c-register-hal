#include <assert.h>
#include <stdio.h>
#include <stdint.h>

#include "gpio.h"
#include "reg_access.h"
#include "reg_bits.h"

/* REQ-03, REQ-04 */
static void test_bit_macros(void)
{
    assert(BIT(0U) == UINT32_C(0x00000001));
    assert(BIT(31U) == UINT32_C(0x80000000));

    assert(MASK(2U, 4U) == UINT32_C(0x00000030));
    assert(MASK(4U, 0U) == UINT32_C(0x0000000F));
    assert(MASK(32U, 0U) == UINT32_MAX);

    printf("[PASS] Bit macros\n");
}

/* REQ-05, REQ-06, REQ-11 */
static void test_register_field_operations(void)
{
    uint32_t reg = 0U;

    assert(reg_set_field(&reg, 2U, 4U, 3U) == 1U);
    assert(reg == UINT32_C(0x00000030));

    assert(reg_get_field(&reg, 2U, 4U) == 3U);

    assert(reg_set_field(&reg, 2U, 4U, 1U) == 1U);
    assert(reg == UINT32_C(0x00000010));

    printf("[PASS] Register field operations\n");
}

/* REQ-05, REQ-06 */
static void test_register_32bit_field(void)
{
    uint32_t reg = 0U;

    assert(reg_set_field(&reg, 32U, 0U, UINT32_MAX) == 1U);
    assert(reg == UINT32_MAX);

    assert(reg_get_field(&reg, 32U, 0U) == UINT32_MAX);

    assert(reg_set_field(&reg, 32U, 0U, 0U) == 1U);
    assert(reg == 0U);

    printf("[PASS] 32-bit register field\n");
}

/* REQ-05, REQ-11 */
static void test_register_bit_preservation(void)
{
    uint32_t reg = UINT32_C(0xAAAAAAAA);
    uint32_t original = reg;

    assert(reg_set_field(&reg, 1U, 0U, 1U) == 1U);
    assert(reg == (original | BIT(0U)));

    assert(reg_set_field(&reg, 1U, 0U, 0U) == 1U);
    assert(reg == original);

    printf("[PASS] Register bit preservation\n");
}

/* REQ-10 */
static void test_register_validation(void)
{
    uint32_t reg = 0U;

    assert(reg_set_field(&reg, 0U, 0U, 0U) == 0U);
    assert(reg_set_field(&reg, 33U, 0U, 0U) == 0U);
    assert(reg_set_field(&reg, 2U, 31U, 0U) == 0U);
    assert(reg_set_field(&reg, 1U, 0U, 2U) == 0U);

    assert(reg_get_field(&reg, 0U, 0U) == UINT32_MAX);
    assert(reg_get_field(&reg, 2U, 31U) == UINT32_MAX);

    assert(reg_set_field(NULL, 1U, 0U, 0U) == 0U);
    assert(reg_get_field(NULL, 1U, 0U) == UINT32_MAX);

    printf("[PASS] Register validation\n");
}

/* REQ-01, REQ-07, REQ-10 */
static void test_gpio_modes(void)
{
    GPIO_TypeDef gpio = {0};

    assert(gpio_set_mode(&gpio, 3U, GPIO_MODE_OUTPUT) == 1U);
    assert(gpio.CTRL == BIT(3U));

    assert(gpio_set_mode(&gpio, 3U, GPIO_MODE_INPUT) == 1U);
    assert(gpio.CTRL == 0U);

    assert(gpio_set_mode(&gpio, 32U, GPIO_MODE_OUTPUT) == 0U);
    assert(gpio_set_mode(&gpio, 0U, (GpioMode)2) == 0U);

    assert(gpio_set_mode(NULL, 0U, GPIO_MODE_INPUT) == 0U);

    printf("[PASS] GPIO modes\n");
}

/* REQ-08, REQ-09, REQ-10 */
static void test_gpio_read_write(void)
{
    GPIO_TypeDef gpio = {0};

    assert(gpio_write(&gpio, 3U, 1U) == 1U);
    assert(gpio_read(&gpio, 3U) == 1U);

    assert(gpio_write(&gpio, 3U, 0U) == 1U);
    assert(gpio_read(&gpio, 3U) == 0U);

    assert(gpio_write(&gpio, 32U, 1U) == 0U);
    assert(gpio_write(&gpio, 3U, 2U) == 0U);

    assert(gpio_read(&gpio, 32U) == UINT32_MAX);
    assert(gpio_read(NULL, 0U) == UINT32_MAX);

    printf("[PASS] GPIO read/write\n");
}

/* REQ-07, REQ-11 */
static void test_gpio_mode_bit_independence(void)
{
    GPIO_TypeDef gpio = {0};
    uint32_t pin;
    uint32_t expected;

    for (pin = 0U; pin < 32U; pin++)
    {
        gpio.CTRL = UINT32_MAX;
        expected = UINT32_MAX & ~BIT(pin);

        assert(gpio_set_mode(&gpio, pin, GPIO_MODE_INPUT) == 1U);
        assert(gpio.CTRL == expected);

        assert(gpio_set_mode(&gpio, pin, GPIO_MODE_OUTPUT) == 1U);
        assert(gpio.CTRL == UINT32_MAX);
    }

    printf("[PASS] GPIO mode bit independence\n");
}

/* REQ-08, REQ-10, REQ-11 */
static void test_gpio_failed_write_preservation(void)
{
    GPIO_TypeDef gpio = {0};
    const uint32_t original = UINT32_C(0xA5A5A5A5);

    gpio.DATA = original;

    assert(gpio_write(&gpio, 3U, 2U) == 0U);
    assert(gpio.DATA == original);

    assert(gpio_write(&gpio, 32U, 1U) == 0U);
    assert(gpio.DATA == original);

    assert(gpio_write(NULL, 3U, 1U) == 0U);

    printf("[PASS] GPIO failed write preservation\n");
}

/* REQ-07, REQ-08, REQ-09, REQ-11 */
static void test_all_gpio_pins(void)
{
    GPIO_TypeDef gpio = {0};
    uint32_t pin;
    uint32_t expected = 0U;

    for (pin = 0U; pin < 32U; pin++)
    {
        assert(gpio_set_mode(&gpio, pin, GPIO_MODE_OUTPUT) == 1U);
        assert(gpio_write(&gpio, pin, 1U) == 1U);

        expected |= BIT(pin);

        assert(gpio_read(&gpio, pin) == 1U);
        assert(gpio.DATA == expected);
    }

    assert(gpio.DATA == UINT32_MAX);

    for (pin = 0U; pin < 32U; pin++)
    {
        assert(gpio_write(&gpio, pin, 0U) == 1U);

        expected &= ~BIT(pin);

        assert(gpio_read(&gpio, pin) == 0U);
        assert(gpio.DATA == expected);
    }

    assert(gpio.DATA == 0U);

    printf("[PASS] All 32 GPIO pins\n");
}

int main(void)
{
    test_bit_macros();
    test_register_field_operations();
    test_register_32bit_field();
    test_register_bit_preservation();
    test_register_validation();
    test_gpio_modes();
    test_gpio_read_write();
    test_gpio_mode_bit_independence();
    test_gpio_failed_write_preservation();
    test_all_gpio_pins();

    printf("\nAll HAL tests passed.\n");

    return 0;
}