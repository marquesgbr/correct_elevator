#ifndef _CabinCapacity_h
#define _CabinCapacity_h

#include <stdint.h>
#include <stdbool.h>
/* Clause SEES */
#include "ElevatorContext.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


/* Clause SETS */

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */
/* Array and record constants */

/* Clause CONCRETE_VARIABLES */

extern void CabinCapacity__INITIALISATION(void);

/* Clause OPERATIONS */

extern void CabinCapacity__add_weight(int32_t ww);
extern void CabinCapacity__remove_weight(int32_t ww);
extern void CabinCapacity__reset_weight(void);
extern void CabinCapacity__is_overweight(bool *res);
extern void CabinCapacity__can_move(bool *res);

#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif /* _CabinCapacity_h */
