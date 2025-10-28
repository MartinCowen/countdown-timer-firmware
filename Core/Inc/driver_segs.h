#pragma once
#include "main.h"
#include "sevenseg.h"
#include "options.h"

bool display_time_remaining(const uint16_t tsecs, const struct bw_options_t bw_opts);
void refresh_display(void);
void seg_spinner(void);
void segs_init(void);
