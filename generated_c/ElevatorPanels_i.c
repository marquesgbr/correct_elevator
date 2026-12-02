/* WARNING if type checker is not performed, translation could contain errors ! */

#include "ElevatorPanels.h"

/* Clause SEES */
#include "ElevatorContext.h"

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */

/* Array and record constants */
/* Clause CONCRETE_VARIABLES */

static ElevatorPanels__PANEL_DIR_STATES ElevatorPanels__panel_curr_direction;
static bool ElevatorPanels__excess_weight_indicator;
static bool ElevatorPanels__maintenance_indicator;
static bool ElevatorPanels__pending_floor_off[4];
static bool ElevatorPanels__pending_floor_on[4];
static bool ElevatorPanels__pending_up_off[3];
static bool ElevatorPanels__pending_down_off[4];
static bool ElevatorPanels__pending_door_open_off;
static bool ElevatorPanels__pending_door_close_off;
static bool ElevatorPanels__floor_off_first[4];
static bool ElevatorPanels__floor_on_first[4];
static bool ElevatorPanels__dir_up_off_first[3];
static bool ElevatorPanels__dir_down_off_first[4];
static bool ElevatorPanels__door_open_off_first;
static bool ElevatorPanels__door_close_off_first;
static ElevatorPanels__BUTTON_LED_STATES ElevatorPanels__door_open_led;
static ElevatorPanels__BUTTON_LED_STATES ElevatorPanels__door_close_led;
static ElevatorPanels__BUTTON_PRESS_STATES ElevatorPanels__door_open_press;
static ElevatorPanels__BUTTON_PRESS_STATES ElevatorPanels__door_close_press;
static int32_t ElevatorPanels__panel_floor;
static ElevatorPanels__BUTTON_LED_STATES ElevatorPanels__floor_led[4];
static ElevatorPanels__BUTTON_PRESS_STATES ElevatorPanels__floor_press[4];
static ElevatorPanels__BUTTON_LED_STATES ElevatorPanels__up_led[3];
static ElevatorPanels__BUTTON_PRESS_STATES ElevatorPanels__up_press[3];
static ElevatorPanels__BUTTON_LED_STATES ElevatorPanels__down_led[4];
static ElevatorPanels__BUTTON_PRESS_STATES ElevatorPanels__down_press[4];
/* Clause INITIALISATION */
void ElevatorPanels__INITIALISATION(void)
{
    
    ElevatorPanels__floor_led[0] = ElevatorPanels__button_led_inactive;
    ElevatorPanels__floor_led[1] = ElevatorPanels__button_led_inactive;
    ElevatorPanels__floor_led[2] = ElevatorPanels__button_led_inactive;
    ElevatorPanels__floor_led[3] = ElevatorPanels__button_led_inactive;
    ElevatorPanels__floor_press[0] = ElevatorPanels__button_released;
    ElevatorPanels__floor_press[1] = ElevatorPanels__button_released;
    ElevatorPanels__floor_press[2] = ElevatorPanels__button_released;
    ElevatorPanels__floor_press[3] = ElevatorPanels__button_released;
    ElevatorPanels__up_led[0] = ElevatorPanels__button_led_inactive;
    ElevatorPanels__up_led[1] = ElevatorPanels__button_led_inactive;
    ElevatorPanels__up_led[2] = ElevatorPanels__button_led_inactive;
    ElevatorPanels__up_press[0] = ElevatorPanels__button_released;
    ElevatorPanels__up_press[1] = ElevatorPanels__button_released;
    ElevatorPanels__up_press[2] = ElevatorPanels__button_released;
    ElevatorPanels__down_led[0] = ElevatorPanels__button_led_inactive;
    ElevatorPanels__down_led[1] = ElevatorPanels__button_led_inactive;
    ElevatorPanels__down_led[2] = ElevatorPanels__button_led_inactive;
    ElevatorPanels__down_led[3] = ElevatorPanels__button_led_inactive;
    ElevatorPanels__down_press[0] = ElevatorPanels__button_released;
    ElevatorPanels__down_press[1] = ElevatorPanels__button_released;
    ElevatorPanels__down_press[2] = ElevatorPanels__button_released;
    ElevatorPanels__down_press[3] = ElevatorPanels__button_released;
    ElevatorPanels__door_open_led = ElevatorPanels__button_led_inactive;
    ElevatorPanels__door_close_led = ElevatorPanels__button_led_inactive;
    ElevatorPanels__door_open_press = ElevatorPanels__button_released;
    ElevatorPanels__door_close_press = ElevatorPanels__button_released;
    ElevatorPanels__panel_floor = 1;
    ElevatorPanels__panel_curr_direction = ElevatorPanels__panel_dir_inactive;
    ElevatorPanels__excess_weight_indicator = false;
    ElevatorPanels__maintenance_indicator = false;
    ElevatorPanels__pending_floor_off[0] = false;
    ElevatorPanels__pending_floor_off[1] = false;
    ElevatorPanels__pending_floor_off[2] = false;
    ElevatorPanels__pending_floor_off[3] = false;
    ElevatorPanels__pending_floor_on[0] = false;
    ElevatorPanels__pending_floor_on[1] = false;
    ElevatorPanels__pending_floor_on[2] = false;
    ElevatorPanels__pending_floor_on[3] = false;
    ElevatorPanels__pending_up_off[0] = false;
    ElevatorPanels__pending_up_off[1] = false;
    ElevatorPanels__pending_up_off[2] = false;
    ElevatorPanels__pending_down_off[0] = false;
    ElevatorPanels__pending_down_off[1] = false;
    ElevatorPanels__pending_down_off[2] = false;
    ElevatorPanels__pending_down_off[3] = false;
    ElevatorPanels__pending_door_open_off = false;
    ElevatorPanels__pending_door_close_off = false;
    ElevatorPanels__floor_off_first[0] = false;
    ElevatorPanels__floor_off_first[1] = false;
    ElevatorPanels__floor_off_first[2] = false;
    ElevatorPanels__floor_off_first[3] = false;
    ElevatorPanels__floor_on_first[0] = false;
    ElevatorPanels__floor_on_first[1] = false;
    ElevatorPanels__floor_on_first[2] = false;
    ElevatorPanels__floor_on_first[3] = false;
    ElevatorPanels__dir_up_off_first[0] = false;
    ElevatorPanels__dir_up_off_first[1] = false;
    ElevatorPanels__dir_up_off_first[2] = false;
    ElevatorPanels__dir_down_off_first[0] = false;
    ElevatorPanels__dir_down_off_first[1] = false;
    ElevatorPanels__dir_down_off_first[2] = false;
    ElevatorPanels__dir_down_off_first[3] = false;
    ElevatorPanels__door_open_off_first = false;
    ElevatorPanels__door_close_off_first = false;
}

