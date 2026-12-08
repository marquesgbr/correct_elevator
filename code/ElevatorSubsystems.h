#ifndef _ElevatorSubsystems_h
#define _ElevatorSubsystems_h

#include <stdint.h>
#include <stdbool.h>
/* Clause SEES */
#include "ElevatorContext.h"

/* Clause IMPORTS */
#include "RequestService.h"
#include "CabinDoor.h"
#include "ElevatorTimers.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


/* Clause SETS */

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */
#define ElevatorSubsystems__SUB_NO_REQUEST 0
#define ElevatorSubsystems__SUB_BUTTON_HOLD_LIMIT 3
#define ElevatorSubsystems__SUB_DOOR_OPEN_LIMIT 120
/* Array and record constants */




/* Clause CONCRETE_VARIABLES */

extern void ElevatorSubsystems__INITIALISATION(void);

/* Clause OPERATIONS */

extern void ElevatorSubsystems__sub_is_maintenance_mode(bool *res);
extern void ElevatorSubsystems__sub_is_cabin_broken(bool *res);
extern void ElevatorSubsystems__sub_get_button_floor_timer(int32_t ffloor, int32_t *res);
extern void ElevatorSubsystems__sub_get_button_dir_timer(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir, int32_t *res);
extern void ElevatorSubsystems__sub_refresh_display(void);
extern void ElevatorSubsystems__sub_advance_time_step(void);
extern void ElevatorSubsystems__sub_advance_broken_time(void);
extern void ElevatorSubsystems__sub_select_request(void);
extern void ElevatorSubsystems__sub_start_travel(void);
extern void ElevatorSubsystems__sub_move_travel(void);
extern void ElevatorSubsystems__sub_stop_at_target(void);
extern void ElevatorSubsystems__sub_serve_target(void);
extern void ElevatorSubsystems__sub_advance_to_cancellation_stop(void);
extern void ElevatorSubsystems__sub_add_weight(int32_t ww);
extern void ElevatorSubsystems__sub_remove_weight(int32_t ww);
extern void ElevatorSubsystems__sub_zero_weight(void);
extern void ElevatorSubsystems__sub_insert_key(void);
extern void ElevatorSubsystems__sub_start_maintenance(void);
extern void ElevatorSubsystems__sub_stop_maintenance(void);
extern void ElevatorSubsystems__sub_advance_maintenance_time(void);
extern void ElevatorSubsystems__sub_press_internal(int32_t ffloor);
extern void ElevatorSubsystems__sub_register_internal(int32_t ffloor);
extern void ElevatorSubsystems__sub_release_internal(int32_t ffloor);
extern void ElevatorSubsystems__sub_press_up(int32_t ffloor);
extern void ElevatorSubsystems__sub_register_up(int32_t ffloor);
extern void ElevatorSubsystems__sub_release_up(int32_t ffloor);
extern void ElevatorSubsystems__sub_press_down(int32_t ffloor);
extern void ElevatorSubsystems__sub_register_down(int32_t ffloor);
extern void ElevatorSubsystems__sub_release_down(int32_t ffloor);
extern void ElevatorSubsystems__sub_cancel_internal_by_time(int32_t ffloor);
extern void ElevatorSubsystems__sub_reject_last_internal_by_time(int32_t ffloor);
extern void ElevatorSubsystems__sub_cancel_up_by_time(int32_t ffloor);
extern void ElevatorSubsystems__sub_cancel_down_by_time(int32_t ffloor);
extern void ElevatorSubsystems__sub_press_door(bool is_open_btn);
extern void ElevatorSubsystems__sub_release_door(bool is_open_btn);
extern void ElevatorSubsystems__sub_open_door_automatically(void);
extern void ElevatorSubsystems__sub_close_door_automatically(void);
extern void ElevatorSubsystems__sub_open_door_immediately(void);
extern void ElevatorSubsystems__sub_close_door_immediately(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif /* _ElevatorSubsystems_h */
