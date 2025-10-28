#include "CppUTest/TestHarness.h"

extern "C"
{
	/*
	 * C-only include files
	 */
    #include "../Core/state_machines/fsm_user_states.h"
    #include "app_main.h"
    #include "led_bargraph.h"
    #include "buttons.h"
    #include "driver_segs.h"
}

TEST_GROUP(FSM)
{
    void setup()
    {
        led_bargraph_init();
        buttons_init();
        segs_init();
    }

    void teardown()
    {
    }
};

TEST(FSM, init)
{
    //Check that the FSM correctly initialises
    struct fsm_user_states_t fsm = {._initialised = false, ._context = NULL, ._current_state = USER_STATES_STATE_UNINIT, .event = USER_STATES_EVENT_NONE};
    struct app_state_t test_app_state;
    FSM_STATUS status = fsm_user_states_init(&fsm, &test_app_state);
    LONGS_EQUAL(FSM_OK, status);
    LONGS_EQUAL(true, fsm._initialised);
    enum fsm_user_states_states_enum out;
    fsm_user_states_current_state_get(&fsm, &out);
    LONGS_EQUAL(USER_STATES_STATE_PRESLEEP, out);
}

TEST(FSM, uninit_to_presleep)
{
    // Check that the transition from unint to presleep state works and we stay in presleep
    struct fsm_user_states_t fsm = {._initialised = false, ._context = NULL, ._current_state = USER_STATES_STATE_UNINIT, .event = USER_STATES_EVENT_NONE};
    struct app_state_t test_app_state;
    FSM_STATUS status = fsm_user_states_init(&fsm, &test_app_state);
    LONGS_EQUAL(FSM_OK, status);
    status = fsm_user_states_event_send(&fsm, USER_STATES_EVENT_NONE);
    LONGS_EQUAL(FSM_OK, status);    //check queue isnt full
    fsm_user_states_run(&fsm);
    LONGS_EQUAL(USER_STATES_STATE_PRESLEEP, fsm._current_state);
    // Run again to check that it doesn't move on
    fsm_user_states_run(&fsm);
    LONGS_EQUAL(USER_STATES_STATE_PRESLEEP, fsm._current_state);
}

TEST(FSM, presleep_to_sleep)
{
    struct fsm_user_states_t fsm = {._initialised = false, ._context = NULL, ._current_state = USER_STATES_STATE_UNINIT, .event = USER_STATES_EVENT_NONE};
    struct app_state_t test_app_state;
    FSM_STATUS status = fsm_user_states_init(&fsm, &test_app_state);
    fsm._current_state = USER_STATES_STATE_PRESLEEP;
    status = fsm_user_states_event_send(&fsm, USER_STATES_EVENT_PRESLEEP_COMPLETE);
    LONGS_EQUAL(FSM_OK, status);    //check queue isnt full
    fsm_user_states_run(&fsm);
    LONGS_EQUAL(USER_STATES_STATE_SLEEP, fsm._current_state);
}

TEST(FSM, presleep_to_counting)
{
    struct fsm_user_states_t fsm = {._initialised = false, ._context = NULL, ._current_state = USER_STATES_STATE_UNINIT, .event = USER_STATES_EVENT_NONE};
    struct app_state_t test_app_state;
    FSM_STATUS status = fsm_user_states_init(&fsm, &test_app_state);
    fsm._current_state = USER_STATES_STATE_PRESLEEP;
    status = fsm_user_states_event_send(&fsm, USER_STATES_EVENT_BUTTON_PRESSED);
    LONGS_EQUAL(FSM_OK, status);    //check queue isnt full
    fsm_user_states_run(&fsm);
    LONGS_EQUAL(USER_STATES_STATE_COUNTING, fsm._current_state);
}

TEST(FSM, sleep_to_counting)
{
    struct fsm_user_states_t fsm = {._initialised = false, ._context = NULL, ._current_state = USER_STATES_STATE_UNINIT, .event = USER_STATES_EVENT_NONE};
    struct app_state_t test_app_state;
    FSM_STATUS status = fsm_user_states_init(&fsm, &test_app_state);
    fsm._current_state = USER_STATES_STATE_SLEEP;
    status = fsm_user_states_event_send(&fsm, USER_STATES_EVENT_BUTTON_PRESSED);
    LONGS_EQUAL(FSM_OK, status);    //check queue isnt full
    fsm_user_states_run(&fsm);
    LONGS_EQUAL(USER_STATES_STATE_COUNTING, fsm._current_state);
}

