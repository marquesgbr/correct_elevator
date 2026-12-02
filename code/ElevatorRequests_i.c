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

static bool ElevatorRequests__internal_req_arr[ElevatorContext__MAX_FLOOR+1];
static bool ElevatorRequests__up_req_arr[ElevatorContext__MAX_FLOOR+1];
static bool ElevatorRequests__down_req_arr[ElevatorContext__MAX_FLOOR+1];
/* Clause INITIALISATION */
void ElevatorRequests__INITIALISATION(void)
{
    
    unsigned int i = 0;
    ElevatorPanels__INITIALISATION();
    for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
    {
        ElevatorRequests__internal_req_arr[i] = false;
    }
    for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
    {
        ElevatorRequests__up_req_arr[i] = false;
    }
    for(i = 0; i <= ElevatorContext__MAX_FLOOR;i++)
    {
        ElevatorRequests__down_req_arr[i] = false;
    }
}

/* Clause OPERATIONS */

void ElevatorRequests__register_internal_request(int32_t target_floor)
{
    ElevatorRequests__internal_req_arr[target_floor] = true;
    ElevatorPanels__set_floor_led(target_floor, ElevatorPanels__button_led_active);
}

void ElevatorRequests__register_up_request(int32_t target_floor)
{
    ElevatorRequests__up_req_arr[target_floor] = true;
    ElevatorPanels__set_dir_led(target_floor, ElevatorContext__button_dir_up, ElevatorPanels__button_led_active);
}

void ElevatorRequests__register_down_request(int32_t target_floor)
{
    ElevatorRequests__down_req_arr[target_floor] = true;
    ElevatorPanels__set_dir_led(target_floor, ElevatorContext__button_dir_down, ElevatorPanels__button_led_active);
}

void ElevatorRequests__serve_internal_request(int32_t target_floor)
{
    ElevatorRequests__internal_req_arr[target_floor] = false;
    ElevatorPanels__set_floor_led(target_floor, ElevatorPanels__button_led_inactive);
}

void ElevatorRequests__serve_up_request(int32_t target_floor)
{
    ElevatorRequests__up_req_arr[target_floor] = false;
    ElevatorPanels__set_dir_led(target_floor, ElevatorContext__button_dir_up, ElevatorPanels__button_led_inactive);
}

void ElevatorRequests__serve_down_request(int32_t target_floor)
{
    ElevatorRequests__down_req_arr[target_floor] = false;
    ElevatorPanels__set_dir_led(target_floor, ElevatorContext__button_dir_down, ElevatorPanels__button_led_inactive);
}

void ElevatorRequests__serve_floor_requests(int32_t target_floor)
{
    ElevatorRequests__internal_req_arr[target_floor] = false;
    ElevatorRequests__up_req_arr[target_floor] = false;
    ElevatorRequests__down_req_arr[target_floor] = false;
    ElevatorPanels__clear_floor_request_leds(target_floor);
}

void ElevatorRequests__cancel_internal_request(int32_t target_floor)
{
    ElevatorRequests__internal_req_arr[target_floor] = false;
    ElevatorPanels__set_floor_led(target_floor, ElevatorPanels__button_led_inactive);
}

void ElevatorRequests__cancel_up_request(int32_t target_floor)
{
    ElevatorRequests__up_req_arr[target_floor] = false;
    ElevatorPanels__set_dir_led(target_floor, ElevatorContext__button_dir_up, ElevatorPanels__button_led_inactive);
}

void ElevatorRequests__cancel_down_request(int32_t target_floor)
{
    ElevatorRequests__down_req_arr[target_floor] = false;
    ElevatorPanels__set_dir_led(target_floor, ElevatorContext__button_dir_down, ElevatorPanels__button_led_inactive);
}

void ElevatorRequests__cancel_internal_by_hold(int32_t target_floor)
{
    ElevatorRequests__internal_req_arr[target_floor] = false;
    ElevatorPanels__set_floor_led(target_floor, ElevatorPanels__button_led_inactive);
}

void ElevatorRequests__blink_last_internal_request(int32_t target_floor)
{
    ElevatorPanels__blink_floor_led_twice_and_keep_on(target_floor);
}

void ElevatorRequests__cancel_up_by_hold(int32_t target_floor)
{
    ElevatorRequests__up_req_arr[target_floor] = false;
    ElevatorPanels__set_dir_led(target_floor, ElevatorContext__button_dir_up, ElevatorPanels__button_led_inactive);
}

void ElevatorRequests__cancel_down_by_hold(int32_t target_floor)
{
    ElevatorRequests__down_req_arr[target_floor] = false;
    ElevatorPanels__set_dir_led(target_floor, ElevatorContext__button_dir_down, ElevatorPanels__button_led_inactive);
}

