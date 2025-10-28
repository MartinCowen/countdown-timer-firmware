// Hardware and peripheral register mappings specific to this board : Countdown Timer v1.1
// Using STM32C031C6Tx in LQFP48
// Osc is internal RC HS48RC at 48 MHz, with SYS Prescaler 1 so SYSCLK is 48 MHz as are internal busses

#pragma once

#include <stdint.h>
#include "stm32c0xx_hal.h"
#include "driver_gpio.h"
#include "led_bargraph.h"
#include "driver_pwm.h"

// Hardware definitions of the segment drives
static const struct driver_gpio_config_t seg_a_config =
{
    .pport_impl = (void *) SEG_A_GPIO_Port,
    .pin = SEG_A_Pin,
    .active_high = true,
    .is_output = true,
};

static const struct driver_gpio_config_t seg_b_config =
{
    .pport_impl = (void *) SEG_B_GPIO_Port,
    .pin = SEG_B_Pin,
    .active_high = true,
    .is_output = true,
};

static const struct driver_gpio_config_t seg_c_config =
{
    .pport_impl = (void *) SEG_C_GPIO_Port,
    .pin = SEG_C_Pin,
    .active_high = true,
    .is_output = true,
};

static const struct driver_gpio_config_t seg_d_config =
{
    .pport_impl = (void *) SEG_D_GPIO_Port,
    .pin = SEG_D_Pin,
    .active_high = true,
    .is_output = true,
};

static const struct driver_gpio_config_t seg_e_config =
{
    .pport_impl = (void *) SEG_E_GPIO_Port,
    .pin = SEG_E_Pin,
    .active_high = true,
    .is_output = true,
};

static const struct driver_gpio_config_t seg_f_config =
{
    .pport_impl = (void *) SEG_F_GPIO_Port,
    .pin = SEG_F_Pin,
    .active_high = true,
    .is_output = true,
};

static const struct driver_gpio_config_t seg_g_config =
{
    .pport_impl = (void *) SEG_G_GPIO_Port,
    .pin = SEG_G_Pin,
    .active_high = true,
    .is_output = true,
};

// Hardware definitions of the digit drives
static const struct driver_gpio_config_t dig_1_config =
{
    .pport_impl = (void *) D1_SEL_GPIO_Port,
    .pin = D1_SEL_Pin,
    .active_high = true,
    .is_output = true,
};

static const struct driver_gpio_config_t dig_2_config =
{
    .pport_impl = (void *) D2_SEL_GPIO_Port,
    .pin = D2_SEL_Pin,
    .active_high = true,
    .is_output = true,
};

static const struct driver_gpio_config_t dig_3_config =
{
    .pport_impl = (void *) D3_SEL_GPIO_Port,
    .pin = D3_SEL_Pin,
    .active_high = true,
    .is_output = true,
};

static const struct driver_gpio_config_t dig_4_config =
{
    .pport_impl = (void *) D4_SEL_GPIO_Port,
    .pin = D4_SEL_Pin,
    .active_high = true,
    .is_output = true,
};

// Hardware definitions of the bargraph drives
static const struct driver_gpio_config_t led_configs[LED_COUNT] =
{
    {
        .pport_impl = (void *) LED1_GPIO_Port,
        .pin = LED1_Pin,
        .active_high = true,
        .is_output = true,
    },
    {
        .pport_impl = (void *) LED2_GPIO_Port,
        .pin = LED2_Pin,
        .active_high = true,
        .is_output = true,
    },
    {
        .pport_impl = (void *) LED3_GPIO_Port,
        .pin = LED3_Pin,
        .active_high = true,
        .is_output = true,
    },
    {
        .pport_impl = (void *) LED4_GPIO_Port,
        .pin = LED4_Pin,
        .active_high = true,
        .is_output = true,
    },
    {
        .pport_impl = (void *) LED5_GPIO_Port,
        .pin = LED5_Pin,
        .active_high = true,
        .is_output = true,
    },
    {
        .pport_impl = (void *) LED6_GPIO_Port,
        .pin = LED6_Pin,
        .active_high = true,
        .is_output = true,
    },
    {
        .pport_impl = (void *) LED7_GPIO_Port,
        .pin = LED7_Pin,
        .active_high = true,
        .is_output = true,
    },
    {
        .pport_impl = (void *) LED8_GPIO_Port,
        .pin = LED8_Pin,
        .active_high = true,
        .is_output = true,
    },
    {
        .pport_impl = (void *) LED9_GPIO_Port,
        .pin = LED9_Pin,
        .active_high = true,
        .is_output = true,
    },
    {
        .pport_impl = (void *) LED10_GPIO_Port,
        .pin = LED10_Pin,
        .active_high = true,
        .is_output = true,
    },
};