TEST(FSM, sleep_to_presleep)
{
    struct fsm_user_states_t fsm = {._initialised = false, ._context = NULL, ._current_state = USER_STATES_STATE_UNINIT, .event = USER_STATES_EVENT_NONE};
    struct app_state_t test_app_state;
    FSM_STATUS status = fsm_user_states_init(&fsm, &test_app_state);
    fsm._current_state = USER_STATES_STATE_SLEEP;
    status = fsm_user_states_event_send(&fsm, USER_STATES_EVENT_CANCEL_PRESSED);
    LONGS_EQUAL(FSM_OK, status);    //check queue isnt full
    fsm_user_states_run(&fsm);
    LONGS_EQUAL(USER_STATES_STATE_PRESLEEP, fsm._current_state);
}

TEST(FSM, counting_to_counting)
{
    struct fsm_user_states_t fsm = {._initialised = false, ._context = NULL, ._current_state = USER_STATES_STATE_UNINIT, .event = USER_STATES_EVENT_NONE};
    struct app_state_t test_app_state;
    FSM_STATUS status = fsm_user_states_init(&fsm, &test_app_state);
    fsm._current_state = USER_STATES_STATE_COUNTING;
    status = fsm_user_states_event_send(&fsm, USER_STATES_EVENT_BUTTON_PRESSED);
    LONGS_EQUAL(FSM_OK, status);    //check queue isnt full
    test_app_state.tsecs_requested = 1; //avoid div 0
    fsm_user_states_run(&fsm);
    LONGS_EQUAL(USER_STATES_STATE_COUNTING, fsm._current_state);
}

TEST(FSM, counting_to_presleep)
{
    struct fsm_user_states_t fsm = {._initialised = false, ._context = NULL, ._current_state = USER_STATES_STATE_UNINIT, .event = USER_STATES_EVENT_NONE};
    struct app_state_t test_app_state;
    FSM_STATUS status = fsm_user_states_init(&fsm, &test_app_state);
    fsm._current_state = USER_STATES_STATE_COUNTING;
    status = fsm_user_states_event_send(&fsm, USER_STATES_EVENT_CANCEL_PRESSED);
    LONGS_EQUAL(FSM_OK, status);    //check queue isnt full
    fsm_user_states_run(&fsm);
    LONGS_EQUAL(USER_STATES_STATE_PRESLEEP, fsm._current_state);
}

TEST(FSM, counting_to_complete)
{
    struct fsm_user_states_t fsm = {._initialised = false, ._context = NULL, ._current_state = USER_STATES_STATE_UNINIT, .event = USER_STATES_EVENT_NONE};
    struct app_state_t test_app_state;
    FSM_STATUS status = fsm_user_states_init(&fsm, &test_app_state);
    fsm._current_state = USER_STATES_STATE_COUNTING;
    status = fsm_user_states_event_send(&fsm, USER_STATES_EVENT_TIMED_OUT);
    LONGS_EQUAL(FSM_OK, status);    //check queue isnt full
    fsm_user_states_run(&fsm);
    LONGS_EQUAL(USER_STATES_STATE_COMPLETE, fsm._current_state);
}

TEST(FSM, complete_to_presleep)
{
    struct fsm_user_states_t fsm = {._initialised = false, ._context = NULL, ._current_state = USER_STATES_STATE_UNINIT, .event = USER_STATES_EVENT_NONE};
    struct app_state_t test_app_state;
    FSM_STATUS status = fsm_user_states_init(&fsm, &test_app_state);
    fsm._current_state = USER_STATES_STATE_COMPLETE;
    status = fsm_user_states_event_send(&fsm, USER_STATES_EVENT_TUNE_COMPLETED);
    LONGS_EQUAL(FSM_OK, status);    //check queue isnt full
    fsm_user_states_run(&fsm);
    LONGS_EQUAL(USER_STATES_STATE_PRESLEEP, fsm._current_state);
}
