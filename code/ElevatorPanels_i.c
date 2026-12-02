/* WARNING if type checker is not performed, translation could contain errors ! */

#include "ElevatorPanels.h"

/* Clause SEES */
#include "ElevatorContext.h"

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */

/* Array and record constants */
/* Clause CONCRETE_VARIABLES */

static ElevatorPanels__BUTTON_LED_STATES ElevatorPanels__dir_up_led_arr[ElevatorContext__MAX_FLOOR+1];
static ElevatorPanels__BUTTON_LED_STATES ElevatorPanels__dir_down_led_arr[ElevatorContext__MAX_FLOOR+1];
static ElevatorPanels__BUTTON_PRESS_STATES ElevatorPanels__dir_up_press_arr[ElevatorContext__MAX_FLOOR+1];
static ElevatorPanels__BUTTON_PRESS_STATES ElevatorPanels__dir_down_press_arr[ElevatorContext__MAX_FLOOR+1];
static ElevatorPanels__BUTTON_LED_STATES ElevatorPanels__floor_led_arr[ElevatorContext__MAX_FLOOR+1];
static ElevatorPanels__BUTTON_PRESS_STATES ElevatorPanels__floor_press_arr[ElevatorContext__MAX_FLOOR+1];
static ElevatorPanels__BUTTON_LED_STATES ElevatorPanels__door_led_arr[2];
static ElevatorPanels__BUTTON_PRESS_STATES ElevatorPanels__door_press_arr[2];
static int32_t ElevatorPanels__panel_curr_floor_c;
static ElevatorPanels__PANEL_DIR_STATES ElevatorPanels__panel_curr_direction_c;
static bool ElevatorPanels__excess_weight_indicator_c;
static bool ElevatorPanels__maintenance_indicator_c;
static bool ElevatorPanels__pend_fl_off_arr[ElevatorContext__MAX_FLOOR+1];
static bool ElevatorPanels__pend_fl_on_arr[ElevatorContext__MAX_FLOOR+1];
static bool ElevatorPanels__fl_off_first_arr[ElevatorContext__MAX_FLOOR+1];
static bool ElevatorPanels__fl_on_first_arr[ElevatorContext__MAX_FLOOR+1];
static bool ElevatorPanels__pend_up_off_arr[ElevatorContext__MAX_FLOOR+1];
static bool ElevatorPanels__pend_down_off_arr[ElevatorContext__MAX_FLOOR+1];
static bool ElevatorPanels__up_off_first_arr[ElevatorContext__MAX_FLOOR+1];
static bool ElevatorPanels__down_off_first_arr[ElevatorContext__MAX_FLOOR+1];
static bool ElevatorPanels__pend_door_off_arr[2];
static bool ElevatorPanels__door_off_first_arr[2];
/* Clause INITIALISATION */
void ElevatorPanels__INITIALISATION(void)
{
    
    unsigned int i = 0;
    for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
    {
        ElevatorPanels__dir_up_led_arr[i] = ElevatorPanels__button_led_inactive;
    }
    for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
    {
        ElevatorPanels__dir_down_led_arr[i] = ElevatorPanels__button_led_inactive;
    }
    for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
    {
        ElevatorPanels__dir_up_press_arr[i] = ElevatorPanels__button_released;
    }
    for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
    {
        ElevatorPanels__dir_down_press_arr[i] = ElevatorPanels__button_released;
    }
    for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
    {
        ElevatorPanels__floor_led_arr[i] = ElevatorPanels__button_led_inactive;
    }
    for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
    {
        ElevatorPanels__floor_press_arr[i] = ElevatorPanels__button_released;
    }
    for(i = 0; i <= ElevatorPanels__BUTTON_DOOR_OPTIONS__max-1;i++)
    {
        ElevatorPanels__door_led_arr[i] = ElevatorPanels__button_led_inactive;
    }
    for(i = 0; i <= ElevatorPanels__BUTTON_DOOR_OPTIONS__max-1;i++)
    {
        ElevatorPanels__door_press_arr[i] = ElevatorPanels__button_released;
    }
    ElevatorPanels__panel_curr_floor_c = ElevatorContext__MIN_FLOOR;
    ElevatorPanels__panel_curr_direction_c = ElevatorPanels__panel_dir_inactive;
    ElevatorPanels__excess_weight_indicator_c = false;
    ElevatorPanels__maintenance_indicator_c = false;
    for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
    {
        ElevatorPanels__pend_fl_off_arr[i] = false;
    }
    for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
    {
        ElevatorPanels__pend_fl_on_arr[i] = false;
    }
    for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
    {
        ElevatorPanels__fl_off_first_arr[i] = false;
    }
    for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
    {
        ElevatorPanels__fl_on_first_arr[i] = false;
    }
    for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
    {
        ElevatorPanels__pend_up_off_arr[i] = false;
    }
    for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
    {
        ElevatorPanels__pend_down_off_arr[i] = false;
    }
    for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
    {
        ElevatorPanels__up_off_first_arr[i] = false;
    }
    for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
    {
        ElevatorPanels__down_off_first_arr[i] = false;
    }
    for(i = 0; i <= ElevatorPanels__BUTTON_DOOR_OPTIONS__max-1;i++)
    {
        ElevatorPanels__pend_door_off_arr[i] = false;
    }
    for(i = 0; i <= ElevatorPanels__BUTTON_DOOR_OPTIONS__max-1;i++)
    {
        ElevatorPanels__door_off_first_arr[i] = false;
    }
}

