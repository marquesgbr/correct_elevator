#ifndef _ElevatorMaintenance_h
#define _ElevatorMaintenance_h

#include <stdint.h>
#include <stdbool.h>
/* Clause SEES */
#include "ElevatorContext.h"
#include "CabinState.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


/* Clause SETS */

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */
/* Array and record constants */

/* Clause CONCRETE_VARIABLES */

extern void ElevatorMaintenance__INITIALISATION(void);

/* Clause OPERATIONS */

extern void ElevatorMaintenance__insert_key(void);
extern void ElevatorMaintenance__enter_maintenance(void);
extern void ElevatorMaintenance__remove_key(void);
extern void ElevatorMaintenance__is_maintenance_mode(bool *res);
extern void ElevatorMaintenance__is_key_inserted(bool *res);

#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif /* _ElevatorMaintenance_h */
