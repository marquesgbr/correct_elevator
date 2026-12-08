/* ElevatorSubsystems
 *
 * Flat composition facade machine (NO INCLUDES clause) bridging
 * ElevatorControl_i to RequestService, CabinDoor and ElevatorTimers while
 * respecting Atelier B bcomp's IMPORTS + SEES visibility rules (D-08 / D-09).
 */
MACHINE
    ElevatorSubsystems

SEES
    ElevatorContext

CONCRETE_CONSTANTS
    SUB_NO_REQUEST,
    SUB_BUTTON_HOLD_LIMIT,
    SUB_DOOR_OPEN_LIMIT

PROPERTIES
    SUB_NO_REQUEST : INT &
    SUB_NO_REQUEST = MIN_FLOOR - 1 &
    SUB_NO_REQUEST < MIN_FLOOR &
    SUB_BUTTON_HOLD_LIMIT : NAT &
    SUB_BUTTON_HOLD_LIMIT = 3 &
    SUB_DOOR_OPEN_LIMIT : 0..1000 &
    SUB_DOOR_OPEN_LIMIT = 120

VARIABLES
    sub_curr_floor,
    sub_curr_state,
    sub_curr_weight,
    sub_exceeds_capacity,
    sub_key_inserted,
    sub_maintenance_mode,
    sub_door_open,
    sub_cabin_broken,
    sub_door_open_timer,
    sub_button_floor_timer,
    sub_dir_timer_up,
    sub_dir_timer_down,
    sub_internal_requests,
    sub_up_requests,
    sub_down_requests,
    sub_active_request,
    sub_sweep_up,
    sub_stop_at_next,
    sub_floor_pressed,
    sub_dir_up_pressed,
    sub_dir_down_pressed,
    sub_pending_floor_blink_on,
    sub_floor_blink_on_first

INVARIANT
    sub_curr_floor : INT &
    sub_curr_floor >= MIN_FLOOR &
    sub_curr_floor <= MAX_FLOOR &
    sub_curr_floor : FLOORS &

    /* 0 = rest, 1 = moving_up, 2 = moving_down */
    sub_curr_state : 0..2 &
    (sub_curr_floor = MAX_FLOOR => sub_curr_state /= 1) &
    (sub_curr_floor = MIN_FLOOR => sub_curr_state /= 2) &

    sub_curr_weight : NAT &
    sub_exceeds_capacity : BOOL &
    ((sub_curr_weight > MAX_CAPACITY) <=> (sub_exceeds_capacity = TRUE)) &

    sub_key_inserted : BOOL &
    sub_maintenance_mode : BOOL &
    (sub_maintenance_mode = TRUE => sub_key_inserted = TRUE) &

    sub_door_open : BOOL &
    sub_cabin_broken : BOOL &
    sub_door_open_timer : 0..SUB_DOOR_OPEN_LIMIT &
    (sub_door_open_timer >= SUB_DOOR_OPEN_LIMIT => sub_cabin_broken = TRUE) &

    sub_button_floor_timer : FLOORS --> 0..SUB_BUTTON_HOLD_LIMIT &
    sub_dir_timer_up : (MIN_FLOOR..(MAX_FLOOR - 1)) --> 0..SUB_BUTTON_HOLD_LIMIT &
    sub_dir_timer_down : ((MIN_FLOOR + 1)..MAX_FLOOR) --> 0..SUB_BUTTON_HOLD_LIMIT &

    sub_internal_requests : FIN(FLOORS) &
    sub_internal_requests <: FLOORS &
    sub_up_requests : FIN(MIN_FLOOR..(MAX_FLOOR - 1)) &
    sub_up_requests <: MIN_FLOOR..(MAX_FLOOR - 1) &
    sub_down_requests : FIN((MIN_FLOOR + 1)..MAX_FLOOR) &
    sub_down_requests <: (MIN_FLOOR + 1)..MAX_FLOOR &

    sub_active_request : INT &
    sub_active_request : FLOORS \/ {SUB_NO_REQUEST} &
    (sub_active_request /= SUB_NO_REQUEST =>
        sub_active_request : (sub_internal_requests \/ sub_up_requests \/ sub_down_requests)) &

    sub_sweep_up : BOOL &
    sub_stop_at_next : BOOL &
    (sub_stop_at_next = TRUE => sub_active_request = SUB_NO_REQUEST) &

    sub_floor_pressed : FIN(FLOORS) &
    sub_dir_up_pressed : FIN(MIN_FLOOR..(MAX_FLOOR - 1)) &
    sub_dir_down_pressed : FIN((MIN_FLOOR + 1)..MAX_FLOOR) &

    sub_pending_floor_blink_on : FIN(FLOORS) &
    sub_floor_blink_on_first : FIN(FLOORS) &
    sub_floor_blink_on_first <: sub_pending_floor_blink_on

