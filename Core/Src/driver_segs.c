#include "driver_segs.h"
#include "driver_gpio.h"
#include "board_config.h"

static enum display_digit_e {DIGIT1, DIGIT2, DIGIT3, DIGIT4, DIGIT_END} fbuf_digit;
static segmentLUT_t fbuf[DIGIT_END];    //frame buffer

static struct driver_gpio_state_t seg_a_state, seg_b_state, seg_c_state, seg_d_state, seg_e_state, seg_f_state, seg_g_state;
static struct driver_gpio_state_t dig_1_state, dig_2_state, dig_3_state, dig_4_state;

void segs_init(void)
{
    (void) driver_gpio_init(&seg_a_state, &seg_a_config);
    (void) driver_gpio_init(&seg_b_state, &seg_b_config);
    (void) driver_gpio_init(&seg_c_state, &seg_c_config);
    (void) driver_gpio_init(&seg_d_state, &seg_d_config);
    (void) driver_gpio_init(&seg_e_state, &seg_e_config);
    (void) driver_gpio_init(&seg_f_state, &seg_f_config);
    (void) driver_gpio_init(&seg_g_state, &seg_g_config);
    (void) driver_gpio_init(&dig_1_state, &dig_1_config);
    (void) driver_gpio_init(&dig_2_state, &dig_2_config);
    (void) driver_gpio_init(&dig_3_state, &dig_3_config);
    (void) driver_gpio_init(&dig_4_state, &dig_4_config);
}

static void drive_segs(segmentLUT_t *const psegs)
{    
    (void) driver_gpio_write(&seg_a_state, psegs->segs & 0x01);
    (void) driver_gpio_write(&seg_b_state, psegs->segs & 0x02);
    (void) driver_gpio_write(&seg_c_state, psegs->segs & 0x04);
    (void) driver_gpio_write(&seg_d_state, psegs->segs & 0x08);
    (void) driver_gpio_write(&seg_e_state, psegs->segs & 0x10);
    (void) driver_gpio_write(&seg_f_state, psegs->segs & 0x20);
    (void) driver_gpio_write(&seg_g_state, psegs->segs & 0x40);
}

static bool drive_dig_mux(const enum display_digit_e dig)
{
    switch (dig)
    {
        case DIGIT1:            
            (void) driver_gpio_write(&dig_1_state, true);
            (void) driver_gpio_write(&dig_2_state, false);
            (void) driver_gpio_write(&dig_3_state, false);
            (void) driver_gpio_write(&dig_4_state, false);
            break;
        case DIGIT2:
            (void) driver_gpio_write(&dig_1_state, false);
            (void) driver_gpio_write(&dig_2_state, true);
            (void) driver_gpio_write(&dig_3_state, false);
            (void) driver_gpio_write(&dig_4_state, false);
            break;
        case DIGIT3:
            (void) driver_gpio_write(&dig_1_state, false);
            (void) driver_gpio_write(&dig_2_state, false);
            (void) driver_gpio_write(&dig_3_state, true);
            (void) driver_gpio_write(&dig_4_state, false);
            break;
        case DIGIT4:
            (void) driver_gpio_write(&dig_1_state, false);
            (void) driver_gpio_write(&dig_2_state, false);
            (void) driver_gpio_write(&dig_3_state, false);
            (void) driver_gpio_write(&dig_4_state, true);
            break;
        default:
            (void) driver_gpio_write(&dig_1_state, false);
            (void) driver_gpio_write(&dig_2_state, false);
            (void) driver_gpio_write(&dig_3_state, false);
            (void) driver_gpio_write(&dig_4_state, false);
            return false;
            break;
    }
    return true;
}

static bool drive_dig(const enum display_digit_e dig, segmentLUT_t *const psegs)
{
    drive_dig_mux(DIGIT_END);   //all digits mux off
    drive_segs(psegs);
    if (!drive_dig_mux(dig))
        return false;
    return true;
}

bool display_time_remaining(const uint16_t tsecs, const struct bw_options_t bw_opts)
{
    if (!secs_to_4segs(tsecs, fbuf, bw_opts))
        return false;
        
    return true;
}

void seg_spinner(void)
{
    static uint8_t bw_segs = 1;
    for (uint8_t dig = DIGIT1; dig < DIGIT_END; dig++)
    {
        fbuf[dig].segs = bw_segs;
    }
    bw_segs <<= 1;
    if (bw_segs & 0x40)
        bw_segs = 1;    
}

void refresh_display(void)
{   //call every ms to mux the display digits, using data from frame buffer
    if (drive_dig(fbuf_digit, fbuf+fbuf_digit))
    {
        if (++fbuf_digit >= DIGIT_END)
        {
            fbuf_digit = 0;        
        }
    }
    else
    {
        fbuf_digit = 0;
    }
}

