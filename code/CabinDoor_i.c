/* WARNING if type checker is not performed, translation could contain errors ! */

#include "CabinDoor.h"

/* Clause SEES */
#include "CabinState.h"

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */

/* Array and record constants */
/* Clause CONCRETE_VARIABLES */

static CabinDoor__DOOR_STATES CabinDoor__door_state_c;
/* Clause INITIALISATION */
void CabinDoor__INITIALISATION(void)
{
    
    CabinDoor__door_state_c = CabinDoor__door_open;
}

/* Clause OPERATIONS */

void CabinDoor__open_automatically(void)
{
    CabinDoor__door_state_c = CabinDoor__door_open;
}

void CabinDoor__close_automatically(void)
{
    CabinDoor__door_state_c = CabinDoor__door_closed;
}

void CabinDoor__open_immediately(void)
{
    CabinDoor__door_state_c = CabinDoor__door_open;
}

void CabinDoor__close_immediately(void)
{
    CabinDoor__door_state_c = CabinDoor__door_closed;
}

void CabinDoor__get_door_state(CabinDoor__DOOR_STATES *res)
{
    (*res) = CabinDoor__door_state_c;
}

void CabinDoor__is_door_open(bool *res)
{
    if(CabinDoor__door_state_c == CabinDoor__door_open)
    {
        (*res) = true;
    }
    else
    {
        (*res) = false;
    }
}

void CabinDoor__is_door_closed(bool *res)
{
    if(CabinDoor__door_state_c == CabinDoor__door_closed)
    {
        (*res) = true;
    }
    else
    {
        (*res) = false;
    }
}

