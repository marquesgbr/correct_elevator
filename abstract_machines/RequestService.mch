/* RequestService
 * Author: tomclima
 * Creation date: 11/5/26
 */
MACHINE
    RequestService

SEES
    ElevatorContext

INCLUDES
    CabinState,
    ElevatorRequests,
    CabinCapacity,
    ElevatorMaintenance,
    CabinDoor,
    ElevatorTimers

PROMOTES
    change_direction,
    move_cabin,
    get_current_floor,
    get_movement_state,
    get_direction,
    is_moving,
    is_stopped,

    update_panel_display,
    show_panel_broken,
    step_floor_blink_on,
    step_floor_blink_on_and_show_broken,
    release_floor_and_dir_buttons,
    press_floor_button,
    release_floor_button,
    press_dir_button,
    release_dir_button,
    press_door_button,
    release_door_button,
    clear_door_led_and_display,
    press_floor_button_and_blink_off,
    press_dir_button_and_blink_off,
    press_door_button_and_blink_off,
    complete_pending_off,
    exit_maintenance_display,

    register_internal_request,
    register_up_request,
    register_down_request,

    open_automatically,
    close_automatically,
    open_immediately,
    close_immediately,
    get_door_state,
    is_door_open,
    is_door_closed,

    increase_button_dir_timer,
    increase_button_floor_timer,
    reset_button_dir_timer,
    reset_button_floor_timer,
    reset_all_button_timers,
    reset_open_door_timer_and_clear_broken,
    tick,
    tick_door,
    set_cabin_broken,
    unset_cabin_broken,
    get_button_dir_timer,
    get_button_floor_timer,
    get_door_open_timer,
    is_cabin_broken,

    insert_key,
    enter_maintenance,
    remove_key,
    is_key_inserted,
    is_maintenance_mode,

    has_active_requests,
    has_internal_requests,
    has_up_requests,
    has_down_requests,
    has_requests_in_direction,
    is_request_active,
    is_internal_request_active,
    is_up_request_active,
    is_down_request_active,
    has_pending_floor_blink_on,
    is_dir_button_pressed,
    is_floor_button_pressed,
    is_door_button_pressed,
    get_dir_led,
    get_floor_led,
    get_door_led,
    are_all_leds_inactive,
    get_panel_floor,
    get_panel_direction

CONSTANTS
    NO_REQUEST

PROPERTIES
    NO_REQUEST : INT &
    NO_REQUEST = MIN_FLOOR - 1 &
    NO_REQUEST < MIN_FLOOR

VARIABLES
    curr_active_request,
    sweep_direction,
    stop_at_next_floor_requested

INVARIANT
    sweep_direction : MOVEMENT_DIRECTIONS - {stop} &

    curr_active_request : FLOORS \/ {NO_REQUEST} &

    (curr_active_request /= NO_REQUEST =>
        curr_active_request : (internal_requests \/ up_requests \/ down_requests)) &

    stop_at_next_floor_requested : BOOL &
    (
        stop_at_next_floor_requested = TRUE =>
            curr_active_request = NO_REQUEST
    )

INITIALISATION
    sweep_direction := up ||
    curr_active_request := NO_REQUEST ||
    stop_at_next_floor_requested := FALSE

