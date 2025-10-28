#include "sevenseg.h"

static const segmentLUT_t segmentLUT[] = {
  	{'0', 63},
    {'1', 6},
    {'2', 91},
    {'3', 79},
    {'4', 102},
    {'5', 109},
    {'6', 125},
    {'7', 7},
    {'8', 127},
    {'9', 111},	
};

//char to one 7-seg
bool char_to_segs(const char c, segmentLUT_t *const psegs)
{
    segmentLUT_t const *ps = segmentLUT;
    for (unsigned int i = 0; i < sizeof(segmentLUT)/sizeof(segmentLUT_t); i++)
    {
        if (ps->ch == c)
        {
        	psegs->segs = segmentLUT[i].segs;
        	psegs->ch = segmentLUT[i].ch;
            return true;
        }
        ++ps;
    }
    return false;
}

//0-99 to 2x 7-segs
static bool num_to_2segs(const uint8_t num, segmentLUT_t *psegs)
{
    uint8_t tens = num / 10;
    uint8_t ones = num - (uint8_t)(tens * 10);
    if (!char_to_segs(tens + '0', psegs))
        return false;
    if (!char_to_segs(ones + '0', ++psegs))
        return false;
    return true;
}

static void tsecs_to_mins_secs(const uint16_t tsecs, uint8_t *const pmins, uint8_t *const psecs)
{
    *pmins = (uint8_t)(tsecs / 60);
    *psecs = (uint8_t)(tsecs - (*pmins * 60));
}

//total seconds ie 15mins = 900 to 4x seven segment displays 15:00
bool secs_to_4segs(const uint16_t tsecs, segmentLUT_t *const psegs, const struct bw_options_t bw_opts)
{
    uint8_t mins, secs;
    tsecs_to_mins_secs(tsecs, &mins, &secs);
    if (!num_to_2segs(mins, psegs))
        return false;
    if (!num_to_2segs(secs, psegs+2))
        return false;

    if (!bw_opts.show_leading_zeros)
    {
        //remove leading zeros
        for (segmentLUT_t *ps = psegs; ps < psegs+4; ps++)
        {
            if (ps->ch == '0')
            {
                ps->segs = 0;
            }
            else    // as soon as we find a non-zero, exit the loop, leaving remaining non-leading zeros intact
            {
                break;
            }
        }
    }

    return true;
}

