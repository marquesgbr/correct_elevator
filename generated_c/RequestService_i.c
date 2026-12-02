/* WARNING if type checker is not performed, translation could contain errors ! */

#include "RequestService.h"

/* Clause SEES */
#include "ElevatorContext.h"

/* Clause IMPORTS */
#include "CabinState.h"
#include "ElevatorRequests.h"
#include "CabinCapacity.h"
#include "ElevatorMaintenance.h"
#include "CabinDoor.h"
#include "ElevatorTimers.h"

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */

#define RequestService__NO_REQUEST 0
/* Array and record constants */
/* Clause CONCRETE_VARIABLES */

static int32_t RequestService__active_request;
static CabinState__MOVEMENT_DIRECTIONS RequestService__sweep_dir;
static bool RequestService__stop_requested;
/* Clause INITIALISATION */
void RequestService__INITIALISATION(void)
{
    
    CabinCapacity__INITIALISATION();
    CabinState__INITIALISATION();
    ElevatorRequests__INITIALISATION();
    CabinDoor__INITIALISATION();
    ElevatorMaintenance__INITIALISATION();
    ElevatorTimers__INITIALISATION();
    RequestService__active_request = 0;
    RequestService__sweep_dir = CabinState__up;
    RequestService__stop_requested = false;
}

/* Clause OPERATIONS */

void RequestService__select_next_request(void)
{
    int32_t cf;
    CabinState__MOVEMENT_DIRECTIONS dir;
    int32_t ii;
    bool found;
    bool bb;
    
    CabinState__get_current_floor(&cf);
    dir = RequestService__sweep_dir;
    found = false;
    bb = false;
    if(dir == CabinState__up)
    {
        ii = cf;
        while((ii) <= (3))
        {
            ElevatorRequests__is_request_active(ii, &bb);
            if((bb == true) &&
            (found == false))
            {
                RequestService__active_request = ii;
                found = true;
            }
            ii = ii+1;
        }
        if(found == false)
        {
            ii = cf-1;
            while((ii) >= (1))
            {
                ElevatorRequests__is_request_active(ii, &bb);
                if((bb == true) &&
                (found == false))
                {
                    RequestService__active_request = ii;
                    RequestService__sweep_dir = CabinState__down;
                    found = true;
                }
                ii = ii-1;
            }
        }
    }
    else
    {
        ii = cf;
        while((ii) >= (1))
        {
            ElevatorRequests__is_request_active(ii, &bb);
            if((bb == true) &&
            (found == false))
            {
                RequestService__active_request = ii;
                found = true;
            }
            ii = ii-1;
        }
        if(found == false)
        {
            ii = cf+1;
            while((ii) <= (3))
            {
                ElevatorRequests__is_request_active(ii, &bb);
                if((bb == true) &&
                (found == false))
                {
                    RequestService__active_request = ii;
                    RequestService__sweep_dir = CabinState__up;
                    found = true;
                }
                ii = ii+1;
            }
        }
    }
}

void RequestService__start_moving(CabinState__MOVEMENT_DIRECTIONS ddir)
{
    int32_t cf;
    
    CabinState__get_current_floor(&cf);
    CabinState__change_direction(ddir);
    if(ddir == CabinState__up)
    {
        ElevatorPanels__update_panel_display(cf, ElevatorPanels__panel_dir_up);
    }
    else
    {
        ElevatorPanels__update_panel_display(cf, ElevatorPanels__panel_dir_down);
    }
}

void RequestService__move_one_floor(void)
{
    int32_t cf;
    CabinState__CABIN_STATES st;
    
    CabinState__get_current_floor(&cf);
    CabinState__get_movement_state(&st);
    CabinState__move_cabin();
    CabinState__get_current_floor(&cf);
    if(st == CabinState__moving_up)
    {
        if(cf == 3)
        {
            ElevatorPanels__update_panel_display(cf, ElevatorPanels__panel_dir_inactive);
        }
        else
        {
            ElevatorPanels__update_panel_display(cf, ElevatorPanels__panel_dir_up);
        }
    }
    else
    {
        if(cf == 1)
        {
            ElevatorPanels__update_panel_display(cf, ElevatorPanels__panel_dir_inactive);
        }
        else
        {
            ElevatorPanels__update_panel_display(cf, ElevatorPanels__panel_dir_down);
        }
    }
}

