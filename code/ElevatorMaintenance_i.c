/* WARNING if type checker is not performed, translation could contain errors ! */

#include "ElevatorMaintenance.h"

/* Clause SEES */
#include "ElevatorContext.h"
#include "CabinState.h"

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */

/* Array and record constants */
/* Clause CONCRETE_VARIABLES */

static bool ElevatorMaintenance__key_inserted_c;
static bool ElevatorMaintenance__maintenance_mode_c;
/* Clause INITIALISATION */
void ElevatorMaintenance__INITIALISATION(void)
{
    
    ElevatorMaintenance__key_inserted_c = false;
    ElevatorMaintenance__maintenance_mode_c = false;
}

/* Clause OPERATIONS */

void ElevatorMaintenance__insert_key(void)
{
    ElevatorMaintenance__key_inserted_c = true;
}

void ElevatorMaintenance__enter_maintenance(void)
{
    ElevatorMaintenance__maintenance_mode_c = true;
}

void ElevatorMaintenance__remove_key(void)
{
    ElevatorMaintenance__key_inserted_c = false;
    ElevatorMaintenance__maintenance_mode_c = false;
}

void ElevatorMaintenance__is_maintenance_mode(bool *res)
{
    (*res) = ElevatorMaintenance__maintenance_mode_c;
}

void ElevatorMaintenance__is_key_inserted(bool *res)
{
    (*res) = ElevatorMaintenance__key_inserted_c;
}

