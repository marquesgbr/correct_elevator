/* WARNING if type checker is not performed, translation could contain errors ! */

#include "RequestService.h"

/* Clause SEES */
#include "ElevatorContext.h"
#include "CabinDoor.h"

/* Clause IMPORTS */
#include "CabinState.h"
#include "ElevatorRequests.h"
#include "CabinCapacity.h"
#include "ElevatorMaintenance.h"

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */

#define RequestService__NO_REQUEST 0
/* Array and record constants */
/* Clause CONCRETE_VARIABLES */

static int32_t RequestService__curr_active_request_c;
static CabinState__MOVEMENT_DIRECTIONS RequestService__sweep_direction_c;
static bool RequestService__stop_at_next_floor_requested_c;
/* Clause INITIALISATION */
void RequestService__INITIALISATION(void)
{
    
    CabinCapacity__INITIALISATION();
    CabinState__INITIALISATION();
    ElevatorRequests__INITIALISATION();
    ElevatorMaintenance__INITIALISATION();
    RequestService__sweep_direction_c = CabinState__up;
    RequestService__curr_active_request_c = RequestService__NO_REQUEST;
    RequestService__stop_at_next_floor_requested_c = false;
}

/* Clause OPERATIONS */

void RequestService__select_next_request(void)
{
    {
        int32_t cf;
        int32_t ii;
        int32_t up_target;
        int32_t dn_target;
        bool has_r;
        
        CabinState__get_current_floor(&cf);
        up_target = RequestService__NO_REQUEST;
        ii = cf;
        while(((ii) <= (ElevatorContext__MAX_FLOOR)) &&
        (up_target == RequestService__NO_REQUEST))
        {
            ElevatorRequests__has_request_at_floor(ii, &has_r);
            if(has_r == true)
            {
                up_target = ii;
            }
            ii = ii+1;
        }
        dn_target = RequestService__NO_REQUEST;
        ii = cf;
        while(((ii) >= (ElevatorContext__MIN_FLOOR)) &&
        (dn_target == RequestService__NO_REQUEST))
        {
            ElevatorRequests__has_request_at_floor(ii, &has_r);
            if(has_r == true)
            {
                dn_target = ii;
            }
            ii = ii-1;
        }
        if(RequestService__sweep_direction_c == CabinState__up)
        {
            if((up_target) != (RequestService__NO_REQUEST))
            {
                RequestService__curr_active_request_c = up_target;
            }
            else if((dn_target) != (RequestService__NO_REQUEST))
            {
                RequestService__curr_active_request_c = dn_target;
                RequestService__sweep_direction_c = CabinState__down;
            }
        }
        else
        {
            if((dn_target) != (RequestService__NO_REQUEST))
            {
                RequestService__curr_active_request_c = dn_target;
            }
            else if((up_target) != (RequestService__NO_REQUEST))
            {
                RequestService__curr_active_request_c = up_target;
                RequestService__sweep_direction_c = CabinState__up;
            }
        }
    }
}

void RequestService__start_moving(CabinState__MOVEMENT_DIRECTIONS ddir)
{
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
}

void RequestService__move_one_floor(void)
{
    {
        CabinState__CABIN_STATES st;
        int32_t cf;
        int32_t next_fl;
        
        CabinState__get_movement_state(&st);
        CabinState__get_current_floor(&cf);
        CabinState__move_cabin();
        if(st == CabinState__moving_up)
        {
            next_fl = cf+1;
            if(next_fl == ElevatorContext__MAX_FLOOR)
            {
                ElevatorPanels__update_panel_display(next_fl, ElevatorPanels__panel_dir_inactive);
            }
            else
            {
                ElevatorPanels__update_panel_display(next_fl, ElevatorPanels__panel_dir_up);
            }
        }
        else
        {
            next_fl = cf-1;
            if(next_fl == ElevatorContext__MIN_FLOOR)
            {
                ElevatorPanels__update_panel_display(next_fl, ElevatorPanels__panel_dir_inactive);
            }
            else
            {
                ElevatorPanels__update_panel_display(next_fl, ElevatorPanels__panel_dir_down);
            }
        }
    }
}

void RequestService__stop_cabin(void)
{
    {
        int32_t cf;
        
        CabinState__get_current_floor(&cf);
        CabinState__change_direction(CabinState__stop);
        ElevatorPanels__update_panel_display(cf, ElevatorPanels__panel_dir_inactive);
    }
}

