#pragma once
#include "main.h"
#include <stdbool.h>
#include <stdint.h>

struct bw_options_t
{
    bool mute_button_click;         //1
    bool mute_tune;                 //2
    unsigned int tune_number;       //3,4
    bool loud;                      //5
    bool show_leading_zeros;        //6
    bool unused_1;                  //7
    bool unused_2;                  //8
};

void read_options(struct bw_options_t *const poptions);
