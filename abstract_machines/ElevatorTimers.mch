/* ElevatorTimers
 * Author: tomclima
 * Creation date: 11/6/26
 *
 * Owns only timer state. It exposes expiry flags; it does not cancel
 * requests, change panels, or command the cabin. Those reactions belong
 * to ElevatorControl.
 */
MACHINE
    ElevatorTimers
    
SEES
    ElevatorContext,
    ElevatorMaintenance

CONSTANTS
    BUTTON_HOLD_LIMIT,
    DOOR_OPEN_LIMIT

PROPERTIES
    BUTTON_HOLD_LIMIT : INT &
    BUTTON_HOLD_LIMIT = 3 &
    DOOR_OPEN_LIMIT : INT &
    DOOR_OPEN_LIMIT = 120 

VARIABLES
    button_dir_timer,
    button_floor_timer,
    door_open_timer,
    cabin_broken

INVARIANT
    button_dir_timer : BUTTONS_IN_FLOORS --> 0..BUTTON_HOLD_LIMIT &
    button_floor_timer : FLOORS --> 0..BUTTON_HOLD_LIMIT &
    door_open_timer : 0..DOOR_OPEN_LIMIT &
    cabin_broken : BOOL

ASSERTIONS
    dom(button_dir_timer) = BUTTONS_IN_FLOORS &
    dom(button_floor_timer) = FLOORS

INITIALISATION
    button_dir_timer := BUTTONS_IN_FLOORS * {0} ||
    button_floor_timer := FLOORS * {0} ||
    door_open_timer := 0 ||
    cabin_broken := FALSE
    
OPERATIONS
    

    
    
    
    increase_button_dir_timer(ffloor, ddir) =
    PRE
        ffloor : FLOORS &
        ddir : BUTTON_DIR_OPTIONS &
        (ffloor, ddir) : BUTTONS_IN_FLOORS &
        button_dir_timer(ffloor, ddir) < BUTTON_HOLD_LIMIT &
        cabin_broken = FALSE &
        maintenance_mode = FALSE
    THEN
        button_dir_timer(ffloor, ddir) := button_dir_timer(ffloor, ddir) + 1
    END;
    
    
    increase_button_floor_timer(ffloor) =
    PRE
        ffloor : FLOORS &
        button_floor_timer(ffloor) < BUTTON_HOLD_LIMIT &
        cabin_broken = FALSE &
        maintenance_mode = FALSE
    THEN
        button_floor_timer(ffloor) := button_floor_timer(ffloor) + 1
    END;
    
    reset_button_dir_timer(ffloor, ddir) =
    PRE
        ffloor : FLOORS &
        ddir : BUTTON_DIR_OPTIONS &
        (ffloor, ddir) : BUTTONS_IN_FLOORS
    THEN
        button_dir_timer(ffloor, ddir) := 0
    END;

    reset_button_floor_timer(ffloor) =
    PRE
        ffloor : FLOORS
    THEN
        button_floor_timer(ffloor) := 0
    END;

    reset_all_button_timers =
    BEGIN
        button_dir_timer := BUTTONS_IN_FLOORS * {0} ||
        button_floor_timer := FLOORS * {0}
    END;

    /* Used when closing the door: reset the open timer and clear the broken
       latch atomically, even if the old door state is still open. */
    reset_open_door_timer_and_clear_broken =
    BEGIN
        door_open_timer := 0 ||
        cabin_broken := FALSE
    END;
    
    tick(bu1, bu2, bd2, bd3, bf1, bf2, bf3, door_is_open) =
        PRE
            bu1 : BOOL &
            bu2 : BOOL &
            bd2 : BOOL &
            bd3 : BOOL &
            bf1 : BOOL &
            bf2 : BOOL &
            bf3 : BOOL &
            door_is_open : BOOL &
            cabin_broken = FALSE &
            maintenance_mode = FALSE
        THEN
            button_dir_timer :=
                button_dir_timer <+
                %bb.(bb : {xx | xx : (1..3) * BUTTON_DIR_OPTIONS &
                                xx : BUTTONS_IN_FLOORS &
                                ((xx = (1 |-> button_dir_up) & bu1 = TRUE) or
                                 (xx = (2 |-> button_dir_up) & bu2 = TRUE) or
                                 (xx = (2 |-> button_dir_down) & bd2 = TRUE) or
                                 (xx = (3 |-> button_dir_down) & bd3 = TRUE)) &
                                button_dir_timer(xx) < BUTTON_HOLD_LIMIT} |
                        button_dir_timer(bb) + 1) ||
            button_floor_timer :=
                button_floor_timer <+
                %ff.(ff : {xx | xx : 1..3 &
                                ((xx = 1 & bf1 = TRUE) or
                                 (xx = 2 & bf2 = TRUE) or
                                 (xx = 3 & bf3 = TRUE)) &
                                button_floor_timer(xx) < BUTTON_HOLD_LIMIT} |
                        button_floor_timer(ff) + 1) ||
            IF door_is_open = TRUE & door_open_timer < DOOR_OPEN_LIMIT THEN
                door_open_timer := door_open_timer + 1 ||
                IF door_open_timer + 1 >= DOOR_OPEN_LIMIT THEN
                    cabin_broken := TRUE
                END
            END
        END;

    set_cabin_broken = 
    PRE
        door_open_timer >= DOOR_OPEN_LIMIT &
        cabin_broken = FALSE
    THEN
        cabin_broken := TRUE
    END;
    
    unset_cabin_broken =
    PRE
        door_open_timer < DOOR_OPEN_LIMIT &
        cabin_broken = TRUE
    THEN
        cabin_broken := FALSE
    END;

    tick_door =
        PRE
            door_open_timer < DOOR_OPEN_LIMIT &
            cabin_broken = FALSE &
            maintenance_mode = FALSE
        THEN
            door_open_timer := door_open_timer + 1 ||
            IF door_open_timer + 1 >= DOOR_OPEN_LIMIT THEN
                cabin_broken := TRUE
            END
        END;

    res <-- get_button_dir_timer(ffloor, ddir) =
        PRE
            ffloor : INT &
            ffloor : FLOORS &
            ddir : BUTTON_DIR_OPTIONS &
            (ffloor, ddir) : BUTTONS_IN_FLOORS
        THEN
            IF ddir = button_dir_up THEN
                res := button_dir_timer(ffloor, button_dir_up)
            ELSE
                res := button_dir_timer(ffloor, button_dir_down)
            END
        END;

    res <-- get_button_floor_timer(ffloor) =
        PRE
            ffloor : INT &
            ffloor : FLOORS
        THEN
            res := button_floor_timer(ffloor)
        END;

    res <-- get_door_open_timer =
        BEGIN
            res := door_open_timer
        END;

    res <-- is_cabin_broken =
        BEGIN
            res := cabin_broken
        END

END