#include "options.h"
#include "driver_gpio.h"
#include "board_config.h"

void read_options(struct bw_options_t *const poptions)
{   //options DIP switch pullups are only powered during reading to save power.
    //Inputs are pulled up when switch is open, so invert logic here. On is down position.
    //Opt0 is nearest corner of board, labelled 8 on DIP switch

    struct driver_gpio_state_t drv_option_state, opt_mute_button_click_state, opt_mute_tune_state, opt_tune0_state, opt_tune1_state, opt_loud_state, opt_show_lead_z_state;
    (void) driver_gpio_init(&drv_option_state, &drv_option_config);
    (void) driver_gpio_init(&opt_mute_button_click_state, &opt_mute_button_click_config);
    (void) driver_gpio_init(&opt_mute_tune_state, &opt_mute_tune_config);
    (void) driver_gpio_init(&opt_tune0_state, &opt_tune0_config);
    (void) driver_gpio_init(&opt_tune1_state, &opt_tune1_config);
    (void) driver_gpio_init(&opt_loud_state, &opt_loud_config);
    (void) driver_gpio_init(&opt_show_lead_z_state, &opt_show_lead_z_config);
  
    
    (void) driver_gpio_write(&drv_option_state, true);    
    (void) driver_gpio_read(&opt_mute_button_click_state, &poptions->mute_button_click);    
    (void) driver_gpio_read(&opt_mute_tune_state, &poptions->mute_tune);    

    bool tune_number[2];
    (void) driver_gpio_read(&opt_tune0_state, &tune_number[0]);
    (void) driver_gpio_read(&opt_tune1_state, &tune_number[1]);
    poptions->tune_number = tune_number[0] | (tune_number[1] << 1);
    
    (void) driver_gpio_read(&opt_loud_state, &poptions->loud);
    (void) driver_gpio_read(&opt_show_lead_z_state, &poptions->show_leading_zeros);
    
    (void) driver_gpio_write(&drv_option_state, false);
}