/* Clause OPERATIONS */

void ElevatorPanels__press_dir_button(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir)
{
    if(ddir == ElevatorContext__button_dir_up)
    {
        ElevatorPanels__dir_up_press_arr[ffloor] = ElevatorPanels__button_press;
    }
    else
    {
        ElevatorPanels__dir_down_press_arr[ffloor] = ElevatorPanels__button_press;
    }
}

void ElevatorPanels__release_dir_button(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir)
{
    if(ddir == ElevatorContext__button_dir_up)
    {
        ElevatorPanels__dir_up_press_arr[ffloor] = ElevatorPanels__button_released;
    }
    else
    {
        ElevatorPanels__dir_down_press_arr[ffloor] = ElevatorPanels__button_released;
    }
}

void ElevatorPanels__press_floor_button(int32_t ffloor)
{
    ElevatorPanels__floor_press_arr[ffloor] = ElevatorPanels__button_press;
}

void ElevatorPanels__release_floor_button(int32_t ffloor)
{
    ElevatorPanels__floor_press_arr[ffloor] = ElevatorPanels__button_released;
}

void ElevatorPanels__press_door_button(ElevatorPanels__BUTTON_DOOR_OPTIONS dbutton)
{
    ElevatorPanels__door_press_arr[dbutton] = ElevatorPanels__button_press;
    ElevatorPanels__door_led_arr[dbutton] = ElevatorPanels__button_led_active;
    ElevatorPanels__pend_door_off_arr[dbutton] = false;
    ElevatorPanels__door_off_first_arr[dbutton] = false;
}

void ElevatorPanels__release_door_button(ElevatorPanels__BUTTON_DOOR_OPTIONS dbutton)
{
    {
        ElevatorPanels__BUTTON_LED_STATES led_st;
        
        ElevatorPanels__door_press_arr[dbutton] = ElevatorPanels__button_released;
        led_st = ElevatorPanels__door_led_arr[dbutton];
        if(led_st == ElevatorPanels__button_led_active)
        {
            ElevatorPanels__door_led_arr[dbutton] = ElevatorPanels__button_led_inactive;
            ElevatorPanels__pend_door_off_arr[dbutton] = false;
            ElevatorPanels__door_off_first_arr[dbutton] = false;
        }
    }
}

void ElevatorPanels__press_floor_button_and_blink_off(int32_t ffloor)
{
    ElevatorPanels__floor_press_arr[ffloor] = ElevatorPanels__button_press;
    ElevatorPanels__floor_led_arr[ffloor] = ElevatorPanels__button_led_blinking;
    ElevatorPanels__pend_fl_off_arr[ffloor] = true;
    ElevatorPanels__pend_fl_on_arr[ffloor] = false;
    ElevatorPanels__fl_off_first_arr[ffloor] = true;
    ElevatorPanels__fl_on_first_arr[ffloor] = false;
}