ASSERTIONS
    dom(sub_button_floor_timer) = FLOORS &
    dom(sub_dir_timer_up) = MIN_FLOOR..(MAX_FLOOR - 1) &
    dom(sub_dir_timer_down) = (MIN_FLOOR + 1)..MAX_FLOOR &
    sub_dir_up_pressed <: MIN_FLOOR..(MAX_FLOOR - 1) &
    sub_dir_down_pressed <: (MIN_FLOOR + 1)..MAX_FLOOR &
    sub_floor_pressed <: FLOORS

INITIALISATION
    sub_curr_floor := MIN_FLOOR ||
    sub_curr_state := 0 ||
    sub_curr_weight := 0 ||
    sub_exceeds_capacity := FALSE ||
    sub_key_inserted := FALSE ||
    sub_maintenance_mode := FALSE ||
    sub_door_open := TRUE ||
    sub_cabin_broken := FALSE ||
    sub_door_open_timer := 0 ||
    sub_button_floor_timer := FLOORS * {0} ||
    sub_dir_timer_up := (MIN_FLOOR..(MAX_FLOOR - 1)) * {0} ||
    sub_dir_timer_down := ((MIN_FLOOR + 1)..MAX_FLOOR) * {0} ||
    sub_internal_requests := {} ||
    sub_up_requests := {} ||
    sub_down_requests := {} ||
    sub_active_request := SUB_NO_REQUEST ||
    sub_sweep_up := TRUE ||
    sub_stop_at_next := FALSE ||
    sub_floor_pressed := {} ||
    sub_dir_up_pressed := {} ||
    sub_dir_down_pressed := {} ||
    sub_pending_floor_blink_on := {} ||
    sub_floor_blink_on_first := {}

