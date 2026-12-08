#ifndef _RequestService_h
#define _RequestService_h

#include <stdint.h>
#include <stdbool.h>
/* Clause SEES */
#include "ElevatorContext.h"
#include "CabinDoor.h"

/* Clause INCLUDES */
#include "CabinState.h"
#include "ElevatorRequests.h"
#include "CabinCapacity.h"
#include "ElevatorMaintenance.h"

/* Clause IMPORTS */
#include "CabinState.h"
#include "ElevatorRequests.h"
#include "CabinCapacity.h"
#include "ElevatorMaintenance.h"
#define RequestService__change_direction CabinState__change_direction
#define RequestService__move_cabin CabinState__move_cabin
#define RequestService__get_current_floor CabinState__get_current_floor
#define RequestService__get_movement_state CabinState__get_movement_state
#define RequestService__get_direction CabinState__get_direction
#define RequestService__is_moving CabinState__is_moving
#define RequestService__is_stopped CabinState__is_stopped
#define RequestService__update_panel_display ElevatorRequests__update_panel_display
#define RequestService__show_panel_broken ElevatorRequests__show_panel_broken
#define RequestService__step_floor_blink_on ElevatorRequests__step_floor_blink_on
#define RequestService__step_floor_blink_on_and_show_broken ElevatorRequests__step_floor_blink_on_and_show_broken
#define RequestService__release_floor_and_dir_buttons ElevatorRequests__release_floor_and_dir_buttons
#define RequestService__press_floor_button ElevatorRequests__press_floor_button
#define RequestService__release_floor_button ElevatorRequests__release_floor_button
#define RequestService__press_dir_button ElevatorRequests__press_dir_button
#define RequestService__release_dir_button ElevatorRequests__release_dir_button
#define RequestService__press_door_button ElevatorRequests__press_door_button
#define RequestService__release_door_button ElevatorRequests__release_door_button
#define RequestService__clear_door_led_and_display ElevatorRequests__clear_door_led_and_display
#define RequestService__press_floor_button_and_blink_off ElevatorRequests__press_floor_button_and_blink_off
#define RequestService__press_dir_button_and_blink_off ElevatorRequests__press_dir_button_and_blink_off
#define RequestService__press_door_button_and_blink_off ElevatorRequests__press_door_button_and_blink_off
#define RequestService__complete_pending_off ElevatorRequests__complete_pending_off
#define RequestService__exit_maintenance_display ElevatorRequests__exit_maintenance_display
#define RequestService__register_internal_request ElevatorRequests__register_internal_request
#define RequestService__register_up_request ElevatorRequests__register_up_request
#define RequestService__register_down_request ElevatorRequests__register_down_request
#define RequestService__has_pending_floor_blink_on ElevatorRequests__has_pending_floor_blink_on
#define RequestService__is_maintenance_mode ElevatorMaintenance__is_maintenance_mode

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


/* Clause SETS */
typedef enum
{
    RequestService__rest,
    RequestService__moving_up,
    RequestService__moving_down
    
} RequestService__CABIN_STATES;
#define RequestService__CABIN_STATES__max 3
typedef enum
{
    RequestService__up,
    RequestService__down,
    RequestService__stop
    
} RequestService__MOVEMENT_DIRECTIONS;
#define RequestService__MOVEMENT_DIRECTIONS__max 3
typedef enum
{
    RequestService__panel_dir_inactive,
    RequestService__panel_dir_up,
    RequestService__panel_dir_down,
    RequestService__panel_dir_broken_elevator
    
} RequestService__PANEL_DIR_STATES;
#define RequestService__PANEL_DIR_STATES__max 4
typedef enum
{
    RequestService__button_door_close,
    RequestService__button_door_open
    
} RequestService__BUTTON_DOOR_OPTIONS;
#define RequestService__BUTTON_DOOR_OPTIONS__max 2
typedef enum
{
    RequestService__button_led_active,
    RequestService__button_led_inactive,
    RequestService__button_led_blinking
    
} RequestService__BUTTON_LED_STATES;
#define RequestService__BUTTON_LED_STATES__max 3
typedef enum
{
    RequestService__button_press,
    RequestService__button_released
    
} RequestService__BUTTON_PRESS_STATES;
#define RequestService__BUTTON_PRESS_STATES__max 2

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */
#define RequestService__NO_REQUEST 0
/* Array and record constants */


/* Clause CONCRETE_VARIABLES */

extern void RequestService__INITIALISATION(void);

/* Clause OPERATIONS */

extern void RequestService__select_next_request(void);
extern void RequestService__start_moving(CabinState__MOVEMENT_DIRECTIONS ddir);
extern void RequestService__move_one_floor(void);
extern void RequestService__stop_cabin(void);
extern void RequestService__serve_active_request(void);
extern void RequestService__add_cabin_weight(int32_t ww);
extern void RequestService__remove_cabin_weight(int32_t ww);
extern void RequestService__zero_cabin_weight(void);
extern void RequestService__insert_maintenance_key(void);
extern void RequestService__enter_maintenance_mode(void);
extern void RequestService__exit_maintenance_mode(void);
extern void RequestService__clear_active_request(void);
extern void RequestService__stop_at_next_floor(void);
extern void RequestService__cancel_internal_hold(int32_t ffloor);
extern void RequestService__cancel_up_hold(int32_t ffloor);
extern void RequestService__cancel_down_hold(int32_t ffloor);
extern void RequestService__reject_last_internal_hold(int32_t ffloor);
extern void RequestService__get_active_request(int32_t *res);
extern void RequestService__get_sweep_direction(CabinState__MOVEMENT_DIRECTIONS *res);
extern void RequestService__should_stop_at_next_floor(bool *res);

#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif /* _RequestService_h */
