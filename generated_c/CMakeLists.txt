project(elevador)

cmake_minimum_required(VERSION 2.4)

SET(elevador_SOURCES
    CabinCapacity_i.c
    CabinDoor_i.c
    CabinState_i.c
    ElevatorContext_i.c
    ElevatorControl_i.c
    ElevatorMaintenance_i.c
    ElevatorPanels_i.c
    ElevatorRequests_i.c
    ElevatorTimers_i.c
    RequestService_i.c
)
SET(elevador_HEADERS
    CabinCapacity.h
    CabinDoor.h
    CabinState.h
    ElevatorContext.h
    ElevatorControl.h
    ElevatorMaintenance.h
    ElevatorPanels.h
    ElevatorRequests.h
    ElevatorTimers.h
    RequestService.h
)

add_library(elevador ${elevador_SOURCES} ${elevador_HEADERS})
