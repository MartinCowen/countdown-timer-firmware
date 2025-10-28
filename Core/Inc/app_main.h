#pragma once

#include "main.h"
#include "led_bargraph.h"
#include "buttons.h"
#include "driver_segs.h"
#include "tunes.h"
#include "options.h"
#include "bsp_stm32_c031c6.h"
#include "..\state_machines\fsm_status.h"
#include "..\state_machines\fsm_user_states.h"
#include "..\state_machines\fsm_user_states_impl.h"

struct app_state_t
{
  volatile uint32_t tmr_1ms;    //updated in interrupt
  uint16_t tsecs_remaining; //max 900
  uint16_t tsecs_requested; //max 900
  uint32_t tmr_1s_last;
  uint32_t tmr_spinner;
  uint32_t tmr_shutdown;
  uint32_t tmr_1ms_last;
  struct bw_options_t bw_options;
  struct fsm_user_states_t user_state;
};


void tmr_1ms_inc(void);
void app_init(void);
void app_run(void);
