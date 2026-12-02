/* WARNING if type checker is not performed, translation could contain errors ! */

#include "ElevatorRequests.h"

/* Clause SEES */
#include "ElevatorContext.h"

/* Clause IMPORTS */
#include "ElevatorPanels.h"

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */

/* Array and record constants */
/* Clause CONCRETE_VARIABLES */

static bool ElevatorRequests__internal_req[4];
static bool ElevatorRequests__up_req[3];
static bool ElevatorRequests__down_req[4];
/* Clause INITIALISATION */
void ElevatorRequests__INITIALISATION(void)
{
    
    ElevatorPanels__INITIALISATION();
    ElevatorRequests__internal_req[0] = false;
    ElevatorRequests__internal_req[1] = false;
    ElevatorRequests__internal_req[2] = false;
    ElevatorRequests__internal_req[3] = false;
    ElevatorRequests__up_req[0] = false;
    ElevatorRequests__up_req[1] = false;
    ElevatorRequests__up_req[2] = false;
    ElevatorRequests__down_req[0] = false;
    ElevatorRequests__down_req[1] = false;
    ElevatorRequests__down_req[2] = false;
    ElevatorRequests__down_req[3] = false;
}

/* Clause OPERATIONS */

void ElevatorRequests__register_internal_request(int32_t target_floor)
{
    ElevatorRequests__internal_req[target_floor] = true;
    ElevatorPanels__set_floor_led(target_floor, ElevatorPanels__button_led_active);
}

void ElevatorRequests__register_up_request(int32_t target_floor)
{
    ElevatorRequests__up_req[target_floor] = true;
    ElevatorPanels__set_dir_led(target_floor, ElevatorContext__button_dir_up, ElevatorPanels__button_led_active);
}

void ElevatorRequests__register_down_request(int32_t target_floor)
{
    ElevatorRequests__down_req[target_floor] = true;
    ElevatorPanels__set_dir_led(target_floor, ElevatorContext__button_dir_down, ElevatorPanels__button_led_active);
}

void ElevatorRequests__serve_internal_request(int32_t target_floor)
{
    ElevatorRequests__internal_req[target_floor] = false;
    ElevatorPanels__set_floor_led(target_floor, ElevatorPanels__button_led_inactive);
}

void ElevatorRequests__serve_up_request(int32_t target_floor)
{
    ElevatorRequests__up_req[target_floor] = false;
    ElevatorPanels__set_dir_led(target_floor, ElevatorContext__button_dir_up, ElevatorPanels__button_led_inactive);
}

void ElevatorRequests__serve_down_request(int32_t target_floor)
{
    ElevatorRequests__down_req[target_floor] = false;
    ElevatorPanels__set_dir_led(target_floor, ElevatorContext__button_dir_down, ElevatorPanels__button_led_inactive);
}

void ElevatorRequests__serve_floor_requests(int32_t target_floor)
{
    ElevatorRequests__internal_req[target_floor] = false;
    if((target_floor) <= (2))
    {
        ElevatorRequests__up_req[target_floor] = false;
    }
    if((target_floor) >= (2))
    {
        ElevatorRequests__down_req[target_floor] = false;
    }
    ElevatorPanels__clear_floor_request_leds(target_floor);
}

void ElevatorRequests__cancel_internal_request(int32_t target_floor)
{
    ElevatorRequests__internal_req[target_floor] = false;
    ElevatorPanels__set_floor_led(target_floor, ElevatorPanels__button_led_inactive);
}

void ElevatorRequests__cancel_up_request(int32_t target_floor)
{
    ElevatorRequests__up_req[target_floor] = false;
    ElevatorPanels__set_dir_led(target_floor, ElevatorContext__button_dir_up, ElevatorPanels__button_led_inactive);
}

void ElevatorRequests__cancel_down_request(int32_t target_floor)
{
    ElevatorRequests__down_req[target_floor] = false;
    ElevatorPanels__set_dir_led(target_floor, ElevatorContext__button_dir_down, ElevatorPanels__button_led_inactive);
}

void ElevatorRequests__cancel_internal_by_hold(int32_t target_floor)
{
    ElevatorRequests__internal_req[target_floor] = false;
    ElevatorPanels__set_floor_led(target_floor, ElevatorPanels__button_led_inactive);
}

void ElevatorRequests__blink_last_internal_request(int32_t target_floor)
{
    ElevatorPanels__blink_floor_led_twice_and_keep_on(target_floor);
}

void ElevatorRequests__cancel_up_by_hold(int32_t target_floor)
{
    ElevatorRequests__up_req[target_floor] = false;
    ElevatorPanels__set_dir_led(target_floor, ElevatorContext__button_dir_up, ElevatorPanels__button_led_inactive);
}

void ElevatorRequests__cancel_down_by_hold(int32_t target_floor)
{
    ElevatorRequests__down_req[target_floor] = false;
    ElevatorPanels__set_dir_led(target_floor, ElevatorContext__button_dir_down, ElevatorPanels__button_led_inactive);
}

