#include "driver_gpio.h"
#include "bsp_stm32_c031c6.h"

bool driver_gpio_init(struct driver_gpio_state_t *pstate, struct driver_gpio_config_t const *pconfig)
{
    pstate->pconfig = pconfig;

    return driver_gpio_bsp_init(pstate->pconfig->pport_impl, pstate->pconfig->pin);
}

bool driver_gpio_read(struct driver_gpio_state_t *pstate, bool *const plogic_state)
{
    bool read_state;
    bool retval = driver_gpio_bsp_read(pstate->pconfig->pport_impl, pstate->pconfig->pin, &read_state);    
    *plogic_state = (read_state == pstate->pconfig->active_high);
    return retval;
}

bool driver_gpio_write(struct driver_gpio_state_t *pstate, bool const logic_state)
{
    return driver_gpio_bsp_write(pstate->pconfig->pport_impl, pstate->pconfig->pin, logic_state == pstate->pconfig->active_high);
}
