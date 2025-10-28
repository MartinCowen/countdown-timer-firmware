#pragma once
#include "main.h"
#include "notes.h"
#include "buttons.h"
#include "options.h"

void play_tune(struct bw_options_t bw_opts);
int play_next_note(void);
void play_button_beep(const enum button_e button_num, const struct bw_options_t bw_opts);
void tunes_init(void);
