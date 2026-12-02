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
/* Clause INITIALISATION */
void CabinState__INITIALISATION(void)
{
    
    CabinState__curr_floor_c = ElevatorContext__MIN_FLOOR;
    CabinState__curr_state_c = CabinState__rest;
}

/* Clause OPERATIONS */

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
    }
    else if((CabinState__curr_state_c == CabinState__moving_down) &&
    ((CabinState__curr_floor_c) > (ElevatorContext__MIN_FLOOR)))
    {
        CabinState__curr_floor_c = CabinState__curr_floor_c-1;
        if(CabinState__curr_floor_c == ElevatorContext__MIN_FLOOR)
        {
            CabinState__curr_state_c = CabinState__rest;
        }
    }
}

void CabinState__advance_and_stop(void)
{
    if(CabinState__curr_state_c == CabinState__moving_up)
    {
        CabinState__curr_floor_c = CabinState__curr_floor_c+1;
        CabinState__curr_state_c = CabinState__rest;
    }
    else
    {
        CabinState__curr_floor_c = CabinState__curr_floor_c-1;
        CabinState__curr_state_c = CabinState__rest;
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

