/* WARNING if type checker is not performed, translation could contain errors ! */

#include "CabinState.h"

/* Clause SEES */
#include "ElevatorContext.h"

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */

/* Array and record constants */
/* Clause CONCRETE_VARIABLES */

static int32_t CabinState__curr_floor_c;
static CabinState__CABIN_STATES CabinState__curr_state_c;
static int32_t CabinState__history_arr[6];
static int32_t CabinState__history_size;
/* Clause LOCAL_OPERATIONS */

static void CabinState__append_floor_history(int32_t nfl);
/* Clause INITIALISATION */
void CabinState__INITIALISATION(void)
{
    
    unsigned int i = 0;
    CabinState__curr_floor_c = ElevatorContext__MIN_FLOOR;
    CabinState__curr_state_c = CabinState__rest;
    for(i = 0; i <= 5;i++)
    {
        CabinState__history_arr[i] = ElevatorContext__MIN_FLOOR;
    }
    CabinState__history_size = 1;
}

/* Clause OPERATIONS */

void CabinState__append_floor_history(int32_t nfl)
{
    if((CabinState__history_size) < (5))
    {
        CabinState__history_size = CabinState__history_size+1;
        CabinState__history_arr[CabinState__history_size] = nfl;
    }
    else
    {
        {
            int32_t t2;
            int32_t t3;
            int32_t t4;
            int32_t t5;
            
            t2 = CabinState__history_arr[2];
            t3 = CabinState__history_arr[3];
            t4 = CabinState__history_arr[4];
            t5 = CabinState__history_arr[5];
            CabinState__history_arr[1] = t2;
            CabinState__history_arr[2] = t3;
            CabinState__history_arr[3] = t4;
            CabinState__history_arr[4] = t5;
            CabinState__history_arr[5] = nfl;
        }
    }
}

void CabinState__change_direction(CabinState__MOVEMENT_DIRECTIONS direction)
{
    if((direction == CabinState__up) &&
    ((CabinState__curr_floor_c) < (ElevatorContext__MAX_FLOOR)))
    {
        CabinState__curr_state_c = CabinState__moving_up;
    }
    else if((direction == CabinState__down) &&
    ((CabinState__curr_floor_c) > (ElevatorContext__MIN_FLOOR)))
    {
        CabinState__curr_state_c = CabinState__moving_down;
    }
    else
    {
        CabinState__curr_state_c = CabinState__rest;
    }
}

void CabinState__move_cabin(void)
{
    if((CabinState__curr_state_c == CabinState__moving_up) &&
    ((CabinState__curr_floor_c) < (ElevatorContext__MAX_FLOOR)))
    {
        CabinState__curr_floor_c = CabinState__curr_floor_c+1;
        if(CabinState__curr_floor_c == ElevatorContext__MAX_FLOOR)
        {
            CabinState__curr_state_c = CabinState__rest;
        }
        CabinState__append_floor_history(CabinState__curr_floor_c);
    }
    else if((CabinState__curr_state_c == CabinState__moving_down) &&
    ((CabinState__curr_floor_c) > (ElevatorContext__MIN_FLOOR)))
    {
        CabinState__curr_floor_c = CabinState__curr_floor_c-1;
        if(CabinState__curr_floor_c == ElevatorContext__MIN_FLOOR)
        {
            CabinState__curr_state_c = CabinState__rest;
        }
        CabinState__append_floor_history(CabinState__curr_floor_c);
    }
}

void CabinState__advance_and_stop(void)
{
    if(CabinState__curr_state_c == CabinState__moving_up)
    {
        CabinState__curr_floor_c = CabinState__curr_floor_c+1;
        CabinState__curr_state_c = CabinState__rest;
        CabinState__append_floor_history(CabinState__curr_floor_c);
    }
    else
    {
        CabinState__curr_floor_c = CabinState__curr_floor_c-1;
        CabinState__curr_state_c = CabinState__rest;
        CabinState__append_floor_history(CabinState__curr_floor_c);
    }
}

void CabinState__get_current_floor(int32_t *res)
{
    (*res) = CabinState__curr_floor_c;
}

void CabinState__get_movement_state(CabinState__CABIN_STATES *res)
{
    (*res) = CabinState__curr_state_c;
}

void CabinState__get_direction(CabinState__MOVEMENT_DIRECTIONS *res)
{
    if(CabinState__curr_state_c == CabinState__moving_up)
    {
        (*res) = CabinState__up;
    }
    else if(CabinState__curr_state_c == CabinState__moving_down)
    {
        (*res) = CabinState__down;
    }
    else
    {
        (*res) = CabinState__stop;
    }
}

void CabinState__is_moving(bool *res)
{
    if((CabinState__curr_state_c) != (CabinState__rest))
    {
        (*res) = true;
    }
    else
    {
        (*res) = false;
    }
}

void CabinState__is_stopped(bool *res)
{
    if(CabinState__curr_state_c == CabinState__rest)
    {
        (*res) = true;
    }
    else
    {
        (*res) = false;
    }
}

void CabinState__get_history_size(int32_t *res)
{
    (*res) = CabinState__history_size;
}

void CabinState__get_last_visited_floor(int32_t *res)
{
    (*res) = CabinState__history_arr[CabinState__history_size];
}

void CabinState__get_first_visited_floor(int32_t *res)
{
    (*res) = CabinState__history_arr[1];
}