/* Clause OPERATIONS */

void ElevatorPanels__press_dir_button(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir)
{
    if(ddir == ElevatorContext__button_dir_up)
    {
        ElevatorPanels__up_press[ffloor] = ElevatorPanels__button_press;
    }
    else
    {
        ElevatorPanels__down_press[ffloor] = ElevatorPanels__button_press;
    }
}

void ElevatorPanels__release_dir_button(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir)
{
    if(ddir == ElevatorContext__button_dir_up)
    {
        ElevatorPanels__up_press[ffloor] = ElevatorPanels__button_released;
    }
    else
    {
        ElevatorPanels__down_press[ffloor] = ElevatorPanels__button_released;
    }
}

void ElevatorPanels__press_floor_button(int32_t ffloor)
{
    ElevatorPanels__floor_press[ffloor] = ElevatorPanels__button_press;
}

void ElevatorPanels__release_floor_button(int32_t ffloor)
{
    ElevatorPanels__floor_press[ffloor] = ElevatorPanels__button_released;
}

void ElevatorPanels__press_door_button(ElevatorPanels__BUTTON_DOOR_OPTIONS dbutton)
{
    if(dbutton == ElevatorPanels__button_door_open)
    {
        ElevatorPanels__door_open_press = ElevatorPanels__button_press;
        ElevatorPanels__door_open_led = ElevatorPanels__button_led_active;
        ElevatorPanels__pending_door_open_off = false;
        ElevatorPanels__door_open_off_first = false;
    }
    else
    {
        ElevatorPanels__door_close_press = ElevatorPanels__button_press;
        ElevatorPanels__door_close_led = ElevatorPanels__button_led_active;
        ElevatorPanels__pending_door_close_off = false;
        ElevatorPanels__door_close_off_first = false;
    }
}

void ElevatorPanels__release_door_button(ElevatorPanels__BUTTON_DOOR_OPTIONS dbutton)
{
    if(dbutton == ElevatorPanels__button_door_open)
    {
        ElevatorPanels__door_open_press = ElevatorPanels__button_released;
        if(ElevatorPanels__door_open_led == ElevatorPanels__button_led_active)
        {
            ElevatorPanels__door_open_led = ElevatorPanels__button_led_inactive;
            ElevatorPanels__pending_door_open_off = false;
            ElevatorPanels__door_open_off_first = false;
        }
    }
    else
    {
        ElevatorPanels__door_close_press = ElevatorPanels__button_released;
        if(ElevatorPanels__door_close_led == ElevatorPanels__button_led_active)
        {
            ElevatorPanels__door_close_led = ElevatorPanels__button_led_inactive;
            ElevatorPanels__pending_door_close_off = false;
            ElevatorPanels__door_close_off_first = false;
        }
    }
}