void ElevatorPanels__press_dir_button_and_blink_off(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir)
{
    if(ddir == ElevatorContext__button_dir_up)
    {
        ElevatorPanels__dir_up_press_arr[ffloor] = ElevatorPanels__button_press;
        ElevatorPanels__dir_up_led_arr[ffloor] = ElevatorPanels__button_led_blinking;
        ElevatorPanels__pend_up_off_arr[ffloor] = true;
        ElevatorPanels__up_off_first_arr[ffloor] = true;
    }
    else
    {
        ElevatorPanels__dir_down_press_arr[ffloor] = ElevatorPanels__button_press;
        ElevatorPanels__dir_down_led_arr[ffloor] = ElevatorPanels__button_led_blinking;
        ElevatorPanels__pend_down_off_arr[ffloor] = true;
        ElevatorPanels__down_off_first_arr[ffloor] = true;
    }
}

void ElevatorPanels__press_door_button_and_blink_off(ElevatorPanels__BUTTON_DOOR_OPTIONS dbutton)
{
    ElevatorPanels__door_press_arr[dbutton] = ElevatorPanels__button_press;
    ElevatorPanels__door_led_arr[dbutton] = ElevatorPanels__button_led_blinking;
    ElevatorPanels__pend_door_off_arr[dbutton] = true;
    ElevatorPanels__door_off_first_arr[dbutton] = true;
}

void ElevatorPanels__set_dir_led(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir, ElevatorPanels__BUTTON_LED_STATES lstate)
{
    if(ddir == ElevatorContext__button_dir_up)
    {
        ElevatorPanels__dir_up_led_arr[ffloor] = lstate;
        ElevatorPanels__pend_up_off_arr[ffloor] = false;
        ElevatorPanels__up_off_first_arr[ffloor] = false;
    }
    else
    {
        ElevatorPanels__dir_down_led_arr[ffloor] = lstate;
        ElevatorPanels__pend_down_off_arr[ffloor] = false;
        ElevatorPanels__down_off_first_arr[ffloor] = false;
    }
}

void ElevatorPanels__set_floor_led(int32_t ffloor, ElevatorPanels__BUTTON_LED_STATES lstate)
{
    ElevatorPanels__floor_led_arr[ffloor] = lstate;
    ElevatorPanels__pend_fl_off_arr[ffloor] = false;
    ElevatorPanels__pend_fl_on_arr[ffloor] = false;
    ElevatorPanels__fl_off_first_arr[ffloor] = false;
    ElevatorPanels__fl_on_first_arr[ffloor] = false;
}

void ElevatorPanels__set_door_led(ElevatorPanels__BUTTON_DOOR_OPTIONS dbutton, ElevatorPanels__BUTTON_LED_STATES lstate)
{
    ElevatorPanels__door_led_arr[dbutton] = lstate;
    ElevatorPanels__pend_door_off_arr[dbutton] = false;
    ElevatorPanels__door_off_first_arr[dbutton] = false;
}

void ElevatorPanels__clear_door_led_and_display(ElevatorPanels__BUTTON_DOOR_OPTIONS dbutton, int32_t ffloor, ElevatorPanels__PANEL_DIR_STATES ddir)
{
    ElevatorPanels__door_led_arr[dbutton] = ElevatorPanels__button_led_inactive;
    ElevatorPanels__pend_door_off_arr[dbutton] = false;
    ElevatorPanels__door_off_first_arr[dbutton] = false;
    ElevatorPanels__panel_curr_floor_c = ffloor;
    ElevatorPanels__panel_curr_direction_c = ddir;
}

void ElevatorPanels__clear_floor_request_leds(int32_t ffloor)
{
    ElevatorPanels__floor_led_arr[ffloor] = ElevatorPanels__button_led_inactive;
    ElevatorPanels__pend_fl_off_arr[ffloor] = false;
    ElevatorPanels__pend_fl_on_arr[ffloor] = false;
    ElevatorPanels__fl_off_first_arr[ffloor] = false;
    ElevatorPanels__fl_on_first_arr[ffloor] = false;
    if((ffloor) < (ElevatorContext__MAX_FLOOR))
    {
        ElevatorPanels__dir_up_led_arr[ffloor] = ElevatorPanels__button_led_inactive;
        ElevatorPanels__pend_up_off_arr[ffloor] = false;
        ElevatorPanels__up_off_first_arr[ffloor] = false;
    }
    if((ffloor) > (ElevatorContext__MIN_FLOOR))
    {
        ElevatorPanels__dir_down_led_arr[ffloor] = ElevatorPanels__button_led_inactive;
        ElevatorPanels__pend_down_off_arr[ffloor] = false;
        ElevatorPanels__down_off_first_arr[ffloor] = false;
    }
}

