/* WARNING if type checker is not performed, translation could contain errors ! */

#include "ElevatorControl.h"

/* Clause SEES */
#include "ElevatorContext.h"

/* Clause IMPORTS */
#include "RequestService.h"

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */

/* Array and record constants */
/* Clause CONCRETE_VARIABLES */

static bool ElevatorControl__door_changed;
static bool ElevatorControl__floor_unproc[4];
static bool ElevatorControl__up_unproc[3];
static bool ElevatorControl__down_unproc[4];
/* Clause INITIALISATION */
void ElevatorControl__INITIALISATION(void)
{
    
    RequestService__INITIALISATION();
    ElevatorControl__door_changed = false;
    ElevatorControl__floor_unproc[0] = false;
    ElevatorControl__floor_unproc[1] = false;
    ElevatorControl__floor_unproc[2] = false;
    ElevatorControl__floor_unproc[3] = false;
    ElevatorControl__up_unproc[0] = false;
    ElevatorControl__up_unproc[1] = false;
    ElevatorControl__up_unproc[2] = false;
    ElevatorControl__down_unproc[0] = false;
    ElevatorControl__down_unproc[1] = false;
    ElevatorControl__down_unproc[2] = false;
    ElevatorControl__down_unproc[3] = false;
}

/* Clause OPERATIONS */

void ElevatorControl__refresh_display(void)
{
    int32_t cf;
    CabinState__CABIN_STATES st;
    ElevatorPanels__PANEL_DIR_STATES pd;
    
    CabinState__get_current_floor(&cf);
    CabinState__get_movement_state(&st);
    pd = ElevatorPanels__panel_dir_inactive;
    if(st == CabinState__moving_up)
    {
        pd = ElevatorPanels__panel_dir_up;
    }
    else if(st == CabinState__moving_down)
    {
        pd = ElevatorPanels__panel_dir_down;
    }
    ElevatorPanels__update_panel_display(cf, pd);
}

void ElevatorControl__advance_time(void)
{
    RequestService__advance_control_time();
    ElevatorControl__door_changed = false;
    {
        int32_t ii;
        int32_t tt;
        
        ii = 1;
        tt = 0;
        while((ii) <= (3))
        {
            ElevatorTimers__get_button_floor_timer(ii, &tt);
            if((tt) >= (3))
            {
                ElevatorControl__floor_unproc[ii] = true;
            }
            ii = ii+1;
        }
        ii = 1;
        while((ii) <= (2))
        {
            ElevatorTimers__get_button_dir_timer(ii, ElevatorContext__button_dir_up, &tt);
            if((tt) >= (3))
            {
                ElevatorControl__up_unproc[ii] = true;
            }
            ii = ii+1;
        }
        ii = 2;
        while((ii) <= (3))
        {
            ElevatorTimers__get_button_dir_timer(ii, ElevatorContext__button_dir_down, &tt);
            if((tt) >= (3))
            {
                ElevatorControl__down_unproc[ii] = true;
            }
            ii = ii+1;
        }
    }
}

void ElevatorControl__advance_broken_time(void)
{
    RequestService__release_and_reset_buttons();
}

void ElevatorControl__select_request(void)
{
    RequestService__select_next_request();
}

void ElevatorControl__start_travel(void)
{
    int32_t ar;
    int32_t cf;
    
    RequestService__get_active_request(&ar);
    CabinState__get_current_floor(&cf);
    if((ar) > (cf))
    {
        RequestService__start_moving(CabinState__up);
    }
    else
    {
        RequestService__start_moving(CabinState__down);
    }
}

void ElevatorControl__move_travel(void)
{
    RequestService__move_one_floor();
}

void ElevatorControl__stop_at_target(void)
{
    RequestService__stop_cabin();
}

void ElevatorControl__serve_target(void)
{
    RequestService__serve_active_request();
}

void ElevatorControl__advance_to_cancellation_stop(void)
{
    RequestService__stop_at_next_floor();
}

void ElevatorControl__add_passenger_weight(int32_t ww)
{
    RequestService__add_cabin_weight(ww);
}

void ElevatorControl__remove_passenger_weight(int32_t ww)
{
    RequestService__remove_cabin_weight(ww);
}

void ElevatorControl__zero_weight(void)
{
    RequestService__zero_cabin_weight();
}

void ElevatorControl__insert_key_event(void)
{
    RequestService__insert_maintenance_key();
}

void ElevatorControl__start_maintenance(void)
{
    RequestService__enter_maintenance_and_reset();
    ElevatorControl__floor_unproc[0] = false;
    ElevatorControl__floor_unproc[1] = false;
    ElevatorControl__floor_unproc[2] = false;
    ElevatorControl__floor_unproc[3] = false;
    ElevatorControl__up_unproc[0] = false;
    ElevatorControl__up_unproc[1] = false;
    ElevatorControl__up_unproc[2] = false;
    ElevatorControl__down_unproc[0] = false;
    ElevatorControl__down_unproc[1] = false;
    ElevatorControl__down_unproc[2] = false;
    ElevatorControl__down_unproc[3] = false;
}

void ElevatorControl__stop_maintenance(void)
{
    RequestService__exit_maintenance_mode();
}

