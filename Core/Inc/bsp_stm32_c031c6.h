#pragma once
#include <stdint.h>
#include <stdbool.h>

bool driver_gpio_bsp_init(void *pport, uint16_t const pin);
bool driver_gpio_bsp_read(void *pport, uint16_t const pin, bool *pval);
bool driver_gpio_bsp_write(void *pport, uint16_t const pin, bool val);
bool driver_pwm_bsp_init(void *ptimer);
bool driver_pwm_bsp_set_period(void *preg_period, uint32_t period);
bool driver_pwm_bsp_set_duty(void *preg_period, void *preg_duty, uint32_t duty);
bool driver_pwm_bsp_set_on(void *preg_on, uint32_t mask, bool on);
void processor_sleep(void);