void ElevatorPanels__press_floor_button_and_blink_off(int32_t ffloor)
{
    ElevatorPanels__floor_press[ffloor] = ElevatorPanels__button_press;
    ElevatorPanels__floor_led[ffloor] = ElevatorPanels__button_led_blinking;
    ElevatorPanels__pending_floor_off[ffloor] = true;
    ElevatorPanels__pending_floor_on[ffloor] = false;
    ElevatorPanels__floor_off_first[ffloor] = true;
    ElevatorPanels__floor_on_first[ffloor] = false;
}

void ElevatorPanels__press_dir_button_and_blink_off(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir)
{
    if(ddir == ElevatorContext__button_dir_up)
    {
        ElevatorPanels__up_press[ffloor] = ElevatorPanels__button_press;
        ElevatorPanels__up_led[ffloor] = ElevatorPanels__button_led_blinking;
        ElevatorPanels__pending_up_off[ffloor] = true;
        ElevatorPanels__dir_up_off_first[ffloor] = true;
    }
    else
    {
        ElevatorPanels__down_press[ffloor] = ElevatorPanels__button_press;
        ElevatorPanels__down_led[ffloor] = ElevatorPanels__button_led_blinking;
        ElevatorPanels__pending_down_off[ffloor] = true;
        ElevatorPanels__dir_down_off_first[ffloor] = true;
    }
}

void ElevatorPanels__press_door_button_and_blink_off(ElevatorPanels__BUTTON_DOOR_OPTIONS dbutton)
{
    if(dbutton == ElevatorPanels__button_door_open)
    {
        ElevatorPanels__door_open_press = ElevatorPanels__button_press;
        ElevatorPanels__door_open_led = ElevatorPanels__button_led_blinking;
        ElevatorPanels__pending_door_open_off = true;
        ElevatorPanels__door_open_off_first = true;
    }
    else
    {
        ElevatorPanels__door_close_press = ElevatorPanels__button_press;
        ElevatorPanels__door_close_led = ElevatorPanels__button_led_blinking;
        ElevatorPanels__pending_door_close_off = true;
        ElevatorPanels__door_close_off_first = true;
    }
}

void ElevatorPanels__set_dir_led(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir, ElevatorPanels__BUTTON_LED_STATES lstate)
{
    if(ddir == ElevatorContext__button_dir_up)
    {
        ElevatorPanels__up_led[ffloor] = lstate;
        ElevatorPanels__pending_up_off[ffloor] = false;
        ElevatorPanels__dir_up_off_first[ffloor] = false;
    }
    else
    {
        ElevatorPanels__down_led[ffloor] = lstate;
        ElevatorPanels__pending_down_off[ffloor] = false;
        ElevatorPanels__dir_down_off_first[ffloor] = false;
    }
}

void ElevatorPanels__set_floor_led(int32_t ffloor, ElevatorPanels__BUTTON_LED_STATES lstate)
{
    ElevatorPanels__floor_led[ffloor] = lstate;
    ElevatorPanels__pending_floor_off[ffloor] = false;
    ElevatorPanels__pending_floor_on[ffloor] = false;
    ElevatorPanels__floor_off_first[ffloor] = false;
    ElevatorPanels__floor_on_first[ffloor] = false;
}

void ElevatorPanels__set_door_led(ElevatorPanels__BUTTON_DOOR_OPTIONS dbutton, ElevatorPanels__BUTTON_LED_STATES lstate)
{
    if(dbutton == ElevatorPanels__button_door_open)
    {
        ElevatorPanels__door_open_led = lstate;
        ElevatorPanels__pending_door_open_off = false;
        ElevatorPanels__door_open_off_first = false;
    }
    else
    {
        ElevatorPanels__door_close_led = lstate;
        ElevatorPanels__pending_door_close_off = false;
        ElevatorPanels__door_close_off_first = false;
    }
}

void ElevatorPanels__clear_door_led_and_display(ElevatorPanels__BUTTON_DOOR_OPTIONS dbutton, int32_t ffloor, ElevatorPanels__PANEL_DIR_STATES ddir)
{
    if(dbutton == ElevatorPanels__button_door_open)
    {
        ElevatorPanels__door_open_led = ElevatorPanels__button_led_inactive;
        ElevatorPanels__pending_door_open_off = false;
        ElevatorPanels__door_open_off_first = false;
    }
    else
    {
        ElevatorPanels__door_close_led = ElevatorPanels__button_led_inactive;
        ElevatorPanels__pending_door_close_off = false;
        ElevatorPanels__door_close_off_first = false;
    }
    ElevatorPanels__panel_floor = ffloor;
    ElevatorPanels__panel_curr_direction = ddir;
}