void ElevatorPanels__blink_dir_led(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir)
{
    if(ddir == ElevatorContext__button_dir_up)
    {
        ElevatorPanels__dir_up_led_arr[ffloor] = ElevatorPanels__button_led_blinking;
        ElevatorPanels__pend_up_off_arr[ffloor] = false;
        ElevatorPanels__up_off_first_arr[ffloor] = false;
    }
    else
    {
        ElevatorPanels__dir_down_led_arr[ffloor] = ElevatorPanels__button_led_blinking;
        ElevatorPanels__pend_down_off_arr[ffloor] = false;
        ElevatorPanels__down_off_first_arr[ffloor] = false;
    }
}

void ElevatorPanels__blink_floor_led(int32_t ffloor)
{
    ElevatorPanels__floor_led_arr[ffloor] = ElevatorPanels__button_led_blinking;
    ElevatorPanels__pend_fl_off_arr[ffloor] = false;
    ElevatorPanels__pend_fl_on_arr[ffloor] = false;
    ElevatorPanels__fl_off_first_arr[ffloor] = false;
    ElevatorPanels__fl_on_first_arr[ffloor] = false;
}

void ElevatorPanels__blink_door_led(ElevatorPanels__BUTTON_DOOR_OPTIONS dbutton)
{
    ElevatorPanels__door_led_arr[dbutton] = ElevatorPanels__button_led_blinking;
}

void ElevatorPanels__all_leds_off(void)
{
    unsigned int i = 0;
    {
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__dir_up_led_arr[i] = ElevatorPanels__button_led_inactive;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__dir_down_led_arr[i] = ElevatorPanels__button_led_inactive;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__floor_led_arr[i] = ElevatorPanels__button_led_inactive;
        }
        for(i = 0; i <= ElevatorPanels__BUTTON_DOOR_OPTIONS__max-1;i++)
        {
            ElevatorPanels__door_led_arr[i] = ElevatorPanels__button_led_inactive;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__pend_fl_off_arr[i] = false;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__pend_fl_on_arr[i] = false;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__fl_off_first_arr[i] = false;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__fl_on_first_arr[i] = false;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__pend_up_off_arr[i] = false;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__pend_down_off_arr[i] = false;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__up_off_first_arr[i] = false;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__down_off_first_arr[i] = false;
        }
        for(i = 0; i <= ElevatorPanels__BUTTON_DOOR_OPTIONS__max-1;i++)
        {
            ElevatorPanels__pend_door_off_arr[i] = false;
        }
        for(i = 0; i <= ElevatorPanels__BUTTON_DOOR_OPTIONS__max-1;i++)
        {
            ElevatorPanels__door_off_first_arr[i] = false;
        }
    }
}

void ElevatorPanels__enter_maintenance_display(void)
{
    unsigned int i = 0;
    {
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__dir_up_led_arr[i] = ElevatorPanels__button_led_inactive;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__dir_down_led_arr[i] = ElevatorPanels__button_led_inactive;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__floor_led_arr[i] = ElevatorPanels__button_led_inactive;
        }
        for(i = 0; i <= ElevatorPanels__BUTTON_DOOR_OPTIONS__max-1;i++)
        {
            ElevatorPanels__door_led_arr[i] = ElevatorPanels__button_led_inactive;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__dir_up_press_arr[i] = ElevatorPanels__button_released;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__dir_down_press_arr[i] = ElevatorPanels__button_released;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__floor_press_arr[i] = ElevatorPanels__button_released;
        }
        for(i = 0; i <= ElevatorPanels__BUTTON_DOOR_OPTIONS__max-1;i++)
        {
            ElevatorPanels__door_press_arr[i] = ElevatorPanels__button_released;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__pend_fl_off_arr[i] = false;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__pend_fl_on_arr[i] = false;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__fl_off_first_arr[i] = false;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__fl_on_first_arr[i] = false;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__pend_up_off_arr[i] = false;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__pend_down_off_arr[i] = false;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__up_off_first_arr[i] = false;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__down_off_first_arr[i] = false;
        }
        for(i = 0; i <= ElevatorPanels__BUTTON_DOOR_OPTIONS__max-1;i++)
        {
            ElevatorPanels__pend_door_off_arr[i] = false;
        }
        for(i = 0; i <= ElevatorPanels__BUTTON_DOOR_OPTIONS__max-1;i++)
        {
            ElevatorPanels__door_off_first_arr[i] = false;
        }
        ElevatorPanels__maintenance_indicator_c = true;
    }
}

