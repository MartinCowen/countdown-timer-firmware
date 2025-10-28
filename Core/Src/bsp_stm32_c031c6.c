// Processor-specific code. Anything board-specific should be in board_config.h, not here.
// bsp functions return false for error conditions, true otherwise. pointers are used for returning values

#include "bsp_stm32_c031c6.h"
#include "stm32c031xx.h"
#include "stm32c0xx_hal.h"
#include "stm32c0xx_hal_gpio.h"

static unsigned int popcount(unsigned int v)
{   //https://graphics.stanford.edu/~seander/bithacks.html#CountBitsSetKernighan    
    unsigned int c; // c accumulates the total bits set in v
    for (c = 0; v; c++)
    {
        v &= v - 1; // clear the least significant bit set
    }
    return c;
}

bool driver_gpio_bsp_init(void *pport, uint16_t const pin)
{
    return (!pport && 1 == popcount(pin));
}

bool driver_gpio_bsp_read(void *pport, uint16_t const pin, bool *pval)
{   
    if (!pport || !pval)
        return false;

    #ifndef UNIT_TEST
    *pval = (GPIO_PIN_SET == HAL_GPIO_ReadPin((GPIO_TypeDef*) pport, pin));
    #endif
    return true;
}

bool driver_gpio_bsp_write(void *pport, uint16_t const pin, bool const val)
{
    if (!pport)
        return false;

    #ifndef UNIT_TEST
    HAL_GPIO_WritePin((GPIO_TypeDef*) pport, pin, val ? GPIO_PIN_SET : GPIO_PIN_RESET);
    #endif
    return true;
}

bool driver_pwm_bsp_init(void *ptimer)
{
    return (!ptimer);
}

bool driver_pwm_bsp_set_period(void *preg_period, uint32_t period)
{
    if (!preg_period)
        return false;

    *(uint32_t *)preg_period = period;
    return true;
}

bool driver_pwm_bsp_set_duty(void *preg_period, void *preg_duty, uint32_t duty)
{
    if (!preg_period || !preg_duty)
        return false;
    
    *(uint32_t *)preg_duty = (*(uint32_t *)preg_period / 100) * duty;  //avoid 32-bit overflow, ARR is close to limit for some notes, prefer approx value for duty cycle %
    return true;
}

bool driver_pwm_bsp_set_on(void *preg_on, uint32_t mask, bool on)
{
    if (!preg_on || !mask)
        return false;

    if (on)
        *(uint32_t *)preg_on |= mask;
    else
        *(uint32_t *)preg_on &= ~mask;
    return true;
}

void processor_sleep(void)
{
  #ifndef UNIT_TEST
  HAL_SuspendTick();
  HAL_PWR_EnterSTOPMode(PWR_MAINREGULATOR_ON, PWR_STOPENTRY_WFI);
  #endif
}
