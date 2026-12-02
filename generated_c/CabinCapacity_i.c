/* WARNING if type checker is not performed, translation could contain errors ! */

#include "CabinCapacity.h"

/* Clause SEES */
#include "ElevatorContext.h"

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */

/* Array and record constants */
/* Clause CONCRETE_VARIABLES */

static int32_t CabinCapacity__curr_weight;
static bool CabinCapacity__exceeds_capacity;
/* Clause INITIALISATION */
void CabinCapacity__INITIALISATION(void)
{
    
    CabinCapacity__curr_weight = 0;
    CabinCapacity__exceeds_capacity = false;
}

/* Clause OPERATIONS */

void CabinCapacity__add_weight(int32_t ww)
{
    CabinCapacity__curr_weight = CabinCapacity__curr_weight+ww;
    CabinCapacity__exceeds_capacity = (((CabinCapacity__curr_weight) > (ElevatorContext__MAX_CAPACITY)) ? true : false);
}

void CabinCapacity__remove_weight(int32_t ww)
{
    CabinCapacity__curr_weight = CabinCapacity__curr_weight-ww;
    CabinCapacity__exceeds_capacity = (((CabinCapacity__curr_weight) > (ElevatorContext__MAX_CAPACITY)) ? true : false);
}

void CabinCapacity__reset_weight(void)
{
    CabinCapacity__curr_weight = 0;
    CabinCapacity__exceeds_capacity = false;
}

void CabinCapacity__is_overweight(bool *res)
{
    (*res) = CabinCapacity__exceeds_capacity;
}

void CabinCapacity__can_move(bool *res)
{
    (*res) = ((!(CabinCapacity__exceeds_capacity == true)) ? true : false);
}

