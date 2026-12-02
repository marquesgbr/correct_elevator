/* WARNING if type checker is not performed, translation could contain errors ! */

#include "CabinCapacity.h"

/* Clause SEES */
#include "ElevatorContext.h"

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */

/* Array and record constants */
/* Clause CONCRETE_VARIABLES */

static int32_t CabinCapacity__curr_weight_c;
static bool CabinCapacity__exceeds_capacity_c;
/* Clause INITIALISATION */
void CabinCapacity__INITIALISATION(void)
{
    
    CabinCapacity__curr_weight_c = 0;
    CabinCapacity__exceeds_capacity_c = false;
}

/* Clause OPERATIONS */

void CabinCapacity__add_weight(int32_t ww)
{
    CabinCapacity__curr_weight_c = CabinCapacity__curr_weight_c+ww;
    if((CabinCapacity__curr_weight_c) > (ElevatorContext__MAX_CAPACITY))
    {
        CabinCapacity__exceeds_capacity_c = true;
    }
    else
    {
        CabinCapacity__exceeds_capacity_c = false;
    }
}

void CabinCapacity__remove_weight(int32_t ww)
{
    CabinCapacity__curr_weight_c = CabinCapacity__curr_weight_c-ww;
    if((CabinCapacity__curr_weight_c) > (ElevatorContext__MAX_CAPACITY))
    {
        CabinCapacity__exceeds_capacity_c = true;
    }
    else
    {
        CabinCapacity__exceeds_capacity_c = false;
    }
}

void CabinCapacity__reset_weight(void)
{
    CabinCapacity__curr_weight_c = 0;
    CabinCapacity__exceeds_capacity_c = false;
}

void CabinCapacity__is_overweight(bool *res)
{
    (*res) = CabinCapacity__exceeds_capacity_c;
}

void CabinCapacity__can_move(bool *res)
{
    if(CabinCapacity__exceeds_capacity_c == true)
    {
        (*res) = false;
    }
    else
    {
        (*res) = true;
    }
}