void ElevatorPanels__clear_floor_request_leds(int32_t ffloor)
{
    ElevatorPanels__floor_led[ffloor] = ElevatorPanels__button_led_inactive;
    if((ffloor) < (3))
    {
        ElevatorPanels__up_led[ffloor] = ElevatorPanels__button_led_inactive;
        ElevatorPanels__pending_up_off[ffloor] = false;
        ElevatorPanels__dir_up_off_first[ffloor] = false;
    }
    if((ffloor) > (1))
    {
        ElevatorPanels__down_led[ffloor] = ElevatorPanels__button_led_inactive;
        ElevatorPanels__pending_down_off[ffloor] = false;
        ElevatorPanels__dir_down_off_first[ffloor] = false;
    }
    ElevatorPanels__pending_floor_off[ffloor] = false;
    ElevatorPanels__pending_floor_on[ffloor] = false;
    ElevatorPanels__floor_off_first[ffloor] = false;
    ElevatorPanels__floor_on_first[ffloor] = false;
}

void ElevatorPanels__blink_dir_led(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir)
{
    if(ddir == ElevatorContext__button_dir_up)
    {
        ElevatorPanels__up_led[ffloor] = ElevatorPanels__button_led_blinking;
        ElevatorPanels__pending_up_off[ffloor] = false;
        ElevatorPanels__dir_up_off_first[ffloor] = false;
    }
    else
    {
        ElevatorPanels__down_led[ffloor] = ElevatorPanels__button_led_blinking;
        ElevatorPanels__pending_down_off[ffloor] = false;
        ElevatorPanels__dir_down_off_first[ffloor] = false;
    }
}

void ElevatorPanels__blink_floor_led(int32_t ffloor)
{
    ElevatorPanels__floor_led[ffloor] = ElevatorPanels__button_led_blinking;
    ElevatorPanels__pending_floor_off[ffloor] = false;
    ElevatorPanels__pending_floor_on[ffloor] = false;
    ElevatorPanels__floor_off_first[ffloor] = false;
    ElevatorPanels__floor_on_first[ffloor] = false;
}

void ElevatorPanels__blink_door_led(ElevatorPanels__BUTTON_DOOR_OPTIONS dbutton)
{
    if(dbutton == ElevatorPanels__button_door_open)
    {
        ElevatorPanels__door_open_led = ElevatorPanels__button_led_blinking;
    }
    else
    {
        ElevatorPanels__door_close_led = ElevatorPanels__button_led_blinking;
    }
}

void ElevatorPanels__all_leds_off(void)
{
    {
        int32_t ii;
        
        ii = 1;
        while((ii) <= (3))
        {
            ElevatorPanels__floor_led[ii] = ElevatorPanels__button_led_inactive;
            ElevatorPanels__pending_floor_off[ii] = false;
            ElevatorPanels__pending_floor_on[ii] = false;
            ElevatorPanels__floor_off_first[ii] = false;
            ElevatorPanels__floor_on_first[ii] = false;
            ii = ii+1;
        }
    }
    {
        int32_t ii;
        
        ii = 1;
        while((ii) <= (2))
        {
            ElevatorPanels__up_led[ii] = ElevatorPanels__button_led_inactive;
            ElevatorPanels__pending_up_off[ii] = false;
            ElevatorPanels__dir_up_off_first[ii] = false;
            ii = ii+1;
        }
    }
    {
        int32_t ii;
        
        ii = 2;
        while((ii) <= (3))
        {
            ElevatorPanels__down_led[ii] = ElevatorPanels__button_led_inactive;
            ElevatorPanels__pending_down_off[ii] = false;
            ElevatorPanels__dir_down_off_first[ii] = false;
            ii = ii+1;
        }
    }
    ElevatorPanels__door_open_led = ElevatorPanels__button_led_inactive;
    ElevatorPanels__door_close_led = ElevatorPanels__button_led_inactive;
    ElevatorPanels__pending_door_open_off = false;
    ElevatorPanels__pending_door_close_off = false;
    ElevatorPanels__door_open_off_first = false;
    ElevatorPanels__door_close_off_first = false;
}

