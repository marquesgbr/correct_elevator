#ifndef _CabinState_h
#define _CabinState_h

#include <stdint.h>
#include <stdbool.h>
/* Clause SEES */
#include "ElevatorContext.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


/* Clause SETS */
typedef enum
{
    CabinState__rest,
    CabinState__moving_up,
    CabinState__moving_down
    
} CabinState__CABIN_STATES;
#define CabinState__CABIN_STATES__max 3
typedef enum
{
    CabinState__up,
    CabinState__down,
    CabinState__stop
    
} CabinState__MOVEMENT_DIRECTIONS;
#define CabinState__MOVEMENT_DIRECTIONS__max 3

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */
/* Array and record constants */

/* Clause CONCRETE_VARIABLES */

extern void CabinState__INITIALISATION(void);

/* Clause OPERATIONS */

extern void CabinState__change_direction(CabinState__MOVEMENT_DIRECTIONS direction);
extern void CabinState__move_cabin(void);
extern void CabinState__advance_and_stop(void);
extern void CabinState__get_current_floor(int32_t *res);
extern void CabinState__get_movement_state(CabinState__CABIN_STATES *res);
extern void CabinState__get_direction(CabinState__MOVEMENT_DIRECTIONS *res);
extern void CabinState__is_moving(bool *res);
extern void CabinState__is_stopped(bool *res);
extern void CabinState__get_history_size(int32_t *res);
extern void CabinState__get_last_visited_floor(int32_t *res);
extern void CabinState__get_first_visited_floor(int32_t *res);

#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif /* _CabinState_h */