void RequestService__stop_cabin(void)
{
    int32_t cf;
    
    CabinState__get_current_floor(&cf);
    CabinState__change_direction(CabinState__stop);
    ElevatorPanels__update_panel_display(cf, ElevatorPanels__panel_dir_inactive);
}

void RequestService__serve_active_request(void)
{
    ElevatorRequests__serve_floor_requests(RequestService__active_request);
    RequestService__active_request = RequestService__NO_REQUEST;
    RequestService__stop_requested = false;
}

void RequestService__add_cabin_weight(int32_t ww)
{
    bool over;
    
    CabinCapacity__add_weight(ww);
    CabinCapacity__is_overweight(&over);
    ElevatorPanels__change_excess_weight(over);
}

void RequestService__remove_cabin_weight(int32_t ww)
{
    bool over;
    
    CabinCapacity__remove_weight(ww);
    CabinCapacity__is_overweight(&over);
    ElevatorPanels__change_excess_weight(over);
}

void RequestService__zero_cabin_weight(void)
{
    CabinCapacity__reset_weight();
    ElevatorPanels__change_excess_weight(false);
}

void RequestService__insert_maintenance_key(void)
{
    ElevatorMaintenance__insert_key();
}

void RequestService__enter_maintenance_mode(void)
{
    ElevatorMaintenance__enter_maintenance();
    ElevatorRequests__cancel_all_requests_for_maintenance();
    RequestService__active_request = RequestService__NO_REQUEST;
    RequestService__stop_requested = false;
}

void RequestService__exit_maintenance_mode(void)
{
    ElevatorMaintenance__remove_key();
    ElevatorPanels__exit_maintenance_display();
}

void RequestService__clear_active_request(void)
{
    bool stopped;
    
    stopped = false;
    RequestService__active_request = RequestService__NO_REQUEST;
    CabinState__is_stopped(&stopped);
    if(stopped == false)
    {
        RequestService__stop_requested = true;
    }
    else
    {
        RequestService__stop_requested = false;
    }
}

void RequestService__stop_at_next_floor(void)
{
    int32_t cf;
    
    CabinState__advance_and_stop();
    CabinState__get_current_floor(&cf);
    ElevatorPanels__update_panel_display(cf, ElevatorPanels__panel_dir_inactive);
    RequestService__stop_requested = false;
}

void RequestService__cancel_internal_hold(int32_t ffloor)
{
    bool was;
    bool stopped;
    
    was = false;
    stopped = false;
    if(RequestService__active_request == ffloor)
    {
        was = true;
    }
    ElevatorRequests__cancel_internal_by_hold(ffloor);
    if(was == true)
    {
        RequestService__active_request = RequestService__NO_REQUEST;
        CabinState__is_stopped(&stopped);
        if(stopped == false)
        {
            RequestService__stop_requested = true;
        }
        else
        {
            RequestService__stop_requested = false;
        }
    }
}

void RequestService__cancel_up_hold(int32_t ffloor)
{
    bool was;
    bool stopped;
    
    was = false;
    stopped = false;
    if(RequestService__active_request == ffloor)
    {
        was = true;
    }
    ElevatorRequests__cancel_up_by_hold(ffloor);
    if(was == true)
    {
        RequestService__active_request = RequestService__NO_REQUEST;
        CabinState__is_stopped(&stopped);
        if(stopped == false)
        {
            RequestService__stop_requested = true;
        }
        else
        {
            RequestService__stop_requested = false;
        }
    }
}

void RequestService__cancel_down_hold(int32_t ffloor)
{
    bool was;
    bool stopped;
    
    was = false;
    stopped = false;
    if(RequestService__active_request == ffloor)
    {
        was = true;
    }
    ElevatorRequests__cancel_down_by_hold(ffloor);
    if(was == true)
    {
        RequestService__active_request = RequestService__NO_REQUEST;
        CabinState__is_stopped(&stopped);
        if(stopped == false)
        {
            RequestService__stop_requested = true;
        }
        else
        {
            RequestService__stop_requested = false;
        }
    }
}