void ElevatorPanels__enter_maintenance_display(void)
{
    {
        int32_t ii;
        
        ii = 1;
        while((ii) <= (3))
        {
            ElevatorPanels__floor_led[ii] = ElevatorPanels__button_led_inactive;
            ElevatorPanels__floor_press[ii] = ElevatorPanels__button_released;
            ElevatorPanels__pending_floor_off[ii] = false;
            ElevatorPanels__pending_floor_on[ii] = false;
            ElevatorPanels__floor_off_first[ii] = false;
            ElevatorPanels__floor_on_first[ii] = false;
            ii = ii+1;
        }
    }
    {
        int32_t ii;
        
        ii = 1;
        while((ii) <= (2))
        {
            ElevatorPanels__up_led[ii] = ElevatorPanels__button_led_inactive;
            ElevatorPanels__up_press[ii] = ElevatorPanels__button_released;
            ElevatorPanels__pending_up_off[ii] = false;
            ElevatorPanels__dir_up_off_first[ii] = false;
            ii = ii+1;
        }
    }
    {
        int32_t ii;
        
        ii = 2;
        while((ii) <= (3))
        {
            ElevatorPanels__down_led[ii] = ElevatorPanels__button_led_inactive;
            ElevatorPanels__down_press[ii] = ElevatorPanels__button_released;
            ElevatorPanels__pending_down_off[ii] = false;
            ElevatorPanels__dir_down_off_first[ii] = false;
            ii = ii+1;
        }
    }
    ElevatorPanels__door_open_led = ElevatorPanels__button_led_inactive;
    ElevatorPanels__door_close_led = ElevatorPanels__button_led_inactive;
    ElevatorPanels__door_open_press = ElevatorPanels__button_released;
    ElevatorPanels__door_close_press = ElevatorPanels__button_released;
    ElevatorPanels__pending_door_open_off = false;
    ElevatorPanels__pending_door_close_off = false;
    ElevatorPanels__door_open_off_first = false;
    ElevatorPanels__door_close_off_first = false;
    ElevatorPanels__maintenance_indicator = true;
}

void ElevatorPanels__exit_maintenance_display(void)
{
    {
        int32_t ii;
        
        ii = 1;
        while((ii) <= (3))
        {
            ElevatorPanels__floor_led[ii] = ElevatorPanels__button_led_inactive;
            ElevatorPanels__floor_press[ii] = ElevatorPanels__button_released;
            ElevatorPanels__pending_floor_off[ii] = false;
            ElevatorPanels__pending_floor_on[ii] = false;
            ElevatorPanels__floor_off_first[ii] = false;
            ElevatorPanels__floor_on_first[ii] = false;
            ii = ii+1;
        }
    }
    {
        int32_t ii;
        
        ii = 1;
        while((ii) <= (2))
        {
            ElevatorPanels__up_led[ii] = ElevatorPanels__button_led_inactive;
            ElevatorPanels__up_press[ii] = ElevatorPanels__button_released;
            ElevatorPanels__pending_up_off[ii] = false;
            ElevatorPanels__dir_up_off_first[ii] = false;
            ii = ii+1;
        }
    }
    {
        int32_t ii;
        
        ii = 2;
        while((ii) <= (3))
        {
            ElevatorPanels__down_led[ii] = ElevatorPanels__button_led_inactive;
            ElevatorPanels__down_press[ii] = ElevatorPanels__button_released;
            ElevatorPanels__pending_down_off[ii] = false;
            ElevatorPanels__dir_down_off_first[ii] = false;
            ii = ii+1;
        }
    }
    ElevatorPanels__door_open_led = ElevatorPanels__button_led_inactive;
    ElevatorPanels__door_close_led = ElevatorPanels__button_led_inactive;
    ElevatorPanels__door_open_press = ElevatorPanels__button_released;
    ElevatorPanels__door_close_press = ElevatorPanels__button_released;
    ElevatorPanels__pending_door_open_off = false;
    ElevatorPanels__pending_door_close_off = false;
    ElevatorPanels__door_open_off_first = false;
    ElevatorPanels__door_close_off_first = false;
    ElevatorPanels__maintenance_indicator = false;
}

void ElevatorPanels__clear_all_buttons(void)
{
    {
        int32_t ii;
        
        ii = 1;
        while((ii) <= (3))
        {
            ElevatorPanels__floor_press[ii] = ElevatorPanels__button_released;
            ii = ii+1;
        }
    }
    {
        int32_t ii;
        
        ii = 1;
        while((ii) <= (2))
        {
            ElevatorPanels__up_press[ii] = ElevatorPanels__button_released;
            ii = ii+1;
        }
    }
    {
        int32_t ii;
        
        ii = 2;
        while((ii) <= (3))
        {
            ElevatorPanels__down_press[ii] = ElevatorPanels__button_released;
            ii = ii+1;
        }
    }
    ElevatorPanels__door_open_press = ElevatorPanels__button_released;
    ElevatorPanels__door_close_press = ElevatorPanels__button_released;
}

void ElevatorPanels__release_floor_and_dir_buttons(void)
{
    {
        int32_t ii;
        
        ii = 1;
        while((ii) <= (3))
        {
            ElevatorPanels__floor_press[ii] = ElevatorPanels__button_released;
            ii = ii+1;
        }
    }
    {
        int32_t ii;
        
        ii = 1;
        while((ii) <= (2))
        {
            ElevatorPanels__up_press[ii] = ElevatorPanels__button_released;
            ii = ii+1;
        }
    }
    {
        int32_t ii;
        
        ii = 2;
        while((ii) <= (3))
        {
            ElevatorPanels__down_press[ii] = ElevatorPanels__button_released;
            ii = ii+1;
        }
    }
}

