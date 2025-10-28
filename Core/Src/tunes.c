#include "tunes.h"
#include "board_config.h"

static int tune_idx;
static int note_idx;
static int tempo = TEMPO_MEDIUM;
#define SINGLE_BEEP -1
#define NUM_TUNES 4

static const note_t tune1[] =   //F Maj 1st inversion ascending, https://muted.io/f-major-chord/
{
    {.length = 2, .pitch.name = "A4"},
    {.length = 2, .pitch.name = "C5"},
    {.length = 4, .pitch.name = "F5"},
};

static const note_t tune2[] =   //G Maj 1st inversion ascending, https://muted.io/g-major-chord/
{
    {.length = 2, .pitch.name = "B4"},
    {.length = 2, .pitch.name = "D5"},
    {.length = 4, .pitch.name = "G5"},
};

static const note_t tune3[] =   //G Maj 1st inversion ascending, https://muted.io/g-major-chord/
{
    {.length = 1, .pitch.name = "B4"},
    {.length = 1, .pitch.name = "D5"},
    {.length = 1, .pitch.name = "B4"},
    {.length = 1, .pitch.name = "D5"},
    {.length = 4, .pitch.name = "G5"},
};
static const note_t tune4[] =   //A minor
{
    {.length = 1, .pitch.name = "A4"},
    {.length = 1, .pitch.name = "C5"},
    {.length = 1, .pitch.name = "A4"},
    {.length = 1, .pitch.name = "C5"},
    {.length = 4, .pitch.name = "E5"},
};

static const note_t tune_end[] = {{0}};

static const note_t* tunes[] =
{
    tune1,
    tune2,
    tune3,
    tune4,
    tune_end,    
};

int play_next_note(void)
{
    if (tune_idx >= 0 && tune_idx < NUM_TUNES)
    {
        const note_t *ptune = tunes[tune_idx];  //current tune
        
        // check that note is within current tune, ie that we haven't run into the next tune.
        if (note_idx < tunes[tune_idx+1] - ptune)
        {
            note_t note = *(ptune + note_idx);
            play_note(note, tempo);
            ++note_idx;
            return 1;   //tune is still in progress
        }
        else
        {
            return 0;   //finished
        }
    }
    else
        return 0;
}

void play_tune(const struct bw_options_t bw_opts)
{
    //starts a tune, even if another one was playing.
    if (bw_opts.mute_tune)
    {
        return;
    }

    tune_idx = (int) bw_opts.tune_number;
    note_idx = 0;
    (void) play_next_note();
}

static void beep_per_button(const enum button_e button_num, note_t *const pnote)
{
  pnote->length = 8;
  pnote->is_rest = 0;
  pnote->duty = 0;	//default to 50%
  tune_idx = SINGLE_BEEP;
  switch (button_num)
  {
    case BUTTON_10S:
        pnote->pitch.name = "C5";
        break;
    case BUTTON_30S:
        pnote->pitch.name = "D5";
        break;
    case BUTTON_1M:
        pnote->pitch.name = "E5";
        break;
    case BUTTON_3M:
        pnote->pitch.name = "F5";
        break;
    case BUTTON_5M:
        pnote->pitch.name = "G5";
        break;
    case BUTTON_10M:
        pnote->pitch.name = "A5";
        break;
    case BUTTON_15M:
        pnote->pitch.name = "B5";
        break;
    case BUTTON_CANCEL:
        pnote->length = 16;
        pnote->pitch.name = "C4";
        break;
    default:
        pnote->is_rest = 1;
        break;
  }
}

void play_button_beep(const enum button_e button_num, const struct bw_options_t bw_opts)
{
    set_default_duty(bw_opts.loud ? DUTY_LOUD : DUTY_QUIET);   

    if (bw_opts.mute_button_click)
    {
        return;
    }

    note_t note;
    beep_per_button(button_num, &note);
    play_note(note, TEMPO_VFAST);
}

void tunes_init(void)
{
    pwm_init();
}
