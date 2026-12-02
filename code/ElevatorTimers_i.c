/* WARNING if type checker is not performed, translation could contain errors ! */

#include "ElevatorTimers.h"

/* Clause SEES */
#include "ElevatorContext.h"
#include "CabinDoor.h"
#include "ElevatorMaintenance.h"
#include "ElevatorRequests.h"

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */

#define ElevatorTimers__BUTTON_HOLD_LIMIT 3
#define ElevatorTimers__DOOR_OPEN_LIMIT 120
/* Array and record constants */
/* Clause CONCRETE_VARIABLES */

static int32_t ElevatorTimers__dir_up_timer_arr[ElevatorContext__MAX_FLOOR+1];
static int32_t ElevatorTimers__dir_down_timer_arr[ElevatorContext__MAX_FLOOR+1];
static int32_t ElevatorTimers__floor_timer_arr[ElevatorContext__MAX_FLOOR+1];
static int32_t ElevatorTimers__door_open_timer_c;
static bool ElevatorTimers__cabin_broken_c;
/* Clause INITIALISATION */
void ElevatorTimers__INITIALISATION(void)
{
    
    unsigned int i = 0;
    for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
    {
        ElevatorTimers__dir_up_timer_arr[i] = 0;
    }
    for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
    {
        ElevatorTimers__dir_down_timer_arr[i] = 0;
    }
    for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
    {
        ElevatorTimers__floor_timer_arr[i] = 0;
    }
    ElevatorTimers__door_open_timer_c = 0;
    ElevatorTimers__cabin_broken_c = false;
}

/* Clause OPERATIONS */

void ElevatorTimers__increase_button_dir_timer(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir)
{
    {
        int32_t cur;
        
        if(ddir == ElevatorContext__button_dir_up)
        {
            cur = ElevatorTimers__dir_up_timer_arr[ffloor];
            ElevatorTimers__dir_up_timer_arr[ffloor] = cur+1;
        }
        else
        {
            cur = ElevatorTimers__dir_down_timer_arr[ffloor];
            ElevatorTimers__dir_down_timer_arr[ffloor] = cur+1;
        }
    }
}

void ElevatorTimers__increase_button_floor_timer(int32_t ffloor)
{
    {
        int32_t cur;
        
        cur = ElevatorTimers__floor_timer_arr[ffloor];
        ElevatorTimers__floor_timer_arr[ffloor] = cur+1;
    }
}

void ElevatorTimers__reset_button_dir_timer(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir)
{
    if(ddir == ElevatorContext__button_dir_up)
    {
        ElevatorTimers__dir_up_timer_arr[ffloor] = 0;
    }
    else
    {
        ElevatorTimers__dir_down_timer_arr[ffloor] = 0;
    }
}

void ElevatorTimers__reset_button_floor_timer(int32_t ffloor)
{
    ElevatorTimers__floor_timer_arr[ffloor] = 0;
}

void ElevatorTimers__reset_all_button_timers(void)
{
    {
        int32_t ii;
        
        ii = ElevatorContext__MIN_FLOOR;
        while((ii) <= (ElevatorContext__MAX_FLOOR))
        {
            ElevatorTimers__dir_up_timer_arr[ii] = 0;
            ElevatorTimers__dir_down_timer_arr[ii] = 0;
            ElevatorTimers__floor_timer_arr[ii] = 0;
            ii = ii+1;
        }
    }
}

void ElevatorTimers__reset_open_door_timer_and_clear_broken(void)
{
    ElevatorTimers__door_open_timer_c = 0;
    ElevatorTimers__cabin_broken_c = false;
}

void ElevatorTimers__tick(void)
{
    {
        int32_t ii;
        bool b_press;
        bool b_req;
        int32_t tval;
        bool d_open;
        
        ii = ElevatorContext__MIN_FLOOR;
        while((ii) < (ElevatorContext__MAX_FLOOR))
        {
            ElevatorPanels__is_dir_button_pressed(ii, ElevatorContext__button_dir_up, &b_press);
            ElevatorRequests__is_up_requested(ii, &b_req);
            tval = ElevatorTimers__dir_up_timer_arr[ii];
            if(((b_press == true) &&
                (b_req == true)) &&
            ((tval) < (ElevatorTimers__BUTTON_HOLD_LIMIT)))
            {
                ElevatorTimers__dir_up_timer_arr[ii] = tval+1;
            }
            ii = ii+1;
        }
        ii = ElevatorContext__MIN_FLOOR+1;
        while((ii) <= (ElevatorContext__MAX_FLOOR))
        {
            ElevatorPanels__is_dir_button_pressed(ii, ElevatorContext__button_dir_down, &b_press);
            ElevatorRequests__is_down_requested(ii, &b_req);
            tval = ElevatorTimers__dir_down_timer_arr[ii];
            if(((b_press == true) &&
                (b_req == true)) &&
            ((tval) < (ElevatorTimers__BUTTON_HOLD_LIMIT)))
            {
                ElevatorTimers__dir_down_timer_arr[ii] = tval+1;
            }
            ii = ii+1;
        }
        ii = ElevatorContext__MIN_FLOOR;
        while((ii) <= (ElevatorContext__MAX_FLOOR))
        {
            ElevatorPanels__is_floor_button_pressed(ii, &b_press);
            ElevatorRequests__is_internal_requested(ii, &b_req);
            tval = ElevatorTimers__floor_timer_arr[ii];
            if(((b_press == true) &&
                (b_req == true)) &&
            ((tval) < (ElevatorTimers__BUTTON_HOLD_LIMIT)))
            {
                ElevatorTimers__floor_timer_arr[ii] = tval+1;
            }
            ii = ii+1;
        }
        CabinDoor__is_door_open(&d_open);
        if((d_open == true) &&
        ((ElevatorTimers__door_open_timer_c) < (ElevatorTimers__DOOR_OPEN_LIMIT)))
        {
            ElevatorTimers__door_open_timer_c = ElevatorTimers__door_open_timer_c+1;
            if((ElevatorTimers__door_open_timer_c) >= (ElevatorTimers__DOOR_OPEN_LIMIT))
            {
                ElevatorTimers__cabin_broken_c = true;
            }
        }
    }
}

void ElevatorTimers__set_cabin_broken(void)
{
    ElevatorTimers__cabin_broken_c = true;
}

void ElevatorTimers__unset_cabin_broken(void)
{
    ElevatorTimers__cabin_broken_c = false;
}

void ElevatorTimers__get_button_dir_timer(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir, int32_t *res)
{
    if(ddir == ElevatorContext__button_dir_up)
    {
        (*res) = ElevatorTimers__dir_up_timer_arr[ffloor];
    }
    else
    {
        (*res) = ElevatorTimers__dir_down_timer_arr[ffloor];
    }
}

void ElevatorTimers__get_button_floor_timer(int32_t ffloor, int32_t *res)
{
    (*res) = ElevatorTimers__floor_timer_arr[ffloor];
}

void ElevatorTimers__get_door_open_timer(int32_t *res)
{
    (*res) = ElevatorTimers__door_open_timer_c;
}

void ElevatorTimers__is_cabin_broken(bool *res)
{
    (*res) = ElevatorTimers__cabin_broken_c;
}

