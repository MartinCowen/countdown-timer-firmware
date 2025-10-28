#include "led_bargraph.h"
#include "driver_gpio.h"
#include "board_config.h"

static struct driver_gpio_state_t led_states[LED_COUNT];

void led_bargraph_init(void)
{
    for (int i = 0; i < LED_COUNT; i++)
        (void) driver_gpio_init(&led_states[i], &led_configs[i]);
}

static void led_bargraph_led_drive(const enum led_num_e led_num, const bool on)
{
    if (led_num < LED_COUNT)
    {
        driver_gpio_write(&led_states[led_num], on);    
    }    
}

void led_bargraph_only_led_on(const enum led_num_e led_num)
{
    for (enum led_num_e i = LED_1; i < LED_COUNT; i++)
    {
        if (i == led_num)
        {
            led_bargraph_led_drive(i, true);
        }
        else
        {
            led_bargraph_led_drive(i, false);
        }
    }
}

static void led_bargraph_fill_up(const enum led_num_e led_num)
{
    for (enum led_num_e i = LED_10; ; i--)
    {        
        if (led_num >= LED_10-i)
        {
            led_bargraph_led_drive(i, true);
        }
        else
        {
            led_bargraph_led_drive(i, false);
        }
        if (i == LED_1) //test at end of loop
            break;
    }
}

void display_bargraph(const uint32_t tsecs_rem, const uint32_t tsecs_req)
{
    const uint32_t pc_leftx10 = (1000 * tsecs_rem)/tsecs_req;

    led_bargraph_fill_up((1000-pc_leftx10)/100);
}

void bargraph_spinner(void)
{
    static enum led_num_e i = LED_COUNT;
    led_bargraph_only_led_on(--i);
    if (i == 0)
    {
        i = LED_COUNT;
    }
}