void ElevatorPanels__blink_floor_led_twice_and_switch_off(int32_t ffloor)
{
    ElevatorPanels__floor_led[ffloor] = ElevatorPanels__button_led_blinking;
    ElevatorPanels__pending_floor_off[ffloor] = true;
    ElevatorPanels__pending_floor_on[ffloor] = false;
    ElevatorPanels__floor_off_first[ffloor] = true;
    ElevatorPanels__floor_on_first[ffloor] = false;
}

void ElevatorPanels__blink_floor_led_twice_and_keep_on(int32_t ffloor)
{
    ElevatorPanels__floor_led[ffloor] = ElevatorPanels__button_led_blinking;
    ElevatorPanels__pending_floor_on[ffloor] = true;
    ElevatorPanels__pending_floor_off[ffloor] = false;
    ElevatorPanels__floor_on_first[ffloor] = true;
    ElevatorPanels__floor_off_first[ffloor] = false;
}

void ElevatorPanels__complete_floor_led_blink(int32_t ffloor)
{
    ElevatorPanels__floor_led[ffloor] = ElevatorPanels__button_led_inactive;
    ElevatorPanels__pending_floor_off[ffloor] = false;
    ElevatorPanels__floor_off_first[ffloor] = false;
}

void ElevatorPanels__complete_floor_led_blink_and_keep_on(int32_t ffloor)
{
    ElevatorPanels__floor_led[ffloor] = ElevatorPanels__button_led_active;
    ElevatorPanels__pending_floor_on[ffloor] = false;
    ElevatorPanels__floor_on_first[ffloor] = false;
}

void ElevatorPanels__complete_floor_blink_on_and_show_broken(int32_t ffloor)
{
    ElevatorPanels__floor_led[ffloor] = ElevatorPanels__button_led_active;
    ElevatorPanels__pending_floor_on[ffloor] = false;
    ElevatorPanels__floor_on_first[ffloor] = false;
    ElevatorPanels__panel_curr_direction = ElevatorPanels__panel_dir_broken_elevator;
}

void ElevatorPanels__blink_dir_led_twice_and_switch_off(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir)
{
    if(ddir == ElevatorContext__button_dir_up)
    {
        ElevatorPanels__up_led[ffloor] = ElevatorPanels__button_led_blinking;
        ElevatorPanels__pending_up_off[ffloor] = true;
        ElevatorPanels__dir_up_off_first[ffloor] = true;
    }
    else
    {
        ElevatorPanels__down_led[ffloor] = ElevatorPanels__button_led_blinking;
        ElevatorPanels__pending_down_off[ffloor] = true;
        ElevatorPanels__dir_down_off_first[ffloor] = true;
    }
}

void ElevatorPanels__complete_dir_led_blink(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir)
{
    if(ddir == ElevatorContext__button_dir_up)
    {
        ElevatorPanels__up_led[ffloor] = ElevatorPanels__button_led_inactive;
        ElevatorPanels__pending_up_off[ffloor] = false;
        ElevatorPanels__dir_up_off_first[ffloor] = false;
    }
    else
    {
        ElevatorPanels__down_led[ffloor] = ElevatorPanels__button_led_inactive;
        ElevatorPanels__pending_down_off[ffloor] = false;
        ElevatorPanels__dir_down_off_first[ffloor] = false;
    }
}

