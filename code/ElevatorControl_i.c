/* WARNING if type checker is not performed, translation could contain errors ! */

#include "ElevatorControl.h"

/* Clause SEES */
#include "ElevatorContext.h"

/* Clause IMPORTS */
#include "ElevatorSubsystems.h"

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */

/* Array and record constants */
/* Clause CONCRETE_VARIABLES */

static bool ElevatorControl__door_state_changed_i;
static bool ElevatorControl__floor_unproc_i[ElevatorContext__MAX_FLOOR+1];
static bool ElevatorControl__dir_unproc_up_i[ElevatorContext__MAX_FLOOR+1];
static bool ElevatorControl__dir_unproc_down_i[ElevatorContext__MAX_FLOOR+1];
/* Clause LOCAL_OPERATIONS */

static void ElevatorControl__scan_floor_unprocessed(void);
static void ElevatorControl__scan_up_unprocessed(void);
static void ElevatorControl__scan_down_unprocessed(void);
static void ElevatorControl__clear_all_unprocessed(void);
/* Clause INITIALISATION */
void ElevatorControl__INITIALISATION(void)
{
    
    unsigned int i = 0;
    ElevatorSubsystems__INITIALISATION();
    ElevatorControl__door_state_changed_i = false;
    for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
    {
        ElevatorControl__floor_unproc_i[i] = false;
    }
    for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
    {
        ElevatorControl__dir_unproc_up_i[i] = false;
    }
    for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
    {
        ElevatorControl__dir_unproc_down_i[i] = false;
    }
}

/* Clause OPERATIONS */

void ElevatorControl__scan_floor_unprocessed(void)
{
    int32_t ii;
    int32_t tmr;
    
    ii = ElevatorContext__MIN_FLOOR;
    tmr = 0;
    while((ii) <= (ElevatorContext__MAX_FLOOR))
    {
        ElevatorSubsystems__sub_get_button_floor_timer(ii, &tmr);
        if((tmr) >= (ElevatorSubsystems__SUB_BUTTON_HOLD_LIMIT))
        {
            ElevatorControl__floor_unproc_i[ii] = true;
        }
        ii = ii+1;
    }
}

void ElevatorControl__scan_up_unprocessed(void)
{
    int32_t ii;
    int32_t tmr;
    
    ii = ElevatorContext__MIN_FLOOR;
    tmr = 0;
    while((ii) < (ElevatorContext__MAX_FLOOR))
    {
        ElevatorSubsystems__sub_get_button_dir_timer(ii, ElevatorContext__button_dir_up, &tmr);
        if((tmr) >= (ElevatorSubsystems__SUB_BUTTON_HOLD_LIMIT))
        {
            ElevatorControl__dir_unproc_up_i[ii] = true;
        }
        ii = ii+1;
    }
}

void ElevatorControl__scan_down_unprocessed(void)
{
    int32_t ii;
    int32_t tmr;
    
    ii = ElevatorContext__MIN_FLOOR+1;
    tmr = 0;
    while((ii) <= (ElevatorContext__MAX_FLOOR))
    {
        ElevatorSubsystems__sub_get_button_dir_timer(ii, ElevatorContext__button_dir_down, &tmr);
        if((tmr) >= (ElevatorSubsystems__SUB_BUTTON_HOLD_LIMIT))
        {
            ElevatorControl__dir_unproc_down_i[ii] = true;
        }
        ii = ii+1;
    }
}

void ElevatorControl__clear_all_unprocessed(void)
{
    int32_t ii;
    
    ii = ElevatorContext__MIN_FLOOR;
    while((ii) <= (ElevatorContext__MAX_FLOOR))
    {
        ElevatorControl__floor_unproc_i[ii] = false;
        ElevatorControl__dir_unproc_up_i[ii] = false;
        ElevatorControl__dir_unproc_down_i[ii] = false;
        ii = ii+1;
    }
}

void ElevatorControl__refresh_display(void)
{
    ElevatorSubsystems__sub_refresh_display();
}

void ElevatorControl__advance_time(void)
{
    ElevatorControl__door_state_changed_i = false;
    ElevatorControl__scan_floor_unprocessed();
    ElevatorControl__scan_up_unprocessed();
    ElevatorControl__scan_down_unprocessed();
    ElevatorSubsystems__sub_advance_time_step();
}

void ElevatorControl__advance_broken_time(void)
{
    ElevatorSubsystems__sub_advance_broken_time();
}

void ElevatorControl__select_request(void)
{
    ElevatorSubsystems__sub_select_request();
}

void ElevatorControl__start_travel(void)
{
    ElevatorSubsystems__sub_start_travel();
}

void ElevatorControl__move_travel(void)
{
    ElevatorSubsystems__sub_move_travel();
}

void ElevatorControl__stop_at_target(void)
{
    ElevatorSubsystems__sub_stop_at_target();
}

void ElevatorControl__serve_target(void)
{
    ElevatorSubsystems__sub_serve_target();
}

void ElevatorControl__advance_to_cancellation_stop(void)
{
    ElevatorSubsystems__sub_advance_to_cancellation_stop();
}

void ElevatorControl__add_passenger_weight(int32_t ww)
{
    ElevatorSubsystems__sub_add_weight(ww);
}

void ElevatorControl__remove_passenger_weight(int32_t ww)
{
    ElevatorSubsystems__sub_remove_weight(ww);
}