void ElevatorRequests__is_request_active(int32_t ffloor, bool *res)
{
    bool b1;
    bool b2;
    bool b3;
    
    b1 = ElevatorRequests__internal_req[ffloor];
    if((ffloor) <= (2))
    {
        b2 = ElevatorRequests__up_req[ffloor];
    }
    else
    {
        b2 = false;
    }
    if((ffloor) >= (2))
    {
        b3 = ElevatorRequests__down_req[ffloor];
    }
    else
    {
        b3 = false;
    }
    (*res) = ((((b1 == true) ||(b2 == true)) ||(b3 == true)) ? true : false);
}

void ElevatorRequests__is_internal_request_active(int32_t ffloor, bool *res)
{
    (*res) = ElevatorRequests__internal_req[ffloor];
}

void ElevatorRequests__is_up_request_active(int32_t ffloor, bool *res)
{
    (*res) = ElevatorRequests__up_req[ffloor];
}

void ElevatorRequests__is_down_request_active(int32_t ffloor, bool *res)
{
    (*res) = ElevatorRequests__down_req[ffloor];
}

void ElevatorRequests__has_active_requests(bool *res)
{
    int32_t ii;
    bool bb;
    
    (*res) = false;
    bb = false;
    ii = 1;
    while((ii) <= (3))
    {
        bb = ElevatorRequests__internal_req[ii];
        if(bb == true)
        {
            (*res) = true;
        }
        if((ii) <= (2))
        {
            bb = ElevatorRequests__up_req[ii];
            if(bb == true)
            {
                (*res) = true;
            }
        }
        if((ii) >= (2))
        {
            bb = ElevatorRequests__down_req[ii];
            if(bb == true)
            {
                (*res) = true;
            }
        }
        ii = ii+1;
    }
}

void ElevatorRequests__has_internal_requests(bool *res)
{
    int32_t ii;
    bool bb;
    
    (*res) = false;
    bb = false;
    ii = 1;
    while((ii) <= (3))
    {
        bb = ElevatorRequests__internal_req[ii];
        if(bb == true)
        {
            (*res) = true;
        }
        ii = ii+1;
    }
}

void ElevatorRequests__has_up_requests(bool *res)
{
    int32_t ii;
    bool bb;
    
    (*res) = false;
    bb = false;
    ii = 1;
    while((ii) <= (2))
    {
        bb = ElevatorRequests__up_req[ii];
        if(bb == true)
        {
            (*res) = true;
        }
        ii = ii+1;
    }
}

void ElevatorRequests__has_down_requests(bool *res)
{
    int32_t ii;
    bool bb;
    
    (*res) = false;
    bb = false;
    ii = 2;
    while((ii) <= (3))
    {
        bb = ElevatorRequests__down_req[ii];
        if(bb == true)
        {
            (*res) = true;
        }
        ii = ii+1;
    }
}

void ElevatorRequests__has_requests_in_direction(int32_t curr_fl, ElevatorContext__BUTTON_DIR_OPTIONS ddir, bool *res)
{
    int32_t ii;
    bool bb;
    bool b1;
    bool b2;
    
    (*res) = false;
    bb = false;
    b1 = false;
    b2 = false;
    ii = 1;
    while((ii) <= (3))
    {
        if(ddir == ElevatorContext__button_dir_up)
        {
            if((ii) > (curr_fl))
            {
                b1 = ElevatorRequests__internal_req[ii];
                if(b1 == true)
                {
                    (*res) = true;
                }
                if((ii) <= (2))
                {
                    b2 = ElevatorRequests__up_req[ii];
                    if(b2 == true)
                    {
                        (*res) = true;
                    }
                }
            }
        }
        else
        {
            if((ii) < (curr_fl))
            {
                b1 = ElevatorRequests__internal_req[ii];
                if(b1 == true)
                {
                    (*res) = true;
                }
                if((ii) >= (2))
                {
                    b2 = ElevatorRequests__down_req[ii];
                    if(b2 == true)
                    {
                        (*res) = true;
                    }
                }
            }
        }
        ii = ii+1;
    }
}

void ElevatorRequests__cancel_all_requests(void)
{
    int32_t ii;
    
    ii = 1;
    while((ii) <= (3))
    {
        ElevatorRequests__internal_req[ii] = false;
        ii = ii+1;
    }
    ii = 1;
    while((ii) <= (2))
    {
        ElevatorRequests__up_req[ii] = false;
        ii = ii+1;
    }
    ii = 2;
    while((ii) <= (3))
    {
        ElevatorRequests__down_req[ii] = false;
        ii = ii+1;
    }
    ElevatorPanels__all_leds_off();
}

void ElevatorRequests__cancel_all_requests_for_maintenance(void)
{
    int32_t ii;
    
    ii = 1;
    while((ii) <= (3))
    {
        ElevatorRequests__internal_req[ii] = false;
        ii = ii+1;
    }
    ii = 1;
    while((ii) <= (2))
    {
        ElevatorRequests__up_req[ii] = false;
        ii = ii+1;
    }
    ii = 2;
    while((ii) <= (3))
    {
        ElevatorRequests__down_req[ii] = false;
        ii = ii+1;
    }
    ElevatorPanels__enter_maintenance_display();
}

