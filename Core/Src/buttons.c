#include "buttons.h"
#include "driver_gpio.h"
#include "board_config.h"

static struct driver_gpio_state_t button_10s_state, button_30s_state, button_1m_state, button_3m_state, button_5m_state, button_10m_state, button_15m_state, button_cancel_state;

void buttons_init(void)
{
    (void) driver_gpio_init(&button_10s_state, &button_10s_config);
    (void) driver_gpio_init(&button_30s_state, &button_30s_config);
    (void) driver_gpio_init(&button_1m_state, &button_1m_config);
    (void) driver_gpio_init(&button_3m_state, &button_3m_config);
    (void) driver_gpio_init(&button_5m_state, &button_5m_config);
    (void) driver_gpio_init(&button_10m_state, &button_10m_config);
    (void) driver_gpio_init(&button_15m_state, &button_15m_config);
    (void) driver_gpio_init(&button_cancel_state, &button_cancel_config);
}

static bool button_port(const enum button_e button_num, struct driver_gpio_state_t **ppbutton_state)
{
    switch (button_num)
    {
        case BUTTON_10S:
            *ppbutton_state = &button_10s_state;
            break;
        case BUTTON_30S:
            *ppbutton_state = &button_30s_state;
            break;
        case BUTTON_1M:
            *ppbutton_state = &button_1m_state;
            break;
        case BUTTON_3M:
            *ppbutton_state = &button_3m_state;
            break;
        case BUTTON_5M:
            *ppbutton_state = &button_5m_state;
            break;
        case BUTTON_10M:
            *ppbutton_state = &button_10m_state;
            break;
        case BUTTON_15M:
            *ppbutton_state = &button_15m_state;
            break;
        case BUTTON_CANCEL:
            *ppbutton_state = &button_cancel_state;
            break;
        default:
            return false;
    }
    return true;
}

enum button_e read_buttons(void)
{
    enum button_e button_pressed = BUTTON_NONE;
    static enum button_e last_button_pressed = BUTTON_NONE;
    struct driver_gpio_state_t *pbutton_state = NULL;
    for (enum button_e button_num = BUTTON_10S; button_num < BUTTON_COUNT; button_num++)
    {
        if (button_port(button_num, &pbutton_state))
        {
            bool pressed;
            (void) driver_gpio_read(pbutton_state, &pressed);
            if (pressed)
                button_pressed = button_num;    //higher button numbers override lower ones so that cancel is highest priority
        }
    }
    if (last_button_pressed != BUTTON_NONE && button_pressed == BUTTON_NONE)    //button released
    {
        button_pressed = last_button_pressed;
        last_button_pressed = BUTTON_NONE;
        return button_pressed;
    }
    last_button_pressed = button_pressed;
    return BUTTON_NONE;
}
