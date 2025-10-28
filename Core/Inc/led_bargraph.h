#pragma once

#include "main.h"
#include <stdbool.h>

enum led_num_e {LED_1, LED_2, LED_3, LED_4, LED_5, LED_6, LED_7, LED_8, LED_9, LED_10, LED_COUNT};

void led_bargraph_init(void);
void led_bargraph_only_led_on(const enum led_num_e led_num);
void display_bargraph(const uint32_t tsecs_rem, const uint32_t tsecs_req);
void bargraph_spinner(void);