OPERATIONS

    /* ---------------------------------------------------------
       Read-only queries
       --------------------------------------------------------- */

    res <-- sub_is_maintenance_mode =
    BEGIN
        res := sub_maintenance_mode
    END;

    res <-- sub_is_cabin_broken =
    BEGIN
        res := sub_cabin_broken
    END;

    res <-- sub_get_button_floor_timer(ffloor) =
    PRE
        ffloor : INT &
        ffloor : FLOORS
    THEN
        res := sub_button_floor_timer(ffloor)
    END;

    res <-- sub_get_button_dir_timer(ffloor, ddir) =
    PRE
        ffloor : INT &
        ffloor : FLOORS &
        ddir : BUTTON_DIR_OPTIONS &
        (ddir = button_dir_up => ffloor : MIN_FLOOR..(MAX_FLOOR - 1)) &
        (ddir = button_dir_down => ffloor : (MIN_FLOOR + 1)..MAX_FLOOR)
    THEN
        IF ddir = button_dir_up THEN
            res := sub_dir_timer_up(ffloor)
        ELSE
            res := sub_dir_timer_down(ffloor)
        END
    END;

    /* ---------------------------------------------------------
       Display & Timers
       --------------------------------------------------------- */

    sub_refresh_display =
    PRE
        sub_cabin_broken = FALSE
    THEN
        skip
    END;

    sub_advance_time_step =
    PRE
        sub_cabin_broken = FALSE &
        sub_maintenance_mode = FALSE
    THEN
        sub_dir_timer_up :=
            sub_dir_timer_up <+
            %ff.(ff : {xx | xx : MIN_FLOOR..(MAX_FLOOR - 1) &
                            xx : sub_dir_up_pressed &
                            xx : sub_up_requests &
                            sub_dir_timer_up(xx) < SUB_BUTTON_HOLD_LIMIT} |
                 sub_dir_timer_up(ff) + 1) ||
        sub_dir_timer_down :=
            sub_dir_timer_down <+
            %ff.(ff : {xx | xx : (MIN_FLOOR + 1)..MAX_FLOOR &
                            xx : sub_dir_down_pressed &
                            xx : sub_down_requests &
                            sub_dir_timer_down(xx) < SUB_BUTTON_HOLD_LIMIT} |
                 sub_dir_timer_down(ff) + 1) ||
        sub_button_floor_timer :=
            sub_button_floor_timer <+
            %ff.(ff : {xx | xx : FLOORS &
                            xx : sub_floor_pressed &
                            xx : sub_internal_requests &
                            sub_button_floor_timer(xx) < SUB_BUTTON_HOLD_LIMIT} |
                 sub_button_floor_timer(ff) + 1) ||
        IF sub_door_open = TRUE & sub_door_open_timer < SUB_DOOR_OPEN_LIMIT THEN
            sub_door_open_timer := sub_door_open_timer + 1 ||
            IF sub_door_open_timer + 1 >= SUB_DOOR_OPEN_LIMIT THEN
                sub_cabin_broken := TRUE
            END
        END ||
        IF sub_pending_floor_blink_on /= {} THEN
            sub_pending_floor_blink_on := sub_floor_blink_on_first ||
            sub_floor_blink_on_first := {}
        END
    END;

    sub_advance_broken_time =
    BEGIN
        sub_floor_pressed := {} ||
        sub_dir_up_pressed := {} ||
        sub_dir_down_pressed := {} ||
        sub_button_floor_timer := FLOORS * {0} ||
        sub_dir_timer_up := (MIN_FLOOR..(MAX_FLOOR - 1)) * {0} ||
        sub_dir_timer_down := ((MIN_FLOOR + 1)..MAX_FLOOR) * {0}
    END;

    /* ---------------------------------------------------------
       Request Dispatch & Travel
       --------------------------------------------------------- */

    sub_select_request =
    PRE
        (sub_internal_requests \/ sub_up_requests \/ sub_down_requests) /= {} &
        sub_active_request = SUB_NO_REQUEST &
        sub_stop_at_next = FALSE
    THEN
        ANY
            requests_upwards,
            requests_downwards
        WHERE
            requests_upwards <: FLOORS &
            requests_upwards : FIN(FLOORS) &
            requests_upwards = {req | req : (sub_internal_requests \/ sub_up_requests \/ sub_down_requests) & req >= sub_curr_floor} &
            requests_downwards <: FLOORS &
            requests_downwards : FIN(FLOORS) &
            requests_downwards = {req | req : (sub_internal_requests \/ sub_up_requests \/ sub_down_requests) & req <= sub_curr_floor} &
            requests_upwards \/ requests_downwards = (sub_internal_requests \/ sub_up_requests \/ sub_down_requests)
        THEN
            IF sub_sweep_up = TRUE THEN
                IF requests_upwards /= {} THEN
                    sub_active_request := min(requests_upwards)
                ELSIF requests_downwards /= {} THEN
                    sub_active_request := max(requests_downwards) ||
                    sub_sweep_up := FALSE
                END
            ELSE
                IF requests_downwards /= {} THEN
                    sub_active_request := max(requests_downwards)
                ELSIF requests_upwards /= {} THEN
                    sub_active_request := min(requests_upwards) ||
                    sub_sweep_up := TRUE
                END
            END
        END
    END;

    sub_start_travel =
    PRE
        sub_active_request /= SUB_NO_REQUEST &
        sub_active_request /= sub_curr_floor &
        sub_stop_at_next = FALSE &
        sub_curr_state = 0
    THEN
        IF sub_active_request > sub_curr_floor THEN
            sub_curr_state := 1
        ELSE
            sub_curr_state := 2
        END
    END;

    sub_move_travel =
    PRE
        ((sub_curr_state = 1 & sub_curr_floor < MAX_FLOOR) or
         (sub_curr_state = 2 & sub_curr_floor > MIN_FLOOR)) &
        sub_stop_at_next = FALSE
    THEN
        IF sub_curr_state = 1 THEN
            sub_curr_floor := sub_curr_floor + 1 ||
            IF sub_curr_floor + 1 = MAX_FLOOR THEN
                sub_curr_state := 0
            END
        ELSE
            sub_curr_floor := sub_curr_floor - 1 ||
            IF sub_curr_floor - 1 = MIN_FLOOR THEN
                sub_curr_state := 0
            END
        END
    END;

    sub_stop_at_target =
    PRE
        sub_curr_state /= 0
    THEN
        sub_curr_state := 0
    END;

    sub_serve_target =
    PRE
        sub_active_request /= SUB_NO_REQUEST &
        sub_curr_state = 0 &
        sub_active_request = sub_curr_floor
    THEN
        sub_internal_requests := sub_internal_requests - {sub_active_request} ||
        sub_up_requests := sub_up_requests - {sub_active_request} ||
        sub_down_requests := sub_down_requests - {sub_active_request} ||
        sub_pending_floor_blink_on := sub_pending_floor_blink_on - {sub_active_request} ||
        sub_floor_blink_on_first := sub_floor_blink_on_first - {sub_active_request} ||
        sub_active_request := SUB_NO_REQUEST ||
        sub_stop_at_next := FALSE
    END;

    sub_advance_to_cancellation_stop =
    PRE
        sub_stop_at_next = TRUE &
        sub_curr_state /= 0 &
        (sub_curr_state = 1 => sub_curr_floor < MAX_FLOOR) &
        (sub_curr_state = 2 => sub_curr_floor > MIN_FLOOR)
    THEN
        IF sub_curr_state = 1 THEN
            sub_curr_floor := sub_curr_floor + 1 ||
            sub_curr_state := 0
        ELSE
            sub_curr_floor := sub_curr_floor - 1 ||
            sub_curr_state := 0
        END ||
        sub_stop_at_next := FALSE
    END;

    /* ---------------------------------------------------------
       Weight Management
       --------------------------------------------------------- */

    sub_add_weight(ww) =
    PRE
        ww : NAT &
        ww + sub_curr_weight : NAT &
        sub_curr_state = 0 &
        sub_door_open = TRUE
    THEN
        sub_curr_weight := sub_curr_weight + ww ||
        sub_exceeds_capacity := bool(sub_curr_weight + ww > MAX_CAPACITY)
    END;

    sub_remove_weight(ww) =
    PRE
        ww : NAT &
        ww <= sub_curr_weight &
        sub_curr_weight - ww : NAT &
        sub_curr_state = 0 &
        sub_door_open = TRUE
    THEN
        sub_curr_weight := sub_curr_weight - ww ||
        sub_exceeds_capacity := bool(sub_curr_weight - ww > MAX_CAPACITY)
    END;

    sub_zero_weight =
    PRE
        sub_curr_weight > 0 &
        sub_curr_state = 0 &
        sub_door_open = TRUE
    THEN
        sub_curr_weight := 0 ||
        sub_exceeds_capacity := FALSE
    END;

    /* ---------------------------------------------------------
       Maintenance
       --------------------------------------------------------- */

    sub_insert_key =
    PRE
        sub_key_inserted = FALSE
    THEN
        sub_key_inserted := TRUE
    END;

    sub_start_maintenance =
    PRE
        sub_key_inserted = TRUE &
        sub_maintenance_mode = FALSE &
        sub_curr_state = 0
    THEN
        sub_maintenance_mode := TRUE ||
        sub_internal_requests := {} ||
        sub_up_requests := {} ||
        sub_down_requests := {} ||
        sub_active_request := SUB_NO_REQUEST ||
        sub_stop_at_next := FALSE ||
        sub_floor_pressed := {} ||
        sub_dir_up_pressed := {} ||
        sub_dir_down_pressed := {} ||
        sub_pending_floor_blink_on := {} ||
        sub_floor_blink_on_first := {} ||
        sub_button_floor_timer := FLOORS * {0} ||
        sub_dir_timer_up := (MIN_FLOOR..(MAX_FLOOR - 1)) * {0} ||
        sub_dir_timer_down := ((MIN_FLOOR + 1)..MAX_FLOOR) * {0}
    END;

    sub_stop_maintenance =
    PRE
        sub_key_inserted = TRUE &
        sub_curr_state = 0
    THEN
        sub_key_inserted := FALSE ||
        sub_maintenance_mode := FALSE ||
        sub_floor_pressed := {} ||
        sub_dir_up_pressed := {} ||
        sub_dir_down_pressed := {} ||
        sub_pending_floor_blink_on := {} ||
        sub_floor_blink_on_first := {}
    END;

    sub_advance_maintenance_time =
    PRE
        sub_maintenance_mode = TRUE
    THEN
        skip
    END;

    /* ---------------------------------------------------------
       Buttons, Requests & Hold Cancellations
       --------------------------------------------------------- */

    sub_press_internal(ffloor) =
    PRE
        ffloor : INT &
        ffloor : FLOORS
    THEN
        sub_floor_pressed := sub_floor_pressed \/ {ffloor} ||
        IF sub_maintenance_mode = TRUE THEN
            sub_pending_floor_blink_on := sub_pending_floor_blink_on - {ffloor} ||
            sub_floor_blink_on_first := sub_floor_blink_on_first - {ffloor}
        END
    END;

    sub_register_internal(ffloor) =
    PRE
        ffloor : INT &
        ffloor : FLOORS
    THEN
        sub_internal_requests := sub_internal_requests \/ {ffloor} ||
        sub_pending_floor_blink_on := sub_pending_floor_blink_on - {ffloor} ||
        sub_floor_blink_on_first := sub_floor_blink_on_first - {ffloor}
    END;

    sub_release_internal(ffloor) =
    PRE
        ffloor : INT &
        ffloor : FLOORS
    THEN
        sub_floor_pressed := sub_floor_pressed - {ffloor} ||
        sub_button_floor_timer(ffloor) := 0
    END;

    sub_press_up(ffloor) =
    PRE
        ffloor : INT &
        ffloor : MIN_FLOOR..(MAX_FLOOR - 1)
    THEN
        sub_dir_up_pressed := sub_dir_up_pressed \/ {ffloor}
    END;

    sub_register_up(ffloor) =
    PRE
        ffloor : INT &
        ffloor : MIN_FLOOR..(MAX_FLOOR - 1)
    THEN
        sub_up_requests := sub_up_requests \/ {ffloor}
    END;

    sub_release_up(ffloor) =
    PRE
        ffloor : INT &
        ffloor : MIN_FLOOR..(MAX_FLOOR - 1)
    THEN
        sub_dir_up_pressed := sub_dir_up_pressed - {ffloor} ||
        sub_dir_timer_up(ffloor) := 0
    END;

    sub_press_down(ffloor) =
    PRE
        ffloor : INT &
        ffloor : (MIN_FLOOR + 1)..MAX_FLOOR
    THEN
        sub_dir_down_pressed := sub_dir_down_pressed \/ {ffloor}
    END;

    sub_register_down(ffloor) =
    PRE
        ffloor : INT &
        ffloor : (MIN_FLOOR + 1)..MAX_FLOOR
    THEN
        sub_down_requests := sub_down_requests \/ {ffloor}
    END;

    sub_release_down(ffloor) =
    PRE
        ffloor : INT &
        ffloor : (MIN_FLOOR + 1)..MAX_FLOOR
    THEN
        sub_dir_down_pressed := sub_dir_down_pressed - {ffloor} ||
        sub_dir_timer_down(ffloor) := 0
    END;

    sub_cancel_internal_by_time(ffloor) =
    PRE
        ffloor : INT &
        ffloor : sub_internal_requests &
        card(sub_internal_requests) > 1
    THEN
        sub_internal_requests := sub_internal_requests - {ffloor} ||
        sub_pending_floor_blink_on := sub_pending_floor_blink_on - {ffloor} ||
        sub_floor_blink_on_first := sub_floor_blink_on_first - {ffloor} ||
        IF sub_active_request = ffloor THEN
            sub_active_request := SUB_NO_REQUEST
        END ||
        IF sub_active_request = ffloor & sub_curr_state /= 0 THEN
            sub_stop_at_next := TRUE
        ELSIF sub_active_request = ffloor THEN
            sub_stop_at_next := FALSE
        END ||
        sub_button_floor_timer(ffloor) := 0
    END;

    sub_reject_last_internal_by_time(ffloor) =
    PRE
        ffloor : INT &
        ffloor : sub_internal_requests &
        card(sub_internal_requests) = 1
    THEN
        sub_pending_floor_blink_on := sub_pending_floor_blink_on \/ {ffloor} ||
        sub_floor_blink_on_first := sub_floor_blink_on_first \/ {ffloor} ||
        sub_button_floor_timer(ffloor) := 0
    END;

    sub_cancel_up_by_time(ffloor) =
    PRE
        ffloor : INT &
        ffloor : sub_up_requests
    THEN
        sub_up_requests := sub_up_requests - {ffloor} ||
        IF sub_active_request = ffloor THEN
            sub_active_request := SUB_NO_REQUEST
        END ||
        IF sub_active_request = ffloor & sub_curr_state /= 0 THEN
            sub_stop_at_next := TRUE
        ELSIF sub_active_request = ffloor THEN
            sub_stop_at_next := FALSE
        END ||
        sub_dir_timer_up(ffloor) := 0
    END;

    sub_cancel_down_by_time(ffloor) =
    PRE
        ffloor : INT &
        ffloor : sub_down_requests
    THEN
        sub_down_requests := sub_down_requests - {ffloor} ||
        IF sub_active_request = ffloor THEN
            sub_active_request := SUB_NO_REQUEST
        END ||
        IF sub_active_request = ffloor & sub_curr_state /= 0 THEN
            sub_stop_at_next := TRUE
        ELSIF sub_active_request = ffloor THEN
            sub_stop_at_next := FALSE
        END ||
        sub_dir_timer_down(ffloor) := 0
    END;

    /* ---------------------------------------------------------
       Door Buttons & Door Operations
       --------------------------------------------------------- */

    sub_press_door(is_open_btn) =
    PRE
        is_open_btn : BOOL
    THEN
        skip
    END;

    sub_release_door(is_open_btn) =
    PRE
        is_open_btn : BOOL
    THEN
        skip
    END;

    sub_open_door_automatically =
    PRE
        sub_curr_state = 0 &
        sub_door_open = FALSE
    THEN
        sub_door_open := TRUE
    END;

    sub_close_door_automatically =
    PRE
        sub_door_open = TRUE
    THEN
        sub_door_open := FALSE ||
        sub_door_open_timer := 0 ||
        sub_cabin_broken := FALSE
    END;

    sub_open_door_immediately =
    PRE
        sub_curr_state = 0 &
        sub_door_open = FALSE
    THEN
        sub_door_open := TRUE
    END;

    sub_close_door_immediately =
    PRE
        sub_curr_state = 0 &
        sub_door_open = TRUE
    THEN
        sub_door_open := FALSE ||
        sub_door_open_timer := 0 ||
        sub_cabin_broken := FALSE
    END

END
