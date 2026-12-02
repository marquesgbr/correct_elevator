#ifndef _ElevatorTimers_h
#define _ElevatorTimers_h

#include <stdint.h>
#include <stdbool.h>
/* Clause SEES */
#include "ElevatorContext.h"
#include "CabinDoor.h"
#include "ElevatorMaintenance.h"
#include "ElevatorRequests.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


/* Clause SETS */

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */
#define ElevatorTimers__BUTTON_HOLD_LIMIT 3
#define ElevatorTimers__DOOR_OPEN_LIMIT 120
/* Array and record constants */



/* Clause CONCRETE_VARIABLES */

extern void ElevatorTimers__INITIALISATION(void);

/* Clause OPERATIONS */

extern void ElevatorTimers__increase_button_dir_timer(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir);
extern void ElevatorTimers__increase_button_floor_timer(int32_t ffloor);
extern void ElevatorTimers__reset_button_dir_timer(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir);
extern void ElevatorTimers__reset_button_floor_timer(int32_t ffloor);
extern void ElevatorTimers__reset_all_button_timers(void);
extern void ElevatorTimers__reset_open_door_timer_and_clear_broken(void);
extern void ElevatorTimers__tick(void);
extern void ElevatorTimers__set_cabin_broken(void);
extern void ElevatorTimers__unset_cabin_broken(void);
extern void ElevatorTimers__get_button_dir_timer(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir, int32_t *res);
extern void ElevatorTimers__get_button_floor_timer(int32_t ffloor, int32_t *res);
extern void ElevatorTimers__get_door_open_timer(int32_t *res);
extern void ElevatorTimers__is_cabin_broken(bool *res);

#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif /* _ElevatorTimers_h */