void ElevatorRequests__has_active_requests(bool *res)
{
    {
        int32_t ii;
        bool found;
        bool ri;
        bool ru;
        bool rd;
        
        found = false;
        ii = ElevatorContext__MIN_FLOOR;
        while((ii) <= (ElevatorContext__MAX_FLOOR))
        {
            ri = ElevatorRequests__internal_req_arr[ii];
            ru = ElevatorRequests__up_req_arr[ii];
            rd = ElevatorRequests__down_req_arr[ii];
            if(((ri == true) ||
                (ru == true)) ||
            (rd == true))
            {
                found = true;
            }
            ii = ii+1;
        }
        (*res) = found;
    }
}

void ElevatorRequests__has_internal_requests(bool *res)
{
    {
        int32_t ii;
        bool found;
        bool ri;
        
        found = false;
        ii = ElevatorContext__MIN_FLOOR;
        while((ii) <= (ElevatorContext__MAX_FLOOR))
        {
            ri = ElevatorRequests__internal_req_arr[ii];
            if(ri == true)
            {
                found = true;
            }
            ii = ii+1;
        }
        (*res) = found;
    }
}

void ElevatorRequests__has_up_requests(bool *res)
{
    {
        int32_t ii;
        bool found;
        bool ru;
        
        found = false;
        ii = ElevatorContext__MIN_FLOOR;
        while((ii) <= (ElevatorContext__MAX_FLOOR))
        {
            ru = ElevatorRequests__up_req_arr[ii];
            if(ru == true)
            {
                found = true;
            }
            ii = ii+1;
        }
        (*res) = found;
    }
}

void ElevatorRequests__has_down_requests(bool *res)
{
    {
        int32_t ii;
        bool found;
        bool rd;
        
        found = false;
        ii = ElevatorContext__MIN_FLOOR;
        while((ii) <= (ElevatorContext__MAX_FLOOR))
        {
            rd = ElevatorRequests__down_req_arr[ii];
            if(rd == true)
            {
                found = true;
            }
            ii = ii+1;
        }
        (*res) = found;
    }
}

void ElevatorRequests__has_requests_in_direction(int32_t curr_fl, ElevatorContext__BUTTON_DIR_OPTIONS ddir, bool *res)
{
    {
        int32_t ii;
        bool found;
        bool ri;
        bool ru;
        bool rd;
        
        found = false;
        if(ddir == ElevatorContext__button_dir_up)
        {
            ii = curr_fl+1;
            while((ii) <= (ElevatorContext__MAX_FLOOR))
            {
                ri = ElevatorRequests__internal_req_arr[ii];
                ru = ElevatorRequests__up_req_arr[ii];
                if((ri == true) ||
                (ru == true))
                {
                    found = true;
                }
                ii = ii+1;
            }
        }
        else
        {
            ii = ElevatorContext__MIN_FLOOR;
            while((ii) < (curr_fl))
            {
                ri = ElevatorRequests__internal_req_arr[ii];
                rd = ElevatorRequests__down_req_arr[ii];
                if((ri == true) ||
                (rd == true))
                {
                    found = true;
                }
                ii = ii+1;
            }
        }
        (*res) = found;
    }
}

void ElevatorRequests__cancel_all_requests(void)
{
    {
        int32_t ii;
        
        ii = ElevatorContext__MIN_FLOOR;
        while((ii) <= (ElevatorContext__MAX_FLOOR))
        {
            ElevatorRequests__internal_req_arr[ii] = false;
            ElevatorRequests__up_req_arr[ii] = false;
            ElevatorRequests__down_req_arr[ii] = false;
            ii = ii+1;
        }
        ElevatorPanels__all_leds_off();
    }
}

void ElevatorRequests__cancel_all_requests_for_maintenance(void)
{
    {
        int32_t ii;
        
        ii = ElevatorContext__MIN_FLOOR;
        while((ii) <= (ElevatorContext__MAX_FLOOR))
        {
            ElevatorRequests__internal_req_arr[ii] = false;
            ElevatorRequests__up_req_arr[ii] = false;
            ElevatorRequests__down_req_arr[ii] = false;
            ii = ii+1;
        }
        ElevatorPanels__enter_maintenance_display();
    }
}

void ElevatorRequests__is_internal_requested(int32_t ffloor, bool *res)
{
    (*res) = ElevatorRequests__internal_req_arr[ffloor];
}

void ElevatorRequests__is_up_requested(int32_t ffloor, bool *res)
{
    (*res) = ElevatorRequests__up_req_arr[ffloor];
}

void ElevatorRequests__is_down_requested(int32_t ffloor, bool *res)
{
    (*res) = ElevatorRequests__down_req_arr[ffloor];
}

void ElevatorRequests__has_request_at_floor(int32_t ffloor, bool *res)
{
    {
        bool ri;
        bool ru;
        bool rd;
        
        ri = ElevatorRequests__internal_req_arr[ffloor];
        ru = ElevatorRequests__up_req_arr[ffloor];
        rd = ElevatorRequests__down_req_arr[ffloor];
        if(((ri == true) ||
            (ru == true)) ||
        (rd == true))
        {
            (*res) = true;
        }
        else
        {
            (*res) = false;
        }
    }
}