void ElevatorPanels__complete_pending_off(void)
{
    {
        int32_t ii;
        bool v1;
        bool v2;
        
        ii = 1;
        v1 = false;
        v2 = false;
        while((ii) <= (3))
        {
            v1 = ElevatorPanels__pending_floor_off[ii];
            v2 = ElevatorPanels__floor_off_first[ii];
            if((v1 == true) &&
            (v2 == false))
            {
                ElevatorPanels__floor_led[ii] = ElevatorPanels__button_led_inactive;
            }
            ElevatorPanels__pending_floor_off[ii] = v2;
            ii = ii+1;
        }
    }
    {
        int32_t ii;
        
        ii = 1;
        while((ii) <= (3))
        {
            ElevatorPanels__floor_off_first[ii] = false;
            ii = ii+1;
        }
    }
    {
        int32_t ii;
        bool v1;
        bool v2;
        
        ii = 1;
        v1 = false;
        v2 = false;
        while((ii) <= (2))
        {
            v1 = ElevatorPanels__pending_up_off[ii];
            v2 = ElevatorPanels__dir_up_off_first[ii];
            if((v1 == true) &&
            (v2 == false))
            {
                ElevatorPanels__up_led[ii] = ElevatorPanels__button_led_inactive;
            }
            ElevatorPanels__pending_up_off[ii] = v2;
            ii = ii+1;
        }
    }
    {
        int32_t ii;
        
        ii = 1;
        while((ii) <= (2))
        {
            ElevatorPanels__dir_up_off_first[ii] = false;
            ii = ii+1;
        }
    }
    {
        int32_t ii;
        bool v1;
        bool v2;
        
        ii = 2;
        v1 = false;
        v2 = false;
        while((ii) <= (3))
        {
            v1 = ElevatorPanels__pending_down_off[ii];
            v2 = ElevatorPanels__dir_down_off_first[ii];
            if((v1 == true) &&
            (v2 == false))
            {
                ElevatorPanels__down_led[ii] = ElevatorPanels__button_led_inactive;
            }
            ElevatorPanels__pending_down_off[ii] = v2;
            ii = ii+1;
        }
    }
    {
        int32_t ii;
        
        ii = 2;
        while((ii) <= (3))
        {
            ElevatorPanels__dir_down_off_first[ii] = false;
            ii = ii+1;
        }
    }
    if((ElevatorPanels__pending_door_open_off == true) &&
    (ElevatorPanels__door_open_off_first == false))
    {
        ElevatorPanels__door_open_led = ElevatorPanels__button_led_inactive;
    }
    if((ElevatorPanels__pending_door_close_off == true) &&
    (ElevatorPanels__door_close_off_first == false))
    {
        ElevatorPanels__door_close_led = ElevatorPanels__button_led_inactive;
    }
    ElevatorPanels__pending_door_open_off = ElevatorPanels__door_open_off_first;
    ElevatorPanels__pending_door_close_off = ElevatorPanels__door_close_off_first;
    ElevatorPanels__door_open_off_first = false;
    ElevatorPanels__door_close_off_first = false;
}

void ElevatorPanels__step_floor_blink_on(void)
{
    {
        int32_t ii;
        bool v1;
        bool v2;
        
        ii = 1;
        v1 = false;
        v2 = false;
        while((ii) <= (3))
        {
            v1 = ElevatorPanels__pending_floor_on[ii];
            v2 = ElevatorPanels__floor_on_first[ii];
            if((v1 == true) &&
            (v2 == false))
            {
                ElevatorPanels__floor_led[ii] = ElevatorPanels__button_led_active;
            }
            ElevatorPanels__pending_floor_on[ii] = v2;
            ii = ii+1;
        }
    }
    {
        int32_t ii;
        
        ii = 1;
        while((ii) <= (3))
        {
            ElevatorPanels__floor_on_first[ii] = false;
            ii = ii+1;
        }
    }
}

void ElevatorPanels__step_floor_blink_on_and_show_broken(void)
{
    {
        int32_t ii;
        bool v1;
        bool v2;
        
        ii = 1;
        v1 = false;
        v2 = false;
        while((ii) <= (3))
        {
            v1 = ElevatorPanels__pending_floor_on[ii];
            v2 = ElevatorPanels__floor_on_first[ii];
            if((v1 == true) &&
            (v2 == false))
            {
                ElevatorPanels__floor_led[ii] = ElevatorPanels__button_led_active;
            }
            ElevatorPanels__pending_floor_on[ii] = v2;
            ii = ii+1;
        }
    }
    {
        int32_t ii;
        
        ii = 1;
        while((ii) <= (3))
        {
            ElevatorPanels__floor_on_first[ii] = false;
            ii = ii+1;
        }
    }
    ElevatorPanels__panel_curr_direction = ElevatorPanels__panel_dir_broken_elevator;
}

void ElevatorPanels__set_panel_floor(int32_t ffloor)
{
    ElevatorPanels__panel_floor = ffloor;
}

void ElevatorPanels__set_panel_direction(ElevatorPanels__PANEL_DIR_STATES ddir)
{
    ElevatorPanels__panel_curr_direction = ddir;
}

void ElevatorPanels__update_panel_display(int32_t ffloor, ElevatorPanels__PANEL_DIR_STATES ddir)
{
    ElevatorPanels__panel_floor = ffloor;
    ElevatorPanels__panel_curr_direction = ddir;
}

void ElevatorPanels__show_panel_broken(void)
{
    ElevatorPanels__panel_curr_direction = ElevatorPanels__panel_dir_broken_elevator;
}

void ElevatorPanels__clear_panel_broken(void)
{
    ElevatorPanels__panel_curr_direction = ElevatorPanels__panel_dir_inactive;
}

void ElevatorPanels__change_excess_weight(bool on_off)
{
    ElevatorPanels__excess_weight_indicator = on_off;
}

void ElevatorPanels__change_maintenance_indicator(bool on_off)
{
    ElevatorPanels__maintenance_indicator = on_off;
}

void ElevatorPanels__get_panel_floor(int32_t *res)
{
    (*res) = ElevatorPanels__panel_floor;
}

