#pragma once
#include "main.h"
#include <stdint.h>

typedef struct pitches_t
{
	char* name;         //eg "C#2"
	uint16_t arr;       //auto reload register value, 16-bit limit, calculated from prescaler using a spreadsheet
} pitches_t;

static const pitches_t pitches[] = {	
	{"C", 61152},
	{"C#", 57720},
	{"D", 54481},
	{"D#", 51427},
	{"E", 48537},
	{"F", 45813},
	{"F#", 43243},
	{"G", 40816},
	{"G#", 38524},
	{"A", 36363},
	{"A#", 34322},
	{"B", 32396}
};

typedef struct note_t
{
	uint32_t length;
	pitches_t pitch;
	uint16_t is_rest;
	uint16_t duty;
} note_t;

enum tempo_e {TEMPO_SLOW, TEMPO_MEDIUM, TEMPO_FAST, TEMPO_VFAST, TEMPO_END};

typedef struct tempo_t
{
    enum tempo_e tempo_name;
    uint32_t quarter_note_len;  //in ms
} tempo_t;

static const tempo_t tempos[] = 
{
    {TEMPO_SLOW, 400},
    {TEMPO_MEDIUM, 200},
    {TEMPO_FAST, 100},
	{TEMPO_VFAST, 10},
};

void play_note(const note_t note, const enum tempo_e tempo_name);
void dec_note_tmr(void);
void set_default_duty(const uint32_t duty);
void pwm_init(void);