void ElevatorPanels__exit_maintenance_display(void)
{
    unsigned int i = 0;
    {
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__dir_up_led_arr[i] = ElevatorPanels__button_led_inactive;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__dir_down_led_arr[i] = ElevatorPanels__button_led_inactive;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__floor_led_arr[i] = ElevatorPanels__button_led_inactive;
        }
        for(i = 0; i <= ElevatorPanels__BUTTON_DOOR_OPTIONS__max-1;i++)
        {
            ElevatorPanels__door_led_arr[i] = ElevatorPanels__button_led_inactive;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__dir_up_press_arr[i] = ElevatorPanels__button_released;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__dir_down_press_arr[i] = ElevatorPanels__button_released;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__floor_press_arr[i] = ElevatorPanels__button_released;
        }
        for(i = 0; i <= ElevatorPanels__BUTTON_DOOR_OPTIONS__max-1;i++)
        {
            ElevatorPanels__door_press_arr[i] = ElevatorPanels__button_released;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__pend_fl_off_arr[i] = false;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__pend_fl_on_arr[i] = false;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__fl_off_first_arr[i] = false;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__fl_on_first_arr[i] = false;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__pend_up_off_arr[i] = false;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__pend_down_off_arr[i] = false;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__up_off_first_arr[i] = false;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__down_off_first_arr[i] = false;
        }
        for(i = 0; i <= ElevatorPanels__BUTTON_DOOR_OPTIONS__max-1;i++)
        {
            ElevatorPanels__pend_door_off_arr[i] = false;
        }
        for(i = 0; i <= ElevatorPanels__BUTTON_DOOR_OPTIONS__max-1;i++)
        {
            ElevatorPanels__door_off_first_arr[i] = false;
        }
        ElevatorPanels__maintenance_indicator_c = false;
    }
}

void ElevatorPanels__clear_all_buttons(void)
{
    unsigned int i = 0;
    {
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__dir_up_press_arr[i] = ElevatorPanels__button_released;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__dir_down_press_arr[i] = ElevatorPanels__button_released;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__floor_press_arr[i] = ElevatorPanels__button_released;
        }
        for(i = 0; i <= ElevatorPanels__BUTTON_DOOR_OPTIONS__max-1;i++)
        {
            ElevatorPanels__door_press_arr[i] = ElevatorPanels__button_released;
        }
    }
}

void ElevatorPanels__release_floor_and_dir_buttons(void)
{
    unsigned int i = 0;
    {
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__dir_up_press_arr[i] = ElevatorPanels__button_released;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__dir_down_press_arr[i] = ElevatorPanels__button_released;
        }
        for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
        {
            ElevatorPanels__floor_press_arr[i] = ElevatorPanels__button_released;
        }
    }
}

void ElevatorPanels__blink_floor_led_twice_and_switch_off(int32_t ffloor)
{
    ElevatorPanels__floor_led_arr[ffloor] = ElevatorPanels__button_led_blinking;
    ElevatorPanels__pend_fl_off_arr[ffloor] = true;
    ElevatorPanels__pend_fl_on_arr[ffloor] = false;
    ElevatorPanels__fl_off_first_arr[ffloor] = true;
    ElevatorPanels__fl_on_first_arr[ffloor] = false;
}

void ElevatorPanels__blink_floor_led_twice_and_keep_on(int32_t ffloor)
{
    ElevatorPanels__floor_led_arr[ffloor] = ElevatorPanels__button_led_blinking;
    ElevatorPanels__pend_fl_on_arr[ffloor] = true;
    ElevatorPanels__pend_fl_off_arr[ffloor] = false;
    ElevatorPanels__fl_on_first_arr[ffloor] = true;
    ElevatorPanels__fl_off_first_arr[ffloor] = false;
}

void ElevatorPanels__complete_floor_led_blink(int32_t ffloor)
{
    ElevatorPanels__floor_led_arr[ffloor] = ElevatorPanels__button_led_inactive;
    ElevatorPanels__pend_fl_off_arr[ffloor] = false;
    ElevatorPanels__fl_off_first_arr[ffloor] = false;
}

void ElevatorPanels__complete_floor_led_blink_and_keep_on(int32_t ffloor)
{
    ElevatorPanels__floor_led_arr[ffloor] = ElevatorPanels__button_led_active;
    ElevatorPanels__pend_fl_on_arr[ffloor] = false;
    ElevatorPanels__fl_on_first_arr[ffloor] = false;
}