void RequestService__serve_active_request(void)
{
    ElevatorRequests__serve_floor_requests(RequestService__curr_active_request_c);
    RequestService__curr_active_request_c = RequestService__NO_REQUEST;
    RequestService__stop_at_next_floor_requested_c = false;
}

void RequestService__add_cabin_weight(int32_t ww)
{
    {
        bool ov;
        
        CabinCapacity__add_weight(ww);
        CabinCapacity__is_overweight(&ov);
        ElevatorPanels__change_excess_weight(ov);
    }
}

void RequestService__remove_cabin_weight(int32_t ww)
{
    {
        bool ov;
        
        CabinCapacity__remove_weight(ww);
        CabinCapacity__is_overweight(&ov);
        ElevatorPanels__change_excess_weight(ov);
    }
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
    RequestService__curr_active_request_c = RequestService__NO_REQUEST;
    RequestService__stop_at_next_floor_requested_c = false;
}

void RequestService__exit_maintenance_mode(void)
{
    ElevatorMaintenance__remove_key();
    ElevatorPanels__exit_maintenance_display();
}

void RequestService__clear_active_request(void)
{
    {
        CabinState__CABIN_STATES st;
        
        CabinState__get_movement_state(&st);
        RequestService__curr_active_request_c = RequestService__NO_REQUEST;
        if((st) != (CabinState__rest))
        {
            RequestService__stop_at_next_floor_requested_c = true;
        }
        else
        {
            RequestService__stop_at_next_floor_requested_c = false;
        }
    }
}

void RequestService__stop_at_next_floor(void)
{
    {
        CabinState__CABIN_STATES st;
        int32_t cf;
        int32_t next_fl;
        
        CabinState__get_movement_state(&st);
        CabinState__get_current_floor(&cf);
        CabinState__advance_and_stop();
        if(st == CabinState__moving_up)
        {
            next_fl = cf+1;
            ElevatorPanels__update_panel_display(next_fl, ElevatorPanels__panel_dir_inactive);
        }
        else
        {
            next_fl = cf-1;
            ElevatorPanels__update_panel_display(next_fl, ElevatorPanels__panel_dir_inactive);
        }
        RequestService__stop_at_next_floor_requested_c = false;
    }
}

void RequestService__cancel_internal_hold(int32_t ffloor)
{
    {
        CabinState__CABIN_STATES st;
        
        CabinState__get_movement_state(&st);
        if(RequestService__curr_active_request_c == ffloor)
        {
            RequestService__curr_active_request_c = RequestService__NO_REQUEST;
            if((st) != (CabinState__rest))
            {
                RequestService__stop_at_next_floor_requested_c = true;
            }
            else
            {
                RequestService__stop_at_next_floor_requested_c = false;
            }
        }
        ElevatorRequests__cancel_internal_by_hold(ffloor);
    }
}

void RequestService__cancel_up_hold(int32_t ffloor)
{
    {
        CabinState__CABIN_STATES st;
        
        CabinState__get_movement_state(&st);
        if(RequestService__curr_active_request_c == ffloor)
        {
            RequestService__curr_active_request_c = RequestService__NO_REQUEST;
            if((st) != (CabinState__rest))
            {
                RequestService__stop_at_next_floor_requested_c = true;
            }
            else
            {
                RequestService__stop_at_next_floor_requested_c = false;
            }
        }
        ElevatorRequests__cancel_up_by_hold(ffloor);
    }
}

void RequestService__cancel_down_hold(int32_t ffloor)
{
    {
        CabinState__CABIN_STATES st;
        
        CabinState__get_movement_state(&st);
        if(RequestService__curr_active_request_c == ffloor)
        {
            RequestService__curr_active_request_c = RequestService__NO_REQUEST;
            if((st) != (CabinState__rest))
            {
                RequestService__stop_at_next_floor_requested_c = true;
            }
            else
            {
                RequestService__stop_at_next_floor_requested_c = false;
            }
        }
        ElevatorRequests__cancel_down_by_hold(ffloor);
    }
}

void RequestService__reject_last_internal_hold(int32_t ffloor)
{
    ElevatorRequests__blink_last_internal_request(ffloor);
}

void RequestService__get_active_request(int32_t *res)
{
    (*res) = RequestService__curr_active_request_c;
}

void RequestService__get_sweep_direction(CabinState__MOVEMENT_DIRECTIONS *res)
{
    (*res) = RequestService__sweep_direction_c;
}

void RequestService__should_stop_at_next_floor(bool *res)
{
    (*res) = RequestService__stop_at_next_floor_requested_c;
}

