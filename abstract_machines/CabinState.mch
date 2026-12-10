/* CabinState
 * Author: tomclima
 * Creation date: 10/27/26
 */
MACHINE
    CabinState
SEES ElevatorContext

SETS 
    CABIN_STATES = {rest, moving_up, moving_down};
    MOVEMENT_DIRECTIONS = {up, down, stop}
    
VARIABLES
    curr_floor,
    curr_state,
    floor_history

INVARIANT
    curr_floor : INTEGER &
    curr_floor <= MAX_FLOOR &
    curr_floor >= MIN_FLOOR &

    curr_state : CABIN_STATES &

    (curr_floor = MAX_FLOOR => curr_state /= moving_up) &
    (curr_floor = MIN_FLOOR => curr_state /= moving_down) &

    floor_history : seq(MIN_FLOOR..MAX_FLOOR) &
    floor_history : seq(FLOORS) &
    size(floor_history) >= 1 &
    size(floor_history) <= 5 &
    last(floor_history) = curr_floor

INITIALISATION
    curr_floor := MIN_FLOOR ||
    curr_state := rest ||
    floor_history := MIN_FLOOR -> []
    
OPERATIONS
    change_direction(direction) =
    PRE
        direction : MOVEMENT_DIRECTIONS &
        (direction /= stop => curr_state = rest) &
        (direction = up => curr_floor < MAX_FLOOR) &
        (curr_floor = MAX_FLOOR => direction /= up) &
        
        (direction = down => curr_floor > MIN_FLOOR)
        
    THEN
        IF direction = up & curr_floor < MAX_FLOOR THEN 
            curr_state := moving_up
        ELSIF direction = down & curr_floor > MIN_FLOOR THEN 
            curr_state := moving_down
        ELSE curr_state := rest
        END
    END;
    
    move_cabin =
    PRE
    (curr_state = moving_up & curr_floor < MAX_FLOOR) or
    (curr_state = moving_down & curr_floor > MIN_FLOOR)
    THEN
        IF curr_state = moving_up & curr_floor < MAX_FLOOR THEN
            curr_floor := curr_floor + 1 ||
            IF curr_floor + 1 = MAX_FLOOR THEN
                curr_state := rest
            END ||
            IF size(floor_history) < 5 THEN
                floor_history := floor_history <- (curr_floor + 1)
            ELSE
                floor_history := tail(floor_history) ^ [curr_floor + 1]
            END

        ELSIF curr_state = moving_down & curr_floor > MIN_FLOOR THEN
            curr_floor := curr_floor - 1 ||
            IF curr_floor - 1 = MIN_FLOOR THEN
                curr_state := rest
            END ||
            IF size(floor_history) < 5 THEN
                floor_history := floor_history <- (curr_floor - 1)
            ELSE
                floor_history := tail(floor_history) ^ [curr_floor - 1]
            END
        END
    END;

    /* Move exactly one floor in the current direction and stop there.
       Used by RequestService for HLR-006 cancellation stops. */
    advance_and_stop =
    PRE
        (curr_state = moving_up & curr_floor < MAX_FLOOR) or
        (curr_state = moving_down & curr_floor > MIN_FLOOR)
    THEN
        IF curr_state = moving_up THEN
            curr_floor := curr_floor + 1 ||
            curr_state := rest ||
            IF size(floor_history) < 5 THEN
                floor_history := floor_history <- (curr_floor + 1)
            ELSE
                floor_history := tail(floor_history) ^ [curr_floor + 1]
            END
        ELSE
            curr_floor := curr_floor - 1 ||
            curr_state := rest ||
            IF size(floor_history) < 5 THEN
                floor_history := floor_history <- (curr_floor - 1)
            ELSE
                floor_history := tail(floor_history) ^ [curr_floor - 1]
            END
        END
    END;

    /* ---------------------------------------------------------
       Query operations
       --------------------------------------------------------- */

    res <-- get_current_floor =
        BEGIN
            res := curr_floor
        END;

    res <-- get_movement_state =
        BEGIN
            res := curr_state
        END;

    res <-- get_direction =
        BEGIN
            IF curr_state = moving_up THEN
                res := up
            ELSIF curr_state = moving_down THEN
                res := down
            ELSE
                res := stop
            END
        END;

    res <-- is_moving =
        BEGIN
            res := bool(curr_state /= rest)
        END;

    res <-- is_stopped =
        BEGIN
            res := bool(curr_state = rest)
        END;

    res <-- get_history_size =
        BEGIN
            res := size(floor_history)
        END;

    res <-- get_last_visited_floor =
        BEGIN
            res := last(floor_history)
        END;

    res <-- get_first_visited_floor =
        BEGIN
            res := first(floor_history)
        END

END