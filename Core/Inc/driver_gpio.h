#pragma once

#include <stdint.h>
#include <stdbool.h>

struct driver_gpio_config_t
{
    void *pport_impl;
    uint16_t pin;
    bool active_high;
    bool is_output;
};

struct driver_gpio_state_t
{
    const struct driver_gpio_config_t *pconfig;
};

bool driver_gpio_init(struct driver_gpio_state_t *pstate, struct driver_gpio_config_t const *pconfig);
bool driver_gpio_read(struct driver_gpio_state_t *pstate, bool *const plogic_state);
bool driver_gpio_write(struct driver_gpio_state_t *pstate, bool const logic_state);