OPERATIONS

  /*Scan selection*/
    select_next_request =
        PRE
            (internal_requests \/ up_requests \/ down_requests) /= {} &
            curr_active_request = NO_REQUEST &
            stop_at_next_floor_requested = FALSE
        THEN
            ANY
                requests_upwards,
                requests_downwards
            WHERE
                requests_upwards <: FLOORS &
                requests_upwards : FIN(FLOORS) &
                requests_upwards = {req | req : (internal_requests \/ up_requests \/ down_requests) & req >= curr_floor} &
                
                requests_downwards <: FLOORS &
                requests_downwards : FIN(FLOORS) &
                requests_downwards = {req | req : (internal_requests \/ up_requests \/ down_requests) & req <= curr_floor} &
                requests_upwards \/ requests_downwards = (internal_requests \/ up_requests \/ down_requests)
            THEN
                IF sweep_direction = up THEN
                    IF requests_upwards /= {} THEN
                        curr_active_request := min(requests_upwards)
                    ELSIF requests_downwards /= {} THEN
                        curr_active_request := max(requests_downwards) ||
                        sweep_direction := down
                    END
                ELSE
                    IF requests_downwards /= {} THEN
                        curr_active_request := max(requests_downwards)
                    ELSIF requests_upwards /= {} THEN
                        curr_active_request := min(requests_upwards) ||
                        sweep_direction := up
                    END
                END
            END
        END;

    /* Motion primitives. Cabin state and panel display are updated in the
       same operation so the display invariant is preserved. */
    start_moving(ddir) =
        PRE
            ddir : MOVEMENT_DIRECTIONS &
            ddir /= stop &
            curr_state = rest &
            curr_active_request /= NO_REQUEST &
            curr_active_request /= curr_floor &
            stop_at_next_floor_requested = FALSE &
            (ddir = up => curr_floor < MAX_FLOOR) &
            (ddir = down => curr_floor > MIN_FLOOR)
        THEN
            change_direction(ddir) ||
            IF ddir = up THEN
                update_panel_display(curr_floor, panel_dir_up)
            ELSE
                update_panel_display(curr_floor, panel_dir_down)
            END
        END;

    move_one_floor =
        PRE
            ((curr_state = moving_up & curr_floor < MAX_FLOOR) or
             (curr_state = moving_down & curr_floor > MIN_FLOOR)) &
            stop_at_next_floor_requested = FALSE
        THEN
            move_cabin ||
            IF curr_state = moving_up THEN
                IF curr_floor + 1 = MAX_FLOOR THEN
                    update_panel_display(curr_floor + 1, panel_dir_inactive)
                ELSE
                    update_panel_display(curr_floor + 1, panel_dir_up)
                END
            ELSE
                IF curr_floor - 1 = MIN_FLOOR THEN
                    update_panel_display(curr_floor - 1, panel_dir_inactive)
                ELSE
                    update_panel_display(curr_floor - 1, panel_dir_down)
                END
            END
        END;

    stop_cabin =
        PRE
            curr_state /= rest
        THEN
            change_direction(stop) ||
            update_panel_display(curr_floor, panel_dir_inactive)
        END;

    serve_active_request =
        PRE
            curr_active_request /= NO_REQUEST &
            curr_state = rest &
            curr_active_request = curr_floor
        THEN
            serve_floor_requests(curr_active_request) ||
            curr_active_request := NO_REQUEST ||
            stop_at_next_floor_requested := FALSE
        END;

    /* HLR-009: weight updates are only allowed while the cabin is stopped.
       The capacity flag and the internal excess-weight indicator are updated
       in the same operation. */
    add_cabin_weight(ww) =
        PRE
            ww : NAT &
            ww + curr_weight : NAT &
            curr_state = rest &
            door_state = door_open
        THEN
            add_weight(ww) ||
            change_excess_weight(bool(curr_weight + ww > MAX_CAPACITY))
        END;

    remove_cabin_weight(ww) =
        PRE
            ww : NAT &
            ww <= curr_weight &
            curr_weight - ww : NAT &
            curr_state = rest &
            door_state = door_open
        THEN
            remove_weight(ww) ||
            change_excess_weight(bool(curr_weight - ww > MAX_CAPACITY))
        END;

    zero_cabin_weight =
        PRE
            curr_weight > 0 &
            curr_state = rest &
            door_state = door_open
        THEN
            reset_weight ||
            change_excess_weight(FALSE)
        END;

    /* HLR-008: maintenance cycle. Entering maintenance is only possible while
       stopped, cancels all requests, clears their LEDs and displays the
       maintenance warning. */
    insert_maintenance_key =
        PRE
            key_inserted = FALSE
        THEN
            insert_key
        END;

    enter_maintenance_mode =
        PRE
            key_inserted = TRUE &
            maintenance_mode = FALSE &
            curr_state = rest
        THEN
            enter_maintenance ||
            cancel_all_requests_for_maintenance ||
            curr_active_request := NO_REQUEST ||
            stop_at_next_floor_requested := FALSE
        END;

    exit_maintenance_mode =
        PRE
            key_inserted = TRUE &
            curr_state = rest
        THEN
            remove_key ||
            exit_maintenance_display
        END;

    /* Lifecycle operation to be called after the active request has been
       served or cancelled. If the cabin is still moving and no request
       remains, HLR-006 requires it to stop at the next floor. The actual
       stop is performed by stop_at_next_floor when that floor is reached. */
    clear_active_request =
        PRE
            curr_active_request /= NO_REQUEST
        THEN
            curr_active_request := NO_REQUEST ||
            IF curr_state /= rest THEN
                stop_at_next_floor_requested := TRUE
            ELSE
                stop_at_next_floor_requested := FALSE
            END
        END;

    /* HLR-006: move exactly one floor and stop there. The panel display is
       updated with the post-move floor. */
    stop_at_next_floor =
        PRE
            stop_at_next_floor_requested = TRUE &
            curr_state /= rest &
            (curr_state = moving_up => curr_floor < MAX_FLOOR) &
            (curr_state = moving_down => curr_floor > MIN_FLOOR)
        THEN
            advance_and_stop ||
            IF curr_state = moving_up THEN
                update_panel_display(curr_floor + 1, panel_dir_inactive)
            ELSE
                update_panel_display(curr_floor - 1, panel_dir_inactive)
            END ||
            stop_at_next_floor_requested := FALSE
        END;

    cancel_internal_hold(ffloor) =
        PRE
            ffloor : INT &
            ffloor : FLOORS &
            ffloor : internal_requests &
            card(internal_requests) > 1
        THEN
            cancel_internal_by_hold(ffloor) ||
            IF curr_active_request = ffloor THEN
                curr_active_request := NO_REQUEST
            END ||
            IF curr_active_request = ffloor & curr_state /= rest THEN
                stop_at_next_floor_requested := TRUE
            ELSIF curr_active_request = ffloor THEN
                stop_at_next_floor_requested := FALSE
            END
        END;

    cancel_up_hold(ffloor) =
        PRE
            ffloor : INT &
            ffloor : FLOORS &
            ffloor : up_requests
        THEN
            cancel_up_by_hold(ffloor) ||
            IF curr_active_request = ffloor THEN
                curr_active_request := NO_REQUEST
            END ||
            IF curr_active_request = ffloor & curr_state /= rest THEN
                stop_at_next_floor_requested := TRUE
            ELSIF curr_active_request = ffloor THEN
                stop_at_next_floor_requested := FALSE
            END
        END;

    cancel_down_hold(ffloor) =
        PRE
            ffloor : INT &
            ffloor : FLOORS &
            ffloor : down_requests
        THEN
            cancel_down_by_hold(ffloor) ||
            IF curr_active_request = ffloor THEN
                curr_active_request := NO_REQUEST
            END ||
            IF curr_active_request = ffloor & curr_state /= rest THEN
                stop_at_next_floor_requested := TRUE
            ELSIF curr_active_request = ffloor THEN
                stop_at_next_floor_requested := FALSE
            END
        END;

    reject_last_internal_hold(ffloor) =
        PRE
            ffloor : INT &
            ffloor : FLOORS &
            ffloor : internal_requests &
            card(internal_requests) = 1
        THEN
            blink_last_internal_request(ffloor)
        END;

    res <-- get_active_request =
        BEGIN
            res := curr_active_request
        END;

    res <-- get_sweep_direction =
        BEGIN
            res := sweep_direction
        END;

    res <-- should_stop_at_next_floor =
        BEGIN
            res := stop_at_next_floor_requested
        END;

    /* Composite operations used by ElevatorControl. Each is one abstract
       operation, so the caller does not combine several RequestService calls
       in a single parallel substitution. */
    advance_control_time =
        PRE
            cabin_broken = FALSE &
            maintenance_mode = FALSE
        THEN
            tick(
                bool(button_dir_press(1, button_dir_up) = button_press & 1 : up_requests),
                bool(button_dir_press(2, button_dir_up) = button_press & 2 : up_requests),
                bool(button_dir_press(2, button_dir_down) = button_press & 2 : down_requests),
                bool(button_dir_press(3, button_dir_down) = button_press & 3 : down_requests),
                bool(button_floor_press(1) = button_press & 1 : internal_requests),
                bool(button_floor_press(2) = button_press & 2 : internal_requests),
                bool(button_floor_press(3) = button_press & 3 : internal_requests),
                bool(door_state = door_open)
            ) ||
            IF pending_floor_blink_on /= {} &
               door_state = door_open &
               door_open_timer + 1 < DOOR_OPEN_LIMIT &
               door_open_timer + 2 >= DOOR_OPEN_LIMIT THEN
                step_floor_blink_on_and_show_broken
            ELSIF pending_floor_blink_on /= {} THEN
                step_floor_blink_on
            ELSIF door_state = door_open &
                  door_open_timer + 1 < DOOR_OPEN_LIMIT &
                  door_open_timer + 2 >= DOOR_OPEN_LIMIT THEN
                show_panel_broken
            END
        END;

    release_and_reset_buttons =
        BEGIN
            release_floor_and_dir_buttons ||
            reset_all_button_timers
        END;

    enter_maintenance_and_reset =
        PRE
            key_inserted = TRUE &
            maintenance_mode = FALSE &
            curr_state = rest
        THEN
            enter_maintenance ||
            cancel_all_requests_for_maintenance ||
            curr_active_request := NO_REQUEST ||
            stop_at_next_floor_requested := FALSE ||
            reset_all_button_timers
        END;

    release_internal_and_reset(ffloor) =
        PRE
            ffloor : FLOORS
        THEN
            release_floor_button(ffloor) ||
            reset_button_floor_timer(ffloor)
        END;

    release_up_and_reset(ffloor) =
        PRE
            ffloor : MIN_FLOOR..(MAX_FLOOR - 1)
        THEN
            release_dir_button(ffloor, button_dir_up) ||
            reset_button_dir_timer(ffloor, button_dir_up)
        END;

    release_down_and_reset(ffloor) =
        PRE
            ffloor : (MIN_FLOOR + 1)..MAX_FLOOR
        THEN
            release_dir_button(ffloor, button_dir_down) ||
            reset_button_dir_timer(ffloor, button_dir_down)
        END;

    cancel_internal_and_reset(ffloor) =
        PRE
            ffloor : INT &
            ffloor : FLOORS &
            ffloor : internal_requests &
            card(internal_requests) > 1
        THEN
            cancel_internal_by_hold(ffloor) ||
            IF curr_active_request = ffloor THEN
                curr_active_request := NO_REQUEST
            END ||
            IF curr_active_request = ffloor & curr_state /= rest THEN
                stop_at_next_floor_requested := TRUE
            ELSIF curr_active_request = ffloor THEN
                stop_at_next_floor_requested := FALSE
            END ||
            reset_button_floor_timer(ffloor)
        END;

    reject_internal_and_reset(ffloor) =
        PRE
            ffloor : INT &
            ffloor : FLOORS &
            ffloor : internal_requests &
            card(internal_requests) = 1
        THEN
            blink_last_internal_request(ffloor) ||
            reset_button_floor_timer(ffloor)
        END;

    cancel_up_and_reset(ffloor) =
        PRE
            ffloor : INT &
            ffloor : FLOORS &
            ffloor : up_requests
        THEN
            cancel_up_by_hold(ffloor) ||
            IF curr_active_request = ffloor THEN
                curr_active_request := NO_REQUEST
            END ||
            IF curr_active_request = ffloor & curr_state /= rest THEN
                stop_at_next_floor_requested := TRUE
            ELSIF curr_active_request = ffloor THEN
                stop_at_next_floor_requested := FALSE
            END ||
            reset_button_dir_timer(ffloor, button_dir_up)
        END;

    cancel_down_and_reset(ffloor) =
        PRE
            ffloor : INT &
            ffloor : FLOORS &
            ffloor : down_requests
        THEN
            cancel_down_by_hold(ffloor) ||
            IF curr_active_request = ffloor THEN
                curr_active_request := NO_REQUEST
            END ||
            IF curr_active_request = ffloor & curr_state /= rest THEN
                stop_at_next_floor_requested := TRUE
            ELSIF curr_active_request = ffloor THEN
                stop_at_next_floor_requested := FALSE
            END ||
            reset_button_dir_timer(ffloor, button_dir_down)
        END;

    close_door_auto_and_refresh =
        PRE
            maintenance_mode = FALSE &
            door_state = door_open
        THEN
            IF curr_state = moving_up THEN
                close_automatically ||
                reset_open_door_timer_and_clear_broken ||
                update_panel_display(curr_floor, panel_dir_up)
            ELSIF curr_state = moving_down THEN
                close_automatically ||
                reset_open_door_timer_and_clear_broken ||
                update_panel_display(curr_floor, panel_dir_down)
            ELSE
                close_automatically ||
                reset_open_door_timer_and_clear_broken ||
                update_panel_display(curr_floor, panel_dir_inactive)
            END
        END;

    open_door_immediate_and_clear =
        PRE
            curr_state = rest &
            cabin_broken = FALSE &
            maintenance_mode = FALSE &
            door_state = door_closed &
            button_door_press(button_door_open) = button_press
        THEN
            open_immediately ||
            clear_door_led_and_display(button_door_open, curr_floor, panel_dir_inactive)
        END;

    close_door_immediate_and_clear =
        PRE
            curr_state = rest &
            maintenance_mode = FALSE &
            door_state = door_open &
            button_door_press(button_door_close) = button_press
        THEN
            close_immediately ||
            reset_open_door_timer_and_clear_broken ||
            clear_door_led_and_display(button_door_close, curr_floor, panel_dir_inactive)
        END

END
