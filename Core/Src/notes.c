#include "notes.h"
#include "tunes.h"
#include <string.h>
#include "driver_pwm.h"
#include "board_config.h"

static volatile uint32_t playing_note_tmr;
static uint32_t default_duty = 50;
static volatile struct driver_pwm_state_t speaker_pwm_state;

void pwm_init(void)
{
    (void) driver_pwm_init(&speaker_pwm_state, &speaker_pwm_config);
}

void set_default_duty(const uint32_t duty)
{
    default_duty = duty;
}

static uint16_t arr_for_note_name(const char* name)
{
    // split out the note name from the octave, starting at octave 2
    char note[4] = {0};
    strcpy(note, name);
    int oct_offset = note[strlen(note)-1] - '2';
    if (oct_offset < 0 || oct_offset > 5)
        return 0;

    note[strlen(note)-1] = '\0';    //cut off the octave number so we can look up note name
    for (uint16_t i = 0; i < sizeof(pitches)/sizeof(pitches[0]); i++)
    {
        if (!strcmp(pitches[i].name, note))
            return pitches[i].arr / (1 << oct_offset);
    }
    return 0;
}

void play_note(const note_t note, const enum tempo_e tempo_name)
{
    if (playing_note_tmr || tempo_name >= TEMPO_END)   //already playing a note, reject new note
        return;

    playing_note_tmr = note.length * tempos[tempo_name].quarter_note_len;

    if (!note.is_rest)
    {
        speaker_pwm_state.period = arr_for_note_name(note.pitch.name);
        speaker_pwm_state.duty = note.duty;
        if (0 == note.duty || note.duty >= 100) //not set, so assume 50%
        {
            speaker_pwm_state.duty = default_duty;
        }       
        speaker_pwm_state.on = true;
    }
    else
    {
        speaker_pwm_state.on = false;  
    }
    (void) driver_pwm_write(&speaker_pwm_state);
}

//called from timer irq handler
void dec_note_tmr(void)
{
    if (playing_note_tmr)
    {
        --playing_note_tmr;
        if (!playing_note_tmr)
        {
            //play next note from queue, if no more notes switch off
            if (!play_next_note())
            {
                speaker_pwm_state.on = false;
                (void) driver_pwm_write(&speaker_pwm_state);
            }
        }
    }
}