void ElevatorPanels__complete_floor_blink_on_and_show_broken(int32_t ffloor)
{
    ElevatorPanels__floor_led_arr[ffloor] = ElevatorPanels__button_led_active;
    ElevatorPanels__pend_fl_on_arr[ffloor] = false;
    ElevatorPanels__fl_on_first_arr[ffloor] = false;
    ElevatorPanels__panel_curr_direction_c = ElevatorPanels__panel_dir_broken_elevator;
}

void ElevatorPanels__blink_dir_led_twice_and_switch_off(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir)
{
    if(ddir == ElevatorContext__button_dir_up)
    {
        ElevatorPanels__dir_up_led_arr[ffloor] = ElevatorPanels__button_led_blinking;
        ElevatorPanels__pend_up_off_arr[ffloor] = true;
        ElevatorPanels__up_off_first_arr[ffloor] = true;
    }
    else
    {
        ElevatorPanels__dir_down_led_arr[ffloor] = ElevatorPanels__button_led_blinking;
        ElevatorPanels__pend_down_off_arr[ffloor] = true;
        ElevatorPanels__down_off_first_arr[ffloor] = true;
    }
}

void ElevatorPanels__complete_dir_led_blink(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir)
{
    if(ddir == ElevatorContext__button_dir_up)
    {
        ElevatorPanels__dir_up_led_arr[ffloor] = ElevatorPanels__button_led_inactive;
        ElevatorPanels__pend_up_off_arr[ffloor] = false;
        ElevatorPanels__up_off_first_arr[ffloor] = false;
    }
    else
    {
        ElevatorPanels__dir_down_led_arr[ffloor] = ElevatorPanels__button_led_inactive;
        ElevatorPanels__pend_down_off_arr[ffloor] = false;
        ElevatorPanels__down_off_first_arr[ffloor] = false;
    }
}

void ElevatorPanels__complete_pending_off(void)
{
    {
        int32_t ii;
        bool po;
        bool fo;
        
        ii = ElevatorContext__MIN_FLOOR;
        while((ii) <= (ElevatorContext__MAX_FLOOR))
        {
            po = ElevatorPanels__pend_fl_off_arr[ii];
            fo = ElevatorPanels__fl_off_first_arr[ii];
            if((po == true) &&
            (fo == false))
            {
                ElevatorPanels__floor_led_arr[ii] = ElevatorPanels__button_led_inactive;
            }
            ElevatorPanels__pend_fl_off_arr[ii] = fo;
            ElevatorPanels__fl_off_first_arr[ii] = false;
            ii = ii+1;
        }
        ii = ElevatorContext__MIN_FLOOR;
        while((ii) < (ElevatorContext__MAX_FLOOR))
        {
            po = ElevatorPanels__pend_up_off_arr[ii];
            fo = ElevatorPanels__up_off_first_arr[ii];
            if((po == true) &&
            (fo == false))
            {
                ElevatorPanels__dir_up_led_arr[ii] = ElevatorPanels__button_led_inactive;
            }
            ElevatorPanels__pend_up_off_arr[ii] = fo;
            ElevatorPanels__up_off_first_arr[ii] = false;
            ii = ii+1;
        }
        ii = ElevatorContext__MIN_FLOOR+1;
        while((ii) <= (ElevatorContext__MAX_FLOOR))
        {
            po = ElevatorPanels__pend_down_off_arr[ii];
            fo = ElevatorPanels__down_off_first_arr[ii];
            if((po == true) &&
            (fo == false))
            {
                ElevatorPanels__dir_down_led_arr[ii] = ElevatorPanels__button_led_inactive;
            }
            ElevatorPanels__pend_down_off_arr[ii] = fo;
            ElevatorPanels__down_off_first_arr[ii] = false;
            ii = ii+1;
        }
        po = ElevatorPanels__pend_door_off_arr[ElevatorPanels__button_door_open];
        fo = ElevatorPanels__door_off_first_arr[ElevatorPanels__button_door_open];
        if((po == true) &&
        (fo == false))
        {
            ElevatorPanels__door_led_arr[ElevatorPanels__button_door_open] = ElevatorPanels__button_led_inactive;
        }
        ElevatorPanels__pend_door_off_arr[ElevatorPanels__button_door_open] = fo;
        ElevatorPanels__door_off_first_arr[ElevatorPanels__button_door_open] = false;
        po = ElevatorPanels__pend_door_off_arr[ElevatorPanels__button_door_close];
        fo = ElevatorPanels__door_off_first_arr[ElevatorPanels__button_door_close];
        if((po == true) &&
        (fo == false))
        {
            ElevatorPanels__door_led_arr[ElevatorPanels__button_door_close] = ElevatorPanels__button_led_inactive;
        }
        ElevatorPanels__pend_door_off_arr[ElevatorPanels__button_door_close] = fo;
        ElevatorPanels__door_off_first_arr[ElevatorPanels__button_door_close] = false;
    }
}

