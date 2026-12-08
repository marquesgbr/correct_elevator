#ifndef _ElevatorControl_h
#define _ElevatorControl_h

#include <stdint.h>
#include <stdbool.h>
/* Clause SEES */
#include "ElevatorContext.h"

/* Clause INCLUDES */
#include "RequestService.h"
#include "CabinDoor.h"
#include "ElevatorTimers.h"

/* Clause IMPORTS */
#include "ElevatorSubsystems.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


/* Clause SETS */
typedef enum
{
    ElevatorControl__rest,
    ElevatorControl__moving_up,
    ElevatorControl__moving_down
    
} ElevatorControl__CABIN_STATES;
#define ElevatorControl__CABIN_STATES__max 3
typedef enum
{
    ElevatorControl__up,
    ElevatorControl__down,
    ElevatorControl__stop
    
} ElevatorControl__MOVEMENT_DIRECTIONS;
#define ElevatorControl__MOVEMENT_DIRECTIONS__max 3
typedef enum
{
    ElevatorControl__panel_dir_inactive,
    ElevatorControl__panel_dir_up,
    ElevatorControl__panel_dir_down,
    ElevatorControl__panel_dir_broken_elevator
    
} ElevatorControl__PANEL_DIR_STATES;
#define ElevatorControl__PANEL_DIR_STATES__max 4
typedef enum
{
    ElevatorControl__button_door_close,
    ElevatorControl__button_door_open
    
} ElevatorControl__BUTTON_DOOR_OPTIONS;
#define ElevatorControl__BUTTON_DOOR_OPTIONS__max 2
typedef enum
{
    ElevatorControl__button_led_active,
    ElevatorControl__button_led_inactive,
    ElevatorControl__button_led_blinking
    
} ElevatorControl__BUTTON_LED_STATES;
#define ElevatorControl__BUTTON_LED_STATES__max 3
typedef enum
{
    ElevatorControl__button_press,
    ElevatorControl__button_released
    
} ElevatorControl__BUTTON_PRESS_STATES;
#define ElevatorControl__BUTTON_PRESS_STATES__max 2
typedef enum
{
    ElevatorControl__door_open,
    ElevatorControl__door_closed
    
} ElevatorControl__DOOR_STATES;
#define ElevatorControl__DOOR_STATES__max 2

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */
/* Array and record constants */

/* Clause CONCRETE_VARIABLES */

extern void ElevatorControl__INITIALISATION(void);

/* Clause OPERATIONS */

extern void ElevatorControl__refresh_display(void);
extern void ElevatorControl__advance_time(void);
extern void ElevatorControl__advance_broken_time(void);
extern void ElevatorControl__select_request(void);
extern void ElevatorControl__start_travel(void);
extern void ElevatorControl__move_travel(void);
extern void ElevatorControl__stop_at_target(void);
extern void ElevatorControl__serve_target(void);
extern void ElevatorControl__advance_to_cancellation_stop(void);
extern void ElevatorControl__add_passenger_weight(int32_t ww);
extern void ElevatorControl__remove_passenger_weight(int32_t ww);
extern void ElevatorControl__zero_weight(void);
extern void ElevatorControl__insert_key_event(void);
extern void ElevatorControl__start_maintenance(void);
extern void ElevatorControl__stop_maintenance(void);
extern void ElevatorControl__press_internal(int32_t ffloor);
extern void ElevatorControl__register_internal(int32_t ffloor);
extern void ElevatorControl__release_internal(int32_t ffloor);
extern void ElevatorControl__press_up(int32_t ffloor);
extern void ElevatorControl__register_up(int32_t ffloor);
extern void ElevatorControl__release_up(int32_t ffloor);
extern void ElevatorControl__press_down(int32_t ffloor);
extern void ElevatorControl__register_down(int32_t ffloor);
extern void ElevatorControl__release_down(int32_t ffloor);
extern void ElevatorControl__cancel_internal_by_time(int32_t ffloor);
extern void ElevatorControl__reject_last_internal_by_time(int32_t ffloor);
extern void ElevatorControl__cancel_up_by_time(int32_t ffloor);
extern void ElevatorControl__cancel_down_by_time(int32_t ffloor);
extern void ElevatorControl__press_door(ElevatorControl__BUTTON_DOOR_OPTIONS dbutton);
extern void ElevatorControl__release_door(ElevatorControl__BUTTON_DOOR_OPTIONS dbutton);
extern void ElevatorControl__advance_maintenance_time(void);
extern void ElevatorControl__open_door_automatically(void);
extern void ElevatorControl__close_door_automatically(void);
extern void ElevatorControl__open_door_immediately(void);
extern void ElevatorControl__close_door_immediately(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif /* _ElevatorControl_h */