// Hardware definitions of the options pins
static const struct driver_gpio_config_t drv_option_config =  
{
    .pport_impl = (void *) DRV_OPTION_GPIO_Port,
    .pin = DRV_OPTION_Pin,
    .active_high = true,
    .is_output = true,
};

static const struct driver_gpio_config_t opt_mute_button_click_config =  
{
    .pport_impl = (void *) opt0_GPIO_Port,
    .pin = opt0_Pin,
    .active_high = false,
    .is_output = false,
};

static const struct driver_gpio_config_t opt_mute_tune_config =  
{
    .pport_impl = (void *) opt1_GPIO_Port,
    .pin = opt1_Pin,
    .active_high = false,
    .is_output = false,
};

static const struct driver_gpio_config_t opt_tune1_config =  
{
    .pport_impl = (void *) opt2_GPIO_Port,
    .pin = opt2_Pin,
    .active_high = false,
    .is_output = false,
};

static const struct driver_gpio_config_t opt_tune0_config =  
{
    .pport_impl = (void *) opt3_GPIO_Port,
    .pin = opt3_Pin,
    .active_high = false,
    .is_output = false,
};

static const struct driver_gpio_config_t opt_loud_config =  
{
    .pport_impl = (void *) opt4_GPIO_Port,
    .pin = opt4_Pin,
    .active_high = false,
    .is_output = false,
};

static const struct driver_gpio_config_t opt_show_lead_z_config =  
{
    .pport_impl = (void *) opt5_GPIO_Port,
    .pin = opt5_Pin,
    .active_high = false,
    .is_output = false,
};

// Hardware definitions of the buttons
static const struct driver_gpio_config_t button_10s_config = 
{
    .pport_impl = (void *) BUTTON_10S_GPIO_Port,
    .pin = BUTTON_10S_Pin,
    .active_high = false,
    .is_output = false,
};
static const struct driver_gpio_config_t button_30s_config = 
{
    .pport_impl = (void *) BUTTON_30S_GPIO_Port,
    .pin = BUTTON_30S_Pin,
    .active_high = false,
    .is_output = false,
};
static const struct driver_gpio_config_t button_1m_config = 
{
    .pport_impl = (void *) BUTTON_1M_GPIO_Port,
    .pin = BUTTON_1M_Pin,
    .active_high = false,
    .is_output = false,
};
static const struct driver_gpio_config_t button_3m_config = 
{
    .pport_impl = (void *) BUTTON_3M_GPIO_Port,
    .pin = BUTTON_3M_Pin,
    .active_high = false,
    .is_output = false,
};
static const struct driver_gpio_config_t button_5m_config = 
{
    .pport_impl = (void *) BUTTON_5M_GPIO_Port,
    .pin = BUTTON_5M_Pin,
    .active_high = false,
    .is_output = false,
};
static const struct driver_gpio_config_t button_10m_config = 
{
    .pport_impl = (void *) BUTTON_10M_GPIO_Port,
    .pin = BUTTON_10M_Pin,
    .active_high = false,
    .is_output = false,
};
static const struct driver_gpio_config_t button_15m_config = 
{
    .pport_impl = (void *) BUTTON_15M_GPIO_Port,
    .pin = BUTTON_15M_Pin,
    .active_high = false,
    .is_output = false,
};
static const struct driver_gpio_config_t button_cancel_config = 
{
    .pport_impl = (void *) BUTTON_CANCEL_GPIO_Port,
    .pin = BUTTON_CANCEL_Pin,
    .active_high = false,
    .is_output = false,
};

static const struct driver_pwm_config_t speaker_pwm_config = 
{
    .ptmr_impl = (void *) TIM1,
    .reg_period = (void *) &TIM1->ARR,
    .reg_duty = (void *) &TIM1->CCR3,
    .reg_on = (void *) &TIM1->CCER,
    .mask_on = TIM_CCER_CC3NE,
};

//sets loud option as 65%, quiet as 12%. 50% was not loudest for this waveform
#define DUTY_LOUD 65
#define DUTY_QUIET 12