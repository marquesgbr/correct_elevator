/* WARNING if type checker is not performed, translation could contain errors ! */

#include "ElevatorSubsystems.h"

/* Clause SEES */
#include "ElevatorContext.h"

/* Clause IMPORTS */
#include "RequestService.h"
#include "CabinDoor.h"
#include "ElevatorTimers.h"

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */

#define ElevatorSubsystems__SUB_NO_REQUEST 0
#define ElevatorSubsystems__SUB_BUTTON_HOLD_LIMIT 3
#define ElevatorSubsystems__SUB_DOOR_OPEN_LIMIT 120
/* Array and record constants */
/* Clause CONCRETE_VARIABLES */

/* Clause INITIALISATION */
void ElevatorSubsystems__INITIALISATION(void)
{
    
    CabinDoor__INITIALISATION();
    ElevatorTimers__INITIALISATION();
    RequestService__INITIALISATION();
    ;
}

/* Clause OPERATIONS */

void ElevatorSubsystems__sub_is_maintenance_mode(bool *res)
{
    ElevatorMaintenance__is_maintenance_mode(res);
}

void ElevatorSubsystems__sub_is_cabin_broken(bool *res)
{
    ElevatorTimers__is_cabin_broken(res);
}

void ElevatorSubsystems__sub_get_button_floor_timer(int32_t ffloor, int32_t *res)
{
    ElevatorTimers__get_button_floor_timer(ffloor, res);
}

void ElevatorSubsystems__sub_get_button_dir_timer(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir, int32_t *res)
{
    ElevatorTimers__get_button_dir_timer(ffloor, ddir, res);
}

void ElevatorSubsystems__sub_refresh_display(void)
{
    int32_t fl;
    CabinState__CABIN_STATES st;
    ElevatorPanels__PANEL_DIR_STATES pdir;
    
    CabinState__get_current_floor(&fl);
    CabinState__get_movement_state(&st);
    if(st == CabinState__rest)
    {
        pdir = ElevatorPanels__panel_dir_inactive;
    }
    else if(st == CabinState__moving_up)
    {
        pdir = ElevatorPanels__panel_dir_up;
    }
    else
    {
        pdir = ElevatorPanels__panel_dir_down;
    }
    ElevatorPanels__update_panel_display(fl, pdir);
}

void ElevatorSubsystems__sub_advance_time_step(void)
{
    bool has_blink;
    bool d_open;
    int32_t d_timer;
    int32_t next_t;
    bool will_break;
    
    ElevatorPanels__has_pending_floor_blink_on(&has_blink);
    CabinDoor__is_door_open(&d_open);
    ElevatorTimers__get_door_open_timer(&d_timer);
    next_t = d_timer+1;
    will_break = false;
    if(d_open == true)
    {
        if((d_timer) < (ElevatorSubsystems__SUB_DOOR_OPEN_LIMIT))
        {
            if((next_t) >= (ElevatorSubsystems__SUB_DOOR_OPEN_LIMIT))
            {
                will_break = true;
            }
        }
    }
    ElevatorTimers__tick();
    if(has_blink == true)
    {
        if(will_break == true)
        {
            ElevatorPanels__step_floor_blink_on_and_show_broken();
        }
        else
        {
            ElevatorPanels__step_floor_blink_on();
        }
    }
    else if(will_break == true)
    {
        ElevatorPanels__show_panel_broken();
    }
}

void ElevatorSubsystems__sub_advance_broken_time(void)
{
    ElevatorPanels__release_floor_and_dir_buttons();
    ElevatorTimers__reset_all_button_timers();
}

void ElevatorSubsystems__sub_select_request(void)
{
    RequestService__select_next_request();
}

void ElevatorSubsystems__sub_start_travel(void)
{
    int32_t act;
    int32_t fl;
    
    RequestService__get_active_request(&act);
    CabinState__get_current_floor(&fl);
    if((act) > (fl))
    {
        RequestService__start_moving(CabinState__up);
    }
    else
    {
        RequestService__start_moving(CabinState__down);
    }
}

void ElevatorSubsystems__sub_move_travel(void)
{
    RequestService__move_one_floor();
}

void ElevatorSubsystems__sub_stop_at_target(void)
{
    RequestService__stop_cabin();
}

void ElevatorSubsystems__sub_serve_target(void)
{
    RequestService__serve_active_request();
}

void ElevatorSubsystems__sub_advance_to_cancellation_stop(void)
{
    RequestService__stop_at_next_floor();
}

void ElevatorSubsystems__sub_add_weight(int32_t ww)
{
    RequestService__add_cabin_weight(ww);
}

void ElevatorSubsystems__sub_remove_weight(int32_t ww)
{
    RequestService__remove_cabin_weight(ww);
}

void ElevatorSubsystems__sub_zero_weight(void)
{
    RequestService__zero_cabin_weight();
}

void ElevatorSubsystems__sub_insert_key(void)
{
    RequestService__insert_maintenance_key();
}

void ElevatorSubsystems__sub_start_maintenance(void)
{
    RequestService__enter_maintenance_mode();
    ElevatorTimers__reset_all_button_timers();
}

void ElevatorSubsystems__sub_stop_maintenance(void)
{
    RequestService__exit_maintenance_mode();
}

void ElevatorSubsystems__sub_advance_maintenance_time(void)
{
    ElevatorPanels__complete_pending_off();
}

void ElevatorSubsystems__sub_press_internal(int32_t ffloor)
{
    bool maint;
    
    ElevatorMaintenance__is_maintenance_mode(&maint);
    if(maint == true)
    {
        ElevatorPanels__press_floor_button_and_blink_off(ffloor);
    }
    else
    {
        ElevatorPanels__press_floor_button(ffloor);
    }
}

void ElevatorSubsystems__sub_register_internal(int32_t ffloor)
{
    ElevatorRequests__register_internal_request(ffloor);
}

void ElevatorSubsystems__sub_release_internal(int32_t ffloor)
{
    ElevatorPanels__release_floor_button(ffloor);
    ElevatorTimers__reset_button_floor_timer(ffloor);
}

void ElevatorSubsystems__sub_press_up(int32_t ffloor)
{
    bool maint;
    
    ElevatorMaintenance__is_maintenance_mode(&maint);
    if(maint == true)
    {
        ElevatorPanels__press_dir_button_and_blink_off(ffloor, ElevatorContext__button_dir_up);
    }
    else
    {
        ElevatorPanels__press_dir_button(ffloor, ElevatorContext__button_dir_up);
    }
}

void ElevatorSubsystems__sub_register_up(int32_t ffloor)
{
    ElevatorRequests__register_up_request(ffloor);
}

void ElevatorSubsystems__sub_release_up(int32_t ffloor)
{
    ElevatorPanels__release_dir_button(ffloor, ElevatorContext__button_dir_up);
    ElevatorTimers__reset_button_dir_timer(ffloor, ElevatorContext__button_dir_up);
}

void ElevatorSubsystems__sub_press_down(int32_t ffloor)
{
    bool maint;
    
    ElevatorMaintenance__is_maintenance_mode(&maint);
    if(maint == true)
    {
        ElevatorPanels__press_dir_button_and_blink_off(ffloor, ElevatorContext__button_dir_down);
    }
    else
    {
        ElevatorPanels__press_dir_button(ffloor, ElevatorContext__button_dir_down);
    }
}

void ElevatorSubsystems__sub_register_down(int32_t ffloor)
{
    ElevatorRequests__register_down_request(ffloor);
}

void ElevatorSubsystems__sub_release_down(int32_t ffloor)
{
    ElevatorPanels__release_dir_button(ffloor, ElevatorContext__button_dir_down);
    ElevatorTimers__reset_button_dir_timer(ffloor, ElevatorContext__button_dir_down);
}

void ElevatorSubsystems__sub_cancel_internal_by_time(int32_t ffloor)
{
    RequestService__cancel_internal_hold(ffloor);
    ElevatorTimers__reset_button_floor_timer(ffloor);
}

void ElevatorSubsystems__sub_reject_last_internal_by_time(int32_t ffloor)
{
    RequestService__reject_last_internal_hold(ffloor);
    ElevatorTimers__reset_button_floor_timer(ffloor);
}

