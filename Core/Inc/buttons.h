#pragma once
#include "main.h"
#include <stdbool.h>

enum button_e
{
    BUTTON_NONE,
    BUTTON_10S,
    BUTTON_30S,
    BUTTON_1M,
    BUTTON_3M,
    BUTTON_5M,
    BUTTON_10M,
    BUTTON_15M,
    BUTTON_CANCEL,
    BUTTON_COUNT
};

enum button_e read_buttons(void);
void buttons_init(void);