void RequestService__reject_last_internal_hold(int32_t ffloor)
{
    ElevatorRequests__blink_last_internal_request(ffloor);
}

void RequestService__get_active_request(int32_t *res)
{
    (*res) = RequestService__active_request;
}

void RequestService__get_sweep_direction(CabinState__MOVEMENT_DIRECTIONS *res)
{
    (*res) = RequestService__sweep_dir;
}

void RequestService__should_stop_at_next_floor(bool *res)
{
    (*res) = RequestService__stop_requested;
}

void RequestService__advance_control_time(void)
{
    bool pp;
    bool rr;
    bool b1;
    bool b2;
    bool b3;
    bool b4;
    bool b5;
    bool b6;
    bool b7;
    bool b8;
    bool ha;
    bool dr;
    int32_t dt;
    int32_t nt;
    
    pp = false;
    rr = false;
    b1 = false;
    b2 = false;
    b3 = false;
    b4 = false;
    b5 = false;
    b6 = false;
    b7 = false;
    b8 = false;
    ha = false;
    dr = false;
    dt = 0;
    nt = 0;
    ElevatorPanels__is_dir_button_pressed(1, ElevatorContext__button_dir_up, &pp);
    ElevatorRequests__is_up_request_active(1, &rr);
    b1 = (((pp == true) &&(rr == true)) ? true : false);
    ElevatorPanels__is_dir_button_pressed(2, ElevatorContext__button_dir_up, &pp);
    ElevatorRequests__is_up_request_active(2, &rr);
    b2 = (((pp == true) &&(rr == true)) ? true : false);
    ElevatorPanels__is_dir_button_pressed(2, ElevatorContext__button_dir_down, &pp);
    ElevatorRequests__is_down_request_active(2, &rr);
    b3 = (((pp == true) &&(rr == true)) ? true : false);
    ElevatorPanels__is_dir_button_pressed(3, ElevatorContext__button_dir_down, &pp);
    ElevatorRequests__is_down_request_active(3, &rr);
    b4 = (((pp == true) &&(rr == true)) ? true : false);
    ElevatorPanels__is_floor_button_pressed(1, &pp);
    ElevatorRequests__is_internal_request_active(1, &rr);
    b5 = (((pp == true) &&(rr == true)) ? true : false);
    ElevatorPanels__is_floor_button_pressed(2, &pp);
    ElevatorRequests__is_internal_request_active(2, &rr);
    b6 = (((pp == true) &&(rr == true)) ? true : false);
    ElevatorPanels__is_floor_button_pressed(3, &pp);
    ElevatorRequests__is_internal_request_active(3, &rr);
    b7 = (((pp == true) &&(rr == true)) ? true : false);
    CabinDoor__is_door_open(&b8);
    ElevatorTimers__tick(b1, b2, b3, b4, b5, b6, b7, b8);
    ElevatorPanels__has_pending_floor_blink_on(&ha);
    CabinDoor__is_door_open(&dr);
    ElevatorTimers__get_door_open_timer(&dt);
    nt = dt+1;
    if((((ha == true) &&
            (dr == true)) &&
        ((dt) < (120))) &&
    ((nt) >= (120)))
    {
        ElevatorPanels__step_floor_blink_on_and_show_broken();
    }
    else if(ha == true)
    {
        ElevatorPanels__step_floor_blink_on();
    }
    else if(((dr == true) &&
        ((dt) < (120))) &&
    ((nt) >= (120)))
    {
        ElevatorPanels__show_panel_broken();
    }
}

void RequestService__release_and_reset_buttons(void)
{
    ElevatorPanels__release_floor_and_dir_buttons();
    ElevatorTimers__reset_all_button_timers();
}

void RequestService__enter_maintenance_and_reset(void)
{
    ElevatorMaintenance__enter_maintenance();
    ElevatorRequests__cancel_all_requests_for_maintenance();
    RequestService__active_request = RequestService__NO_REQUEST;
    RequestService__stop_requested = false;
    ElevatorTimers__reset_all_button_timers();
}