void ElevatorPanels__step_floor_blink_on(void)
{
    {
        int32_t ii;
        bool po;
        bool fo;
        
        ii = ElevatorContext__MIN_FLOOR;
        while((ii) <= (ElevatorContext__MAX_FLOOR))
        {
            po = ElevatorPanels__pend_fl_on_arr[ii];
            fo = ElevatorPanels__fl_on_first_arr[ii];
            if((po == true) &&
            (fo == false))
            {
                ElevatorPanels__floor_led_arr[ii] = ElevatorPanels__button_led_active;
            }
            ElevatorPanels__pend_fl_on_arr[ii] = fo;
            ElevatorPanels__fl_on_first_arr[ii] = false;
            ii = ii+1;
        }
    }
}

void ElevatorPanels__step_floor_blink_on_and_show_broken(void)
{
    {
        int32_t ii;
        bool po;
        bool fo;
        
        ii = ElevatorContext__MIN_FLOOR;
        while((ii) <= (ElevatorContext__MAX_FLOOR))
        {
            po = ElevatorPanels__pend_fl_on_arr[ii];
            fo = ElevatorPanels__fl_on_first_arr[ii];
            if((po == true) &&
            (fo == false))
            {
                ElevatorPanels__floor_led_arr[ii] = ElevatorPanels__button_led_active;
            }
            ElevatorPanels__pend_fl_on_arr[ii] = fo;
            ElevatorPanels__fl_on_first_arr[ii] = false;
            ii = ii+1;
        }
        ElevatorPanels__panel_curr_direction_c = ElevatorPanels__panel_dir_broken_elevator;
    }
}

void ElevatorPanels__set_panel_floor(int32_t ffloor)
{
    ElevatorPanels__panel_curr_floor_c = ffloor;
}

void ElevatorPanels__set_panel_direction(ElevatorPanels__PANEL_DIR_STATES ddir)
{
    ElevatorPanels__panel_curr_direction_c = ddir;
}

void ElevatorPanels__update_panel_display(int32_t ffloor, ElevatorPanels__PANEL_DIR_STATES ddir)
{
    ElevatorPanels__panel_curr_floor_c = ffloor;
    ElevatorPanels__panel_curr_direction_c = ddir;
}

void ElevatorPanels__show_panel_broken(void)
{
    ElevatorPanels__panel_curr_direction_c = ElevatorPanels__panel_dir_broken_elevator;
}

void ElevatorPanels__clear_panel_broken(void)
{
    ElevatorPanels__panel_curr_direction_c = ElevatorPanels__panel_dir_inactive;
}

void ElevatorPanels__change_excess_weight(bool on_off)
{
    ElevatorPanels__excess_weight_indicator_c = on_off;
}

void ElevatorPanels__change_maintenance_indicator(bool on_off)
{
    ElevatorPanels__maintenance_indicator_c = on_off;
}

void ElevatorPanels__get_panel_floor(int32_t *res)
{
    (*res) = ElevatorPanels__panel_curr_floor_c;
}

void ElevatorPanels__get_panel_direction(ElevatorPanels__PANEL_DIR_STATES *res)
{
    (*res) = ElevatorPanels__panel_curr_direction_c;
}

void ElevatorPanels__is_panel_broken(bool *res)
{
    if(ElevatorPanels__panel_curr_direction_c == ElevatorPanels__panel_dir_broken_elevator)
    {
        (*res) = true;
    }
    else
    {
        (*res) = false;
    }
}

void ElevatorPanels__is_excess_weight_on(bool *res)
{
    (*res) = ElevatorPanels__excess_weight_indicator_c;
}

