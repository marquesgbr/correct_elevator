/* WARNING if type checker is not performed, translation could contain errors ! */

#include "CabinDoor.h"

/* Clause SEES */
#include "CabinState.h"

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */

/* Array and record constants */
/* Clause CONCRETE_VARIABLES */

static CabinDoor__DOOR_STATES CabinDoor__door_state;
/* Clause INITIALISATION */
void CabinDoor__INITIALISATION(void)
{
    
    CabinDoor__door_state = CabinDoor__door_open;
}

/* Clause OPERATIONS */

void CabinDoor__open_automatically(void)
{
    bool stopped;
    
    CabinState__is_stopped(&stopped);
    if((stopped == true) &&
    (CabinDoor__door_state == CabinDoor__door_closed))
    {
        CabinDoor__door_state = CabinDoor__door_open;
    }
}

void CabinDoor__close_automatically(void)
{
    if(CabinDoor__door_state == CabinDoor__door_open)
    {
        CabinDoor__door_state = CabinDoor__door_closed;
    }
}

void CabinDoor__open_immediately(void)
{
    bool stopped;
    
    CabinState__is_stopped(&stopped);
    if((stopped == true) &&
    (CabinDoor__door_state == CabinDoor__door_closed))
    {
        CabinDoor__door_state = CabinDoor__door_open;
    }
}

void CabinDoor__close_immediately(void)
{
    bool stopped;
    
    CabinState__is_stopped(&stopped);
    if((stopped == true) &&
    (CabinDoor__door_state == CabinDoor__door_open))
    {
        CabinDoor__door_state = CabinDoor__door_closed;
    }
}

void CabinDoor__get_door_state(CabinDoor__DOOR_STATES *res)
{
    (*res) = CabinDoor__door_state;
}

void CabinDoor__is_door_open(bool *res)
{
    (*res) = ((CabinDoor__door_state == CabinDoor__door_open) ? true : false);
}

void CabinDoor__is_door_closed(bool *res)
{
    (*res) = ((CabinDoor__door_state == CabinDoor__door_closed) ? true : false);
}