void RequestService__release_internal_and_reset(int32_t ffloor)
{
    ElevatorPanels__release_floor_button(ffloor);
    ElevatorTimers__reset_button_floor_timer(ffloor);
}

void RequestService__release_up_and_reset(int32_t ffloor)
{
    ElevatorPanels__release_dir_button(ffloor, ElevatorContext__button_dir_up);
    ElevatorTimers__reset_button_dir_timer(ffloor, ElevatorContext__button_dir_up);
}

void RequestService__release_down_and_reset(int32_t ffloor)
{
    ElevatorPanels__release_dir_button(ffloor, ElevatorContext__button_dir_down);
    ElevatorTimers__reset_button_dir_timer(ffloor, ElevatorContext__button_dir_down);
}

void RequestService__cancel_internal_and_reset(int32_t ffloor)
{
    bool was;
    bool stopped;
    
    was = false;
    stopped = false;
    if(RequestService__active_request == ffloor)
    {
        was = true;
    }
    ElevatorRequests__cancel_internal_by_hold(ffloor);
    if(was == true)
    {
        RequestService__active_request = RequestService__NO_REQUEST;
        CabinState__is_stopped(&stopped);
        if(stopped == false)
        {
            RequestService__stop_requested = true;
        }
        else
        {
            RequestService__stop_requested = false;
        }
    }
    ElevatorTimers__reset_button_floor_timer(ffloor);
}

void RequestService__reject_internal_and_reset(int32_t ffloor)
{
    ElevatorRequests__blink_last_internal_request(ffloor);
    ElevatorTimers__reset_button_floor_timer(ffloor);
}

void RequestService__cancel_up_and_reset(int32_t ffloor)
{
    bool was;
    bool stopped;
    
    was = false;
    stopped = false;
    if(RequestService__active_request == ffloor)
    {
        was = true;
    }
    ElevatorRequests__cancel_up_by_hold(ffloor);
    if(was == true)
    {
        RequestService__active_request = RequestService__NO_REQUEST;
        CabinState__is_stopped(&stopped);
        if(stopped == false)
        {
            RequestService__stop_requested = true;
        }
        else
        {
            RequestService__stop_requested = false;
        }
    }
    ElevatorTimers__reset_button_dir_timer(ffloor, ElevatorContext__button_dir_up);
}

void RequestService__cancel_down_and_reset(int32_t ffloor)
{
    bool was;
    bool stopped;
    
    was = false;
    stopped = false;
    if(RequestService__active_request == ffloor)
    {
        was = true;
    }
    ElevatorRequests__cancel_down_by_hold(ffloor);
    if(was == true)
    {
        RequestService__active_request = RequestService__NO_REQUEST;
        CabinState__is_stopped(&stopped);
        if(stopped == false)
        {
            RequestService__stop_requested = true;
        }
        else
        {
            RequestService__stop_requested = false;
        }
    }
    ElevatorTimers__reset_button_dir_timer(ffloor, ElevatorContext__button_dir_down);
}

void RequestService__close_door_auto_and_refresh(void)
{
    int32_t cf;
    CabinState__CABIN_STATES st;
    ElevatorPanels__PANEL_DIR_STATES pd;
    
    CabinDoor__close_automatically();
    ElevatorTimers__reset_open_door_timer_and_clear_broken();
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

void RequestService__open_door_immediate_and_clear(void)
{
    int32_t cf;
    CabinState__CABIN_STATES st;
    ElevatorPanels__PANEL_DIR_STATES pd;
    
    CabinDoor__open_immediately();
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
    ElevatorPanels__clear_door_led_and_display(ElevatorPanels__button_door_open, cf, pd);
}

void RequestService__close_door_immediate_and_clear(void)
{
    int32_t cf;
    CabinState__CABIN_STATES st;
    ElevatorPanels__PANEL_DIR_STATES pd;
    
    CabinDoor__close_immediately();
    ElevatorTimers__reset_open_door_timer_and_clear_broken();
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
    ElevatorPanels__clear_door_led_and_display(ElevatorPanels__button_door_close, cf, pd);
}