void ElevatorPanels__get_panel_direction(ElevatorPanels__PANEL_DIR_STATES *res)
{
    (*res) = ElevatorPanels__panel_curr_direction;
}

void ElevatorPanels__is_panel_broken(bool *res)
{
    (*res) = ((ElevatorPanels__panel_curr_direction == ElevatorPanels__panel_dir_broken_elevator) ? true : false);
}

void ElevatorPanels__is_excess_weight_on(bool *res)
{
    (*res) = ElevatorPanels__excess_weight_indicator;
}

void ElevatorPanels__is_dir_button_pressed(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir, bool *res)
{
    ElevatorPanels__BUTTON_PRESS_STATES bb;
    
    if(ddir == ElevatorContext__button_dir_up)
    {
        bb = ElevatorPanels__up_press[ffloor];
    }
    else
    {
        bb = ElevatorPanels__down_press[ffloor];
    }
    (*res) = ((bb == ElevatorPanels__button_press) ? true : false);
}

void ElevatorPanels__is_floor_button_pressed(int32_t ffloor, bool *res)
{
    ElevatorPanels__BUTTON_PRESS_STATES bb;
    
    bb = ElevatorPanels__floor_press[ffloor];
    (*res) = ((bb == ElevatorPanels__button_press) ? true : false);
}

void ElevatorPanels__is_door_button_pressed(ElevatorPanels__BUTTON_DOOR_OPTIONS dbutton, bool *res)
{
    if(dbutton == ElevatorPanels__button_door_open)
    {
        (*res) = ((ElevatorPanels__door_open_press == ElevatorPanels__button_press) ? true : false);
    }
    else
    {
        (*res) = ((ElevatorPanels__door_close_press == ElevatorPanels__button_press) ? true : false);
    }
}

void ElevatorPanels__get_dir_led(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir, ElevatorPanels__BUTTON_LED_STATES *res)
{
    if(ddir == ElevatorContext__button_dir_up)
    {
        (*res) = ElevatorPanels__up_led[ffloor];
    }
    else
    {
        (*res) = ElevatorPanels__down_led[ffloor];
    }
}

void ElevatorPanels__get_floor_led(int32_t ffloor, ElevatorPanels__BUTTON_LED_STATES *res)
{
    (*res) = ElevatorPanels__floor_led[ffloor];
}

void ElevatorPanels__get_door_led(ElevatorPanels__BUTTON_DOOR_OPTIONS dbutton, ElevatorPanels__BUTTON_LED_STATES *res)
{
    if(dbutton == ElevatorPanels__button_door_open)
    {
        (*res) = ElevatorPanels__door_open_led;
    }
    else
    {
        (*res) = ElevatorPanels__door_close_led;
    }
}

void ElevatorPanels__are_all_leds_inactive(bool *res)
{
    ElevatorPanels__BUTTON_LED_STATES b1;
    ElevatorPanels__BUTTON_LED_STATES b2;
    ElevatorPanels__BUTTON_LED_STATES b3;
    ElevatorPanels__BUTTON_LED_STATES b4;
    ElevatorPanels__BUTTON_LED_STATES b5;
    ElevatorPanels__BUTTON_LED_STATES b6;
    ElevatorPanels__BUTTON_LED_STATES b7;
    
    b1 = ElevatorPanels__floor_led[1];
    b2 = ElevatorPanels__floor_led[2];
    b3 = ElevatorPanels__floor_led[3];
    b4 = ElevatorPanels__up_led[1];
    b5 = ElevatorPanels__up_led[2];
    b6 = ElevatorPanels__down_led[2];
    b7 = ElevatorPanels__down_led[3];
    (*res) = ((((((((((b1 == ElevatorPanels__button_led_inactive) &&(b2 == ElevatorPanels__button_led_inactive)) &&(b3 == ElevatorPanels__button_led_inactive)) &&(b4 == ElevatorPanels__button_led_inactive)) &&(b5 == ElevatorPanels__button_led_inactive)) &&(b6 == ElevatorPanels__button_led_inactive)) &&(b7 == ElevatorPanels__button_led_inactive)) &&(ElevatorPanels__door_open_led == ElevatorPanels__button_led_inactive)) &&(ElevatorPanels__door_close_led == ElevatorPanels__button_led_inactive)) ? true : false);
}

void ElevatorPanels__has_pending_floor_blink_on(bool *res)
{
    bool b1;
    bool b2;
    bool b3;
    
    b1 = ElevatorPanels__pending_floor_on[1];
    b2 = ElevatorPanels__pending_floor_on[2];
    b3 = ElevatorPanels__pending_floor_on[3];
    (*res) = ((((b1 == true) ||(b2 == true)) ||(b3 == true)) ? true : false);
}