void ElevatorControl__press_internal(int32_t ffloor)
{
    bool mm;
    bool bb;
    
    mm = false;
    bb = false;
    ElevatorMaintenance__is_maintenance_mode(&mm);
    ElevatorTimers__is_cabin_broken(&bb);
    if(mm == true)
    {
        ElevatorPanels__press_floor_button_and_blink_off(ffloor);
    }
    else if(bb == true)
    {
        ElevatorPanels__press_floor_button(ffloor);
    }
    else
    {
        ElevatorPanels__press_floor_button(ffloor);
        ElevatorControl__floor_unproc[ffloor] = true;
    }
}

void ElevatorControl__register_internal(int32_t ffloor)
{
    ElevatorRequests__register_internal_request(ffloor);
    ElevatorControl__floor_unproc[ffloor] = false;
}

void ElevatorControl__release_internal(int32_t ffloor)
{
    RequestService__release_internal_and_reset(ffloor);
    ElevatorControl__floor_unproc[ffloor] = false;
}

void ElevatorControl__press_up(int32_t ffloor)
{
    bool mm;
    bool bb;
    
    mm = false;
    bb = false;
    ElevatorMaintenance__is_maintenance_mode(&mm);
    ElevatorTimers__is_cabin_broken(&bb);
    if(mm == true)
    {
        ElevatorPanels__press_dir_button_and_blink_off(ffloor, ElevatorContext__button_dir_up);
    }
    else if(bb == true)
    {
        ElevatorPanels__press_dir_button(ffloor, ElevatorContext__button_dir_up);
    }
    else
    {
        ElevatorPanels__press_dir_button(ffloor, ElevatorContext__button_dir_up);
        ElevatorControl__up_unproc[ffloor] = true;
    }
}

void ElevatorControl__register_up(int32_t ffloor)
{
    ElevatorRequests__register_up_request(ffloor);
    ElevatorControl__up_unproc[ffloor] = false;
}

void ElevatorControl__release_up(int32_t ffloor)
{
    RequestService__release_up_and_reset(ffloor);
    ElevatorControl__up_unproc[ffloor] = false;
}

void ElevatorControl__press_down(int32_t ffloor)
{
    bool mm;
    bool bb;
    
    mm = false;
    bb = false;
    ElevatorMaintenance__is_maintenance_mode(&mm);
    ElevatorTimers__is_cabin_broken(&bb);
    if(mm == true)
    {
        ElevatorPanels__press_dir_button_and_blink_off(ffloor, ElevatorContext__button_dir_down);
    }
    else if(bb == true)
    {
        ElevatorPanels__press_dir_button(ffloor, ElevatorContext__button_dir_down);
    }
    else
    {
        ElevatorPanels__press_dir_button(ffloor, ElevatorContext__button_dir_down);
        ElevatorControl__down_unproc[ffloor] = true;
    }
}

void ElevatorControl__register_down(int32_t ffloor)
{
    ElevatorRequests__register_down_request(ffloor);
    ElevatorControl__down_unproc[ffloor] = false;
}

void ElevatorControl__release_down(int32_t ffloor)
{
    RequestService__release_down_and_reset(ffloor);
    ElevatorControl__down_unproc[ffloor] = false;
}

void ElevatorControl__cancel_internal_by_time(int32_t ffloor)
{
    RequestService__cancel_internal_and_reset(ffloor);
    ElevatorControl__floor_unproc[ffloor] = false;
}

void ElevatorControl__reject_last_internal_by_time(int32_t ffloor)
{
    RequestService__reject_internal_and_reset(ffloor);
    ElevatorControl__floor_unproc[ffloor] = false;
}

void ElevatorControl__cancel_up_by_time(int32_t ffloor)
{
    RequestService__cancel_up_and_reset(ffloor);
    ElevatorControl__up_unproc[ffloor] = false;
}

void ElevatorControl__cancel_down_by_time(int32_t ffloor)
{
    RequestService__cancel_down_and_reset(ffloor);
    ElevatorControl__down_unproc[ffloor] = false;
}

void ElevatorControl__press_door(ElevatorPanels__BUTTON_DOOR_OPTIONS dbutton)
{
    bool mm;
    
    mm = false;
    ElevatorMaintenance__is_maintenance_mode(&mm);
    if(mm == true)
    {
        ElevatorPanels__press_door_button_and_blink_off(dbutton);
    }
    else
    {
        ElevatorPanels__press_door_button(dbutton);
    }
}

void ElevatorControl__release_door(ElevatorPanels__BUTTON_DOOR_OPTIONS dbutton)
{
    ElevatorPanels__release_door_button(dbutton);
}

void ElevatorControl__advance_maintenance_time(void)
{
    ElevatorPanels__complete_pending_off();
}

void ElevatorControl__open_door_automatically(void)
{
    CabinDoor__open_automatically();
    ElevatorControl__door_changed = true;
}

void ElevatorControl__close_door_automatically(void)
{
    RequestService__close_door_auto_and_refresh();
    ElevatorControl__door_changed = true;
}

void ElevatorControl__open_door_immediately(void)
{
    RequestService__open_door_immediate_and_clear();
    ElevatorControl__door_changed = true;
}

void ElevatorControl__close_door_immediately(void)
{
    RequestService__close_door_immediate_and_clear();
    ElevatorControl__door_changed = true;
}

