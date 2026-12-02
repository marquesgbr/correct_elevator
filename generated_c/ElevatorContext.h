#ifndef _ElevatorContext_h
#define _ElevatorContext_h

#include <stdint.h>
#include <stdbool.h>
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


/* Clause SETS */
typedef enum
{
    ElevatorContext__button_dir_up,
    ElevatorContext__button_dir_down
    
} ElevatorContext__BUTTON_DIR_OPTIONS;
#define ElevatorContext__BUTTON_DIR_OPTIONS__max 2

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */
typedef int ElevatorContext__FLOORS;
#define ElevatorContext__MAX_FLOOR 3
#define ElevatorContext__MIN_FLOOR 1
#define ElevatorContext__MAX_CAPACITY 450
/* Array and record constants */





/* Clause CONCRETE_VARIABLES */

extern void ElevatorContext__INITIALISATION(void);


#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif /* _ElevatorContext_h */
