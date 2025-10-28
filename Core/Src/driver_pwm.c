#include "driver_pwm.h"
#include "bsp_stm32_c031c6.h"

bool driver_pwm_init(volatile struct driver_pwm_state_t *pstate, struct driver_pwm_config_t const *pconfig)
{
    pstate->pconfig = pconfig;
    return driver_pwm_bsp_init(pstate->pconfig->ptmr_impl);
}

bool driver_pwm_write(volatile struct driver_pwm_state_t *pstate)
{
    if (!driver_pwm_bsp_set_period(pstate->pconfig->reg_period, pstate->period))
        return false;
    if (!driver_pwm_bsp_set_duty(pstate->pconfig->reg_period, pstate->pconfig->reg_duty, pstate->duty))
        return false;
    if (!driver_pwm_bsp_set_on(pstate->pconfig->reg_on, pstate->pconfig->mask_on, pstate->on))
        return false;
    return true;
}