void ElevatorControl__zero_weight(void)
{
    ElevatorSubsystems__sub_zero_weight();
}

void ElevatorControl__insert_key_event(void)
{
    ElevatorSubsystems__sub_insert_key();
}

void ElevatorControl__start_maintenance(void)
{
    ElevatorSubsystems__sub_start_maintenance();
    ElevatorControl__clear_all_unprocessed();
}

void ElevatorControl__stop_maintenance(void)
{
    ElevatorSubsystems__sub_stop_maintenance();
}

void ElevatorControl__press_internal(int32_t ffloor)
{
    bool maint;
    bool brk;
    
    ElevatorSubsystems__sub_is_maintenance_mode(&maint);
    ElevatorSubsystems__sub_is_cabin_broken(&brk);
    ElevatorSubsystems__sub_press_internal(ffloor);
    if(maint == false)
    {
        if(brk == false)
        {
            ElevatorControl__floor_unproc_i[ffloor] = true;
        }
    }
}

void ElevatorControl__register_internal(int32_t ffloor)
{
    ElevatorSubsystems__sub_register_internal(ffloor);
    ElevatorControl__floor_unproc_i[ffloor] = false;
}

void ElevatorControl__release_internal(int32_t ffloor)
{
    ElevatorSubsystems__sub_release_internal(ffloor);
}

void ElevatorControl__press_up(int32_t ffloor)
{
    bool maint;
    bool brk;
    
    ElevatorSubsystems__sub_is_maintenance_mode(&maint);
    ElevatorSubsystems__sub_is_cabin_broken(&brk);
    ElevatorSubsystems__sub_press_up(ffloor);
    if(maint == false)
    {
        if(brk == false)
        {
            ElevatorControl__dir_unproc_up_i[ffloor] = true;
        }
    }
}

void ElevatorControl__register_up(int32_t ffloor)
{
    ElevatorSubsystems__sub_register_up(ffloor);
    ElevatorControl__dir_unproc_up_i[ffloor] = false;
}

void ElevatorControl__release_up(int32_t ffloor)
{
    ElevatorSubsystems__sub_release_up(ffloor);
}

void ElevatorControl__press_down(int32_t ffloor)
{
    bool maint;
    bool brk;
    
    ElevatorSubsystems__sub_is_maintenance_mode(&maint);
    ElevatorSubsystems__sub_is_cabin_broken(&brk);
    ElevatorSubsystems__sub_press_down(ffloor);
    if(maint == false)
    {
        if(brk == false)
        {
            ElevatorControl__dir_unproc_down_i[ffloor] = true;
        }
    }
}

void ElevatorControl__register_down(int32_t ffloor)
{
    ElevatorSubsystems__sub_register_down(ffloor);
    ElevatorControl__dir_unproc_down_i[ffloor] = false;
}

void ElevatorControl__release_down(int32_t ffloor)
{
    ElevatorSubsystems__sub_release_down(ffloor);
}

void ElevatorControl__cancel_internal_by_time(int32_t ffloor)
{
    ElevatorSubsystems__sub_cancel_internal_by_time(ffloor);
    ElevatorControl__floor_unproc_i[ffloor] = false;
}

void ElevatorControl__reject_last_internal_by_time(int32_t ffloor)
{
    ElevatorSubsystems__sub_reject_last_internal_by_time(ffloor);
    ElevatorControl__floor_unproc_i[ffloor] = false;
}

void ElevatorControl__cancel_up_by_time(int32_t ffloor)
{
    ElevatorSubsystems__sub_cancel_up_by_time(ffloor);
    ElevatorControl__dir_unproc_up_i[ffloor] = false;
}

void ElevatorControl__cancel_down_by_time(int32_t ffloor)
{
    ElevatorSubsystems__sub_cancel_down_by_time(ffloor);
    ElevatorControl__dir_unproc_down_i[ffloor] = false;
}

void ElevatorControl__press_door(ElevatorControl__BUTTON_DOOR_OPTIONS dbutton)
{
    if(dbutton == ElevatorControl__button_door_open)
    {
        ElevatorSubsystems__sub_press_door(true);
    }
    else
    {
        ElevatorSubsystems__sub_press_door(false);
    }
}

void ElevatorControl__release_door(ElevatorControl__BUTTON_DOOR_OPTIONS dbutton)
{
    if(dbutton == ElevatorControl__button_door_open)
    {
        ElevatorSubsystems__sub_release_door(true);
    }
    else
    {
        ElevatorSubsystems__sub_release_door(false);
    }
}

void ElevatorControl__advance_maintenance_time(void)
{
    ElevatorSubsystems__sub_advance_maintenance_time();
}

void ElevatorControl__open_door_automatically(void)
{
    ElevatorSubsystems__sub_open_door_automatically();
    ElevatorControl__door_state_changed_i = true;
}

void ElevatorControl__close_door_automatically(void)
{
    ElevatorSubsystems__sub_close_door_automatically();
    ElevatorControl__door_state_changed_i = true;
}

void ElevatorControl__open_door_immediately(void)
{
    ElevatorSubsystems__sub_open_door_immediately();
    ElevatorControl__door_state_changed_i = true;
}

void ElevatorControl__close_door_immediately(void)
{
    ElevatorSubsystems__sub_close_door_immediately();
    ElevatorControl__door_state_changed_i = true;
}