void ElevatorSubsystems__sub_cancel_up_by_time(int32_t ffloor)
{
    RequestService__cancel_up_hold(ffloor);
    ElevatorTimers__reset_button_dir_timer(ffloor, ElevatorContext__button_dir_up);
}

void ElevatorSubsystems__sub_cancel_down_by_time(int32_t ffloor)
{
    RequestService__cancel_down_hold(ffloor);
    ElevatorTimers__reset_button_dir_timer(ffloor, ElevatorContext__button_dir_down);
}

void ElevatorSubsystems__sub_press_door(bool is_open_btn)
{
    bool maint;
    ElevatorPanels__BUTTON_DOOR_OPTIONS dbtn;
    
    ElevatorMaintenance__is_maintenance_mode(&maint);
    if(is_open_btn == true)
    {
        dbtn = ElevatorPanels__button_door_open;
    }
    else
    {
        dbtn = ElevatorPanels__button_door_close;
    }
    if(maint == true)
    {
        ElevatorPanels__press_door_button_and_blink_off(dbtn);
    }
    else
    {
        ElevatorPanels__press_door_button(dbtn);
    }
}

void ElevatorSubsystems__sub_release_door(bool is_open_btn)
{
    ElevatorPanels__BUTTON_DOOR_OPTIONS dbtn;
    
    if(is_open_btn == true)
    {
        dbtn = ElevatorPanels__button_door_open;
    }
    else
    {
        dbtn = ElevatorPanels__button_door_close;
    }
    ElevatorPanels__release_door_button(dbtn);
}

void ElevatorSubsystems__sub_open_door_automatically(void)
{
    CabinDoor__open_automatically();
}

void ElevatorSubsystems__sub_close_door_automatically(void)
{
    int32_t fl;
    CabinState__CABIN_STATES st;
    ElevatorPanels__PANEL_DIR_STATES pdir;
    
    CabinState__get_current_floor(&fl);
    CabinState__get_movement_state(&st);
    if(st == CabinState__rest)
    {
        pdir = ElevatorPanels__panel_dir_inactive;
    }
    else if(st == CabinState__moving_up)
    {
        pdir = ElevatorPanels__panel_dir_up;
    }
    else
    {
        pdir = ElevatorPanels__panel_dir_down;
    }
    CabinDoor__close_automatically();
    ElevatorTimers__reset_open_door_timer_and_clear_broken();
    ElevatorPanels__update_panel_display(fl, pdir);
}

void ElevatorSubsystems__sub_open_door_immediately(void)
{
    int32_t fl;
    CabinState__CABIN_STATES st;
    ElevatorPanels__PANEL_DIR_STATES pdir;
    
    CabinState__get_current_floor(&fl);
    CabinState__get_movement_state(&st);
    if(st == CabinState__rest)
    {
        pdir = ElevatorPanels__panel_dir_inactive;
    }
    else if(st == CabinState__moving_up)
    {
        pdir = ElevatorPanels__panel_dir_up;
    }
    else
    {
        pdir = ElevatorPanels__panel_dir_down;
    }
    CabinDoor__open_immediately();
    ElevatorPanels__clear_door_led_and_display(ElevatorPanels__button_door_open, fl, pdir);
}

void ElevatorSubsystems__sub_close_door_immediately(void)
{
    int32_t fl;
    CabinState__CABIN_STATES st;
    ElevatorPanels__PANEL_DIR_STATES pdir;
    
    CabinState__get_current_floor(&fl);
    CabinState__get_movement_state(&st);
    if(st == CabinState__rest)
    {
        pdir = ElevatorPanels__panel_dir_inactive;
    }
    else if(st == CabinState__moving_up)
    {
        pdir = ElevatorPanels__panel_dir_up;
    }
    else
    {
        pdir = ElevatorPanels__panel_dir_down;
    }
    CabinDoor__close_immediately();
    ElevatorTimers__reset_open_door_timer_and_clear_broken();
    ElevatorPanels__clear_door_led_and_display(ElevatorPanels__button_door_close, fl, pdir);
}

