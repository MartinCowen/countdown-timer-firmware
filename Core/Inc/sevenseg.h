#pragma once
#include "main.h"
#include "options.h"
#include <stdint.h>
#include <stdbool.h>


typedef struct segmentLUT_t
{
	char ch;
	uint8_t segs;
} segmentLUT_t;


bool secs_to_4segs(const uint16_t tsecs, segmentLUT_t *const psegs, const struct bw_options_t bw_opts);
bool char_to_segs(const char c, segmentLUT_t *const psegs);