/* WARNING if type checker is not performed, translation could contain errors ! */

#include "ElevatorTimers.h"

/* Clause SEES */
#include "ElevatorContext.h"
#include "ElevatorMaintenance.h"

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */

#define ElevatorTimers__BUTTON_HOLD_LIMIT 3
#define ElevatorTimers__DOOR_OPEN_LIMIT 120
/* Array and record constants */
/* Clause CONCRETE_VARIABLES */

static int32_t ElevatorTimers__up_timer[3];
static int32_t ElevatorTimers__down_timer[4];
static int32_t ElevatorTimers__floor_timer[4];
static int32_t ElevatorTimers__door_open_timer;
static bool ElevatorTimers__cabin_broken;
/* Clause INITIALISATION */
void ElevatorTimers__INITIALISATION(void)
{
    
    ElevatorTimers__up_timer[0] = 0;
    ElevatorTimers__up_timer[1] = 0;
    ElevatorTimers__up_timer[2] = 0;
    ElevatorTimers__down_timer[0] = 0;
    ElevatorTimers__down_timer[1] = 0;
    ElevatorTimers__down_timer[2] = 0;
    ElevatorTimers__down_timer[3] = 0;
    ElevatorTimers__floor_timer[0] = 0;
    ElevatorTimers__floor_timer[1] = 0;
    ElevatorTimers__floor_timer[2] = 0;
    ElevatorTimers__floor_timer[3] = 0;
    ElevatorTimers__door_open_timer = 0;
    ElevatorTimers__cabin_broken = false;
}

/* Clause OPERATIONS */

void ElevatorTimers__increase_button_dir_timer(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir)
{
    if(ddir == ElevatorContext__button_dir_up)
    {
        ElevatorTimers__up_timer[ffloor] = ElevatorTimers__up_timer[ffloor]+1;
    }
    else
    {
        ElevatorTimers__down_timer[ffloor] = ElevatorTimers__down_timer[ffloor]+1;
    }
}

void ElevatorTimers__increase_button_floor_timer(int32_t ffloor)
{
    ElevatorTimers__floor_timer[ffloor] = ElevatorTimers__floor_timer[ffloor]+1;
}

void ElevatorTimers__reset_button_dir_timer(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir)
{
    if(ddir == ElevatorContext__button_dir_up)
    {
        ElevatorTimers__up_timer[ffloor] = 0;
    }
    else
    {
        ElevatorTimers__down_timer[ffloor] = 0;
    }
}

void ElevatorTimers__reset_button_floor_timer(int32_t ffloor)
{
    ElevatorTimers__floor_timer[ffloor] = 0;
}

void ElevatorTimers__reset_all_button_timers(void)
{
    int32_t ii;
    
    ii = 1;
    while((ii) <= (2))
    {
        ElevatorTimers__up_timer[ii] = 0;
        ii = ii+1;
    }
    ii = 2;
    while((ii) <= (3))
    {
        ElevatorTimers__down_timer[ii] = 0;
        ii = ii+1;
    }
    ii = 1;
    while((ii) <= (3))
    {
        ElevatorTimers__floor_timer[ii] = 0;
        ii = ii+1;
    }
}

void ElevatorTimers__reset_open_door_timer_and_clear_broken(void)
{
    ElevatorTimers__door_open_timer = 0;
    ElevatorTimers__cabin_broken = false;
}

void ElevatorTimers__tick(bool bu1, bool bu2, bool bd2, bool bd3, bool bf1, bool bf2, bool bf3, bool door_is_open)
{
    if(bu1 == true)
    {
        {
            int32_t tt;
            
            tt = ElevatorTimers__up_timer[1];
            if((tt) < (3))
            {
                ElevatorTimers__up_timer[1] = tt+1;
            }
        }
    }
    if(bu2 == true)
    {
        {
            int32_t tt;
            
            tt = ElevatorTimers__up_timer[2];
            if((tt) < (3))
            {
                ElevatorTimers__up_timer[2] = tt+1;
            }
        }
    }
    if(bd2 == true)
    {
        {
            int32_t tt;
            
            tt = ElevatorTimers__down_timer[2];
            if((tt) < (3))
            {
                ElevatorTimers__down_timer[2] = tt+1;
            }
        }
    }
    if(bd3 == true)
    {
        {
            int32_t tt;
            
            tt = ElevatorTimers__down_timer[3];
            if((tt) < (3))
            {
                ElevatorTimers__down_timer[3] = tt+1;
            }
        }
    }
    if(bf1 == true)
    {
        {
            int32_t tt;
            
            tt = ElevatorTimers__floor_timer[1];
            if((tt) < (3))
            {
                ElevatorTimers__floor_timer[1] = tt+1;
            }
        }
    }
    if(bf2 == true)
    {
        {
            int32_t tt;
            
            tt = ElevatorTimers__floor_timer[2];
            if((tt) < (3))
            {
                ElevatorTimers__floor_timer[2] = tt+1;
            }
        }
    }
    if(bf3 == true)
    {
        {
            int32_t tt;
            
            tt = ElevatorTimers__floor_timer[3];
            if((tt) < (3))
            {
                ElevatorTimers__floor_timer[3] = tt+1;
            }
        }
    }
    if(door_is_open == true)
    {
        {
            int32_t vv;
            
            vv = ElevatorTimers__door_open_timer+1;
            ElevatorTimers__door_open_timer = vv;
            if((vv) >= (120))
            {
                ElevatorTimers__cabin_broken = true;
            }
        }
    }
}

void ElevatorTimers__set_cabin_broken(void)
{
    ElevatorTimers__cabin_broken = true;
}

void ElevatorTimers__unset_cabin_broken(void)
{
    ElevatorTimers__cabin_broken = false;
}

void ElevatorTimers__tick_door(void)
{
    int32_t vv;
    
    vv = ElevatorTimers__door_open_timer+1;
    ElevatorTimers__door_open_timer = vv;
    if((vv) >= (120))
    {
        ElevatorTimers__cabin_broken = true;
    }
}

void ElevatorTimers__get_button_dir_timer(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir, int32_t *res)
{
    if(ddir == ElevatorContext__button_dir_up)
    {
        (*res) = ElevatorTimers__up_timer[ffloor];
    }
    else
    {
        (*res) = ElevatorTimers__down_timer[ffloor];
    }
}

void ElevatorTimers__get_button_floor_timer(int32_t ffloor, int32_t *res)
{
    (*res) = ElevatorTimers__floor_timer[ffloor];
}

void ElevatorTimers__get_door_open_timer(int32_t *res)
{
    (*res) = ElevatorTimers__door_open_timer;
}

void ElevatorTimers__is_cabin_broken(bool *res)
{
    (*res) = ElevatorTimers__cabin_broken;
}

