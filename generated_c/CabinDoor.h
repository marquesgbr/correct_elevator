#ifndef _CabinDoor_h
#define _CabinDoor_h

#include <stdint.h>
#include <stdbool.h>
/* Clause SEES */
#include "CabinState.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


/* Clause SETS */
typedef enum
{
    CabinDoor__door_open,
    CabinDoor__door_closed
    
} CabinDoor__DOOR_STATES;
#define CabinDoor__DOOR_STATES__max 2

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */
/* Array and record constants */

/* Clause CONCRETE_VARIABLES */

extern void CabinDoor__INITIALISATION(void);

/* Clause OPERATIONS */

extern void CabinDoor__open_automatically(void);
extern void CabinDoor__close_automatically(void);
extern void CabinDoor__open_immediately(void);
extern void CabinDoor__close_immediately(void);
extern void CabinDoor__get_door_state(CabinDoor__DOOR_STATES *res);
extern void CabinDoor__is_door_open(bool *res);
extern void CabinDoor__is_door_closed(bool *res);

#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif /* _CabinDoor_h */