void ElevatorPanels__is_dir_button_pressed(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir, bool *res)
{
    {
        ElevatorPanels__BUTTON_PRESS_STATES pr_st;
        
        if(ddir == ElevatorContext__button_dir_up)
        {
            pr_st = ElevatorPanels__dir_up_press_arr[ffloor];
        }
        else
        {
            pr_st = ElevatorPanels__dir_down_press_arr[ffloor];
        }
        if(pr_st == ElevatorPanels__button_press)
        {
            (*res) = true;
        }
        else
        {
            (*res) = false;
        }
    }
}

void ElevatorPanels__is_floor_button_pressed(int32_t ffloor, bool *res)
{
    {
        ElevatorPanels__BUTTON_PRESS_STATES pr_st;
        
        pr_st = ElevatorPanels__floor_press_arr[ffloor];
        if(pr_st == ElevatorPanels__button_press)
        {
            (*res) = true;
        }
        else
        {
            (*res) = false;
        }
    }
}

void ElevatorPanels__is_door_button_pressed(ElevatorPanels__BUTTON_DOOR_OPTIONS dbutton, bool *res)
{
    {
        ElevatorPanels__BUTTON_PRESS_STATES pr_st;
        
        pr_st = ElevatorPanels__door_press_arr[dbutton];
        if(pr_st == ElevatorPanels__button_press)
        {
            (*res) = true;
        }
        else
        {
            (*res) = false;
        }
    }
}

void ElevatorPanels__get_dir_led(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir, ElevatorPanels__BUTTON_LED_STATES *res)
{
    if(ddir == ElevatorContext__button_dir_up)
    {
        (*res) = ElevatorPanels__dir_up_led_arr[ffloor];
    }
    else
    {
        (*res) = ElevatorPanels__dir_down_led_arr[ffloor];
    }
}

void ElevatorPanels__get_floor_led(int32_t ffloor, ElevatorPanels__BUTTON_LED_STATES *res)
{
    (*res) = ElevatorPanels__floor_led_arr[ffloor];
}

void ElevatorPanels__get_door_led(ElevatorPanels__BUTTON_DOOR_OPTIONS dbutton, ElevatorPanels__BUTTON_LED_STATES *res)
{
    (*res) = ElevatorPanels__door_led_arr[dbutton];
}

void ElevatorPanels__are_all_leds_inactive(bool *res)
{
    {
        int32_t ii;
        bool all_off;
        ElevatorPanels__BUTTON_LED_STATES st;
        ElevatorPanels__BUTTON_LED_STATES st_c;
        
        all_off = true;
        ii = ElevatorContext__MIN_FLOOR;
        while((ii) <= (ElevatorContext__MAX_FLOOR))
        {
            st = ElevatorPanels__floor_led_arr[ii];
            if((st) != (ElevatorPanels__button_led_inactive))
            {
                all_off = false;
            }
            ii = ii+1;
        }
        ii = ElevatorContext__MIN_FLOOR;
        while((ii) < (ElevatorContext__MAX_FLOOR))
        {
            st = ElevatorPanels__dir_up_led_arr[ii];
            if((st) != (ElevatorPanels__button_led_inactive))
            {
                all_off = false;
            }
            ii = ii+1;
        }
        ii = ElevatorContext__MIN_FLOOR+1;
        while((ii) <= (ElevatorContext__MAX_FLOOR))
        {
            st = ElevatorPanels__dir_down_led_arr[ii];
            if((st) != (ElevatorPanels__button_led_inactive))
            {
                all_off = false;
            }
            ii = ii+1;
        }
        st = ElevatorPanels__door_led_arr[ElevatorPanels__button_door_open];
        st_c = ElevatorPanels__door_led_arr[ElevatorPanels__button_door_close];
        if(((st) != (ElevatorPanels__button_led_inactive)) ||
        ((st_c) != (ElevatorPanels__button_led_inactive)))
        {
            all_off = false;
        }
        (*res) = all_off;
    }
}

void ElevatorPanels__has_pending_floor_blink_on(bool *res)
{
    {
        int32_t ii;
        bool found;
        bool p_on;
        
        found = false;
        ii = ElevatorContext__MIN_FLOOR;
        while((ii) <= (ElevatorContext__MAX_FLOOR))
        {
            p_on = ElevatorPanels__pend_fl_on_arr[ii];
            if(p_on == true)
            {
                found = true;
            }
            ii = ii+1;
        }
        (*res) = found;
    }
}

