#pragma once

#include <stdint.h>
#include <stdbool.h>

struct driver_pwm_config_t
{
    void *ptmr_impl;
    void *reg_period;
    void *reg_duty;
    void *reg_on;
    uint32_t mask_on;
};

struct driver_pwm_state_t
{
    const struct driver_pwm_config_t *pconfig;
    uint32_t period;
    uint32_t duty;
    bool on;
};

bool driver_pwm_init(volatile struct driver_pwm_state_t *pstate, struct driver_pwm_config_t const *pconfig);
bool driver_pwm_write(volatile struct driver_pwm_state_t *pstate);
