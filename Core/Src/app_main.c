// Countdown Timer Application

#include "app_main.h"

struct app_state_t app_state;

static bool handle_button(enum button_e button_num, uint16_t *ptsecs)
{
  switch (button_num)
    {
        case BUTTON_10S:
            *ptsecs = 10;
            break;
        case BUTTON_30S:
            *ptsecs = 30;
            break;
        case BUTTON_1M:
            *ptsecs = 1 * 60;
            break;
        case BUTTON_3M:
            *ptsecs = 3 * 60;
            break;
        case BUTTON_5M:
            *ptsecs = 5 * 60;
            break;
        case BUTTON_10M:
            *ptsecs = 10 * 60;
            break;
        case BUTTON_15M:
            *ptsecs = 15 * 60;
            break;
        case BUTTON_CANCEL:
            *ptsecs = 0;
            return false;            
        default:
            return false;
    }
    return true;
}

void tmr_1ms_inc(void)
{
  app_state.tmr_1ms++;
}

void app_init(void)
{
  segs_init();
  led_bargraph_init();
  buttons_init();
  tunes_init();  
  fsm_user_states_init(&app_state.user_state, &app_state);
}

void app_run(void)
{
    // Run the state machine every 1ms
    if (app_state.tmr_1ms - app_state.tmr_1ms_last >= 1)
    {
      app_state.tmr_1ms_last = app_state.tmr_1ms;
      fsm_user_states_run(&app_state.user_state);
      refresh_display();
    }   
}

static void button_press_handler(struct app_state_t *papp_state)
{
  enum button_e button_num = read_buttons();
  if (button_num != BUTTON_NONE)
  {    
    read_options(&papp_state->bw_options);    
    if (handle_button(button_num, &papp_state->tsecs_remaining))
    {
      papp_state->tmr_1s_last = papp_state->tmr_1ms;  //restart free-running counter so that first second is consistent
      display_time_remaining(papp_state->tsecs_remaining, papp_state->bw_options);
      papp_state->tsecs_requested = papp_state->tsecs_remaining;
      display_bargraph(papp_state->tsecs_remaining, papp_state->tsecs_requested);
      fsm_user_states_event_send(&papp_state->user_state, USER_STATES_EVENT_BUTTON_PRESSED);
    }
    else
    {
      //cancel button so shutdown
      fsm_user_states_event_send(&papp_state->user_state, USER_STATES_EVENT_CANCEL_PRESSED);
    }
    play_button_beep(button_num, papp_state->bw_options);      
  }  
}

void fsm_user_states_sleep_entry(void *context)
{
	(void) context;
    processor_sleep();
}

void fsm_user_states_sleep_occupy(void *context)
{
  struct app_state_t *papp_state = context;
  button_press_handler(papp_state);
}

void fsm_user_states_counting_occupy(void *context)
{
  struct app_state_t *papp_state = context;
  button_press_handler(papp_state);
  
  if (papp_state->tmr_1ms - papp_state->tmr_1s_last >= 1000)
  {
    papp_state->tmr_1s_last = papp_state->tmr_1ms;
    
    --papp_state->tsecs_remaining;  // has to be > 0 at this point in this state
    display_time_remaining(papp_state->tsecs_remaining, papp_state->bw_options);
    display_bargraph(papp_state->tsecs_remaining, papp_state->tsecs_requested);
    if (papp_state->tsecs_remaining == 0)
    {
        //alarm goes off
        fsm_user_states_event_send(&papp_state->user_state, USER_STATES_EVENT_TIMED_OUT);
    }
  }
}

void fsm_user_states_presleep_entry(void *context)
{
  struct app_state_t *papp_state = context;
  struct bw_options_t bw_opts = papp_state->bw_options;
  bw_opts.show_leading_zeros = 0; //ensure display is completely off before going to sleep
  display_time_remaining(0, bw_opts);
  led_bargraph_only_led_on(LED_COUNT);  
  papp_state->tmr_shutdown = 3000;  //long enough for cancel beep to complete
}

void fsm_user_states_presleep_occupy(void *context)
{
  struct app_state_t *papp_state = context;
  button_press_handler(papp_state);
  if (--papp_state->tmr_shutdown == 0)    // has to be > 0 at this point in this state
  {
    fsm_user_states_event_send(&papp_state->user_state, USER_STATES_EVENT_PRESLEEP_COMPLETE);
  }
}

void fsm_user_states_complete_entry(void *context)
{
  struct app_state_t *papp_state = context;
  play_tune(papp_state->bw_options);
  papp_state->tmr_spinner = 100;  //in 50ms increments  
}

void fsm_user_states_complete_occupy(void *context)
{
  struct app_state_t *papp_state = context;
  static uint32_t last_50ms;    
  if (papp_state->tmr_spinner)
  {
    if (papp_state->tmr_1ms - last_50ms >= 50)
    {
      last_50ms = papp_state->tmr_1ms;
      seg_spinner();
      bargraph_spinner();
      if (--papp_state->tmr_spinner == 0)
      { //all off
        fsm_user_states_event_send(&papp_state->user_state, USER_STATES_EVENT_TUNE_COMPLETED);
      }
    }
  }
}
