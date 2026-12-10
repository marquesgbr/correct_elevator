/*
 * main.c — End-to-end C99 simulation consuming the Atelier B B0->C modules in code/.
 *
 * Scenarios verified (with C runtime assertions):
 *   1. Multi-floor SCAN travel & service (HLR-001, HLR-003, HLR-004, HLR-010)
 *   2. Cabin weight limit & excess-weight indicator (HLR-009)
 *   3. Button hold cancellation & last-internal-request blink rejection (HLR-005)
 *   4. Maintenance key cycle, request cancellation & blink-off (HLR-008)
 *   5. Door-open 120-tick timeout / broken-elevator latch & recovery (HLR-007)
 *   6. Immediate door open/close button commands (HLR-003)
 */

#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "ElevatorContext.h"
#include "ElevatorControl.h"
#include "CabinState.h"
#include "CabinDoor.h"
#include "CabinCapacity.h"
#include "ElevatorMaintenance.h"
#include "ElevatorPanels.h"
#include "ElevatorRequests.h"
#include "ElevatorTimers.h"
#include "RequestService.h"

static void register_and_release_internal(int32_t floor)
{
    ElevatorControl__press_internal(floor);
    ElevatorControl__register_internal(floor);
    ElevatorControl__release_internal(floor);
}

static void register_and_release_up(int32_t floor)
{
    ElevatorControl__press_up(floor);
    ElevatorControl__register_up(floor);
    ElevatorControl__release_up(floor);
}

static void scenario_1_scan_travel(void)
{
    int32_t floor = 0;
    int32_t active_req = 0;
    int32_t hist_sz = 0;
    int32_t hist_first = 0;
    int32_t hist_last = 0;
    CabinState__CABIN_STATES st = CabinState__rest;
    ElevatorPanels__PANEL_DIR_STATES pdir = ElevatorPanels__panel_dir_inactive;
    ElevatorPanels__BUTTON_LED_STATES led = ElevatorPanels__button_led_inactive;
    bool flag = false;

    printf("[Scenario 1] Multi-floor SCAN travel & service...\n");

    register_and_release_internal(3);
    register_and_release_up(2);

    ElevatorRequests__is_internal_requested(3, &flag);
    assert(flag == true);
    ElevatorRequests__is_up_requested(2, &flag);
    assert(flag == true);
    ElevatorPanels__get_floor_led(3, &led);
    assert(led == ElevatorPanels__button_led_active);
    ElevatorPanels__get_dir_led(2, ElevatorContext__button_dir_up, &led);
    assert(led == ElevatorPanels__button_led_active);

    ElevatorControl__close_door_automatically();
    CabinDoor__is_door_closed(&flag);
    assert(flag == true);
    ElevatorControl__advance_time();

    ElevatorControl__select_request();
    RequestService__get_active_request(&active_req);
    assert(active_req == 2);

    ElevatorControl__start_travel();
    CabinState__get_movement_state(&st);
    assert(st == CabinState__moving_up);
    ElevatorPanels__get_panel_direction(&pdir);
    assert(pdir == ElevatorPanels__panel_dir_up);

    ElevatorControl__move_travel();
    CabinState__get_current_floor(&floor);
    assert(floor == 2);
    CabinState__get_history_size(&hist_sz);
    CabinState__get_first_visited_floor(&hist_first);
    CabinState__get_last_visited_floor(&hist_last);
    assert(hist_sz == 2 && hist_first == 1 && hist_last == 2);

    ElevatorControl__stop_at_target();
    CabinState__get_movement_state(&st);
    assert(st == CabinState__rest);
    ElevatorControl__serve_target();

    ElevatorRequests__is_up_requested(2, &flag);
    assert(flag == false);
    ElevatorPanels__get_dir_led(2, ElevatorContext__button_dir_up, &led);
    assert(led == ElevatorPanels__button_led_inactive);

    ElevatorControl__open_door_automatically();
    CabinDoor__is_door_open(&flag);
    assert(flag == true);
    ElevatorControl__advance_time();
    ElevatorControl__close_door_automatically();

    ElevatorControl__select_request();
    RequestService__get_active_request(&active_req);
    assert(active_req == 3);

    ElevatorControl__start_travel();
    ElevatorControl__move_travel();
    CabinState__get_current_floor(&floor);
    CabinState__get_movement_state(&st);
    assert(floor == 3);
    assert(st == CabinState__rest);
    CabinState__get_history_size(&hist_sz);
    CabinState__get_first_visited_floor(&hist_first);
    CabinState__get_last_visited_floor(&hist_last);
    assert(hist_sz == 3 && hist_first == 1 && hist_last == 3);

    ElevatorControl__serve_target();
    ElevatorRequests__is_internal_requested(3, &flag);
    assert(flag == false);
    ElevatorControl__open_door_automatically();
    ElevatorControl__advance_time();

    printf("  -> OK (floor=%d, all requests served)\n", floor);
}

static void scenario_2_overweight(void)
{
    bool overweight = false;
    bool indicator = false;
    bool can_move = true;

    printf("[Scenario 2] Cabin weight limit & excess-weight indicator...\n");

    ElevatorControl__add_passenger_weight(300);
    CabinCapacity__is_overweight(&overweight);
    assert(overweight == false);

    ElevatorControl__add_passenger_weight(200);
    CabinCapacity__is_overweight(&overweight);
    CabinCapacity__can_move(&can_move);
    ElevatorPanels__is_excess_weight_on(&indicator);
    assert(overweight == true);
    assert(can_move == false);
    assert(indicator == true);

    ElevatorControl__remove_passenger_weight(200);
    CabinCapacity__is_overweight(&overweight);
    ElevatorPanels__is_excess_weight_on(&indicator);
    assert(overweight == false);
    assert(indicator == false);

    ElevatorControl__zero_weight();
    CabinCapacity__can_move(&can_move);
    assert(can_move == true);

    printf("  -> OK (overweight latched and cleared)\n");
}

static void scenario_3_hold_cancellation_and_last_rejection(void)
{
    int32_t tmr = 0;
    bool flag = false;
    ElevatorPanels__BUTTON_LED_STATES led = ElevatorPanels__button_led_inactive;

    printf("[Scenario 3] Hold cancellation (3 ticks) & last-request rejection...\n");

    register_and_release_internal(1);

    ElevatorControl__press_internal(2);
    ElevatorControl__register_internal(2);

    /* 3 ticks reach BUTTON_HOLD_LIMIT; 4th tick publishes floor_button_unprocessed */
    for (int i = 0; i < 4; i++) {
        ElevatorControl__advance_time();
    }
    ElevatorTimers__get_button_floor_timer(2, &tmr);
    assert(tmr == ElevatorTimers__BUTTON_HOLD_LIMIT);

    ElevatorControl__cancel_internal_by_time(2);
    ElevatorControl__release_internal(2);
    ElevatorRequests__is_internal_requested(2, &flag);
    assert(flag == false);

    /* Hold remaining floor 1 for 3 ticks and attempt hold cancellation -> rejected + blink */
    ElevatorControl__press_internal(1);
    ElevatorControl__register_internal(1);
    for (int i = 0; i < 3; i++) {
        ElevatorControl__advance_time();
    }
    ElevatorTimers__get_button_floor_timer(1, &tmr);
    assert(tmr == ElevatorTimers__BUTTON_HOLD_LIMIT);

    ElevatorControl__reject_last_internal_by_time(1);
    ElevatorControl__release_internal(1);

    ElevatorRequests__is_internal_requested(1, &flag);
    assert(flag == true);
    ElevatorPanels__get_floor_led(1, &led);
    assert(led == ElevatorPanels__button_led_blinking);

    /* Complete 2-tick blink-on sequence -> LED returns to steady active */
    ElevatorControl__advance_time();
    ElevatorControl__advance_time();
    ElevatorPanels__get_floor_led(1, &led);
    assert(led == ElevatorPanels__button_led_active);

    printf("  -> OK (floor 2 cancelled, last internal floor 1 blinked and kept active)\n");
}

static void scenario_4_maintenance(void)
{
    bool flag = false;
    ElevatorPanels__BUTTON_LED_STATES led = ElevatorPanels__button_led_inactive;

    printf("[Scenario 4] Maintenance mode & blink-off rejection...\n");

    ElevatorControl__insert_key_event();
    ElevatorMaintenance__is_key_inserted(&flag);
    assert(flag == true);

    ElevatorControl__start_maintenance();
    ElevatorMaintenance__is_maintenance_mode(&flag);
    assert(flag == true);
    ElevatorRequests__has_active_requests(&flag);
    assert(flag == false);
    ElevatorPanels__are_all_leds_inactive(&flag);
    assert(flag == true);

    ElevatorControl__press_internal(2);
    ElevatorControl__release_internal(2);
    ElevatorPanels__get_floor_led(2, &led);
    assert(led == ElevatorPanels__button_led_blinking);
    ElevatorRequests__is_internal_requested(2, &flag);
    assert(flag == false);

    ElevatorControl__advance_maintenance_time();
    ElevatorControl__advance_maintenance_time();
    ElevatorPanels__get_floor_led(2, &led);
    assert(led == ElevatorPanels__button_led_inactive);

    ElevatorControl__stop_maintenance();
    ElevatorMaintenance__is_maintenance_mode(&flag);
    assert(flag == false);
    ElevatorMaintenance__is_key_inserted(&flag);
    assert(flag == false);

    printf("  -> OK (maintenance cycle completed cleanly)\n");
}

static void scenario_5_broken_timeout_and_recovery(void)
{
    int32_t dtimer = 0;
    bool broken = false;
    bool closed = false;
    ElevatorPanels__PANEL_DIR_STATES pdir = ElevatorPanels__panel_dir_inactive;

    printf("[Scenario 5] Door-open timeout (120 ticks) & broken-state recovery...\n");

    ElevatorTimers__is_cabin_broken(&broken);
    while (!broken) {
        ElevatorControl__advance_time();
        ElevatorTimers__is_cabin_broken(&broken);
    }

    ElevatorTimers__get_door_open_timer(&dtimer);
    ElevatorPanels__get_panel_direction(&pdir);
    assert(dtimer == ElevatorTimers__DOOR_OPEN_LIMIT);
    assert(broken == true);
    assert(pdir == ElevatorPanels__panel_dir_broken_elevator);

    ElevatorControl__close_door_automatically();
    CabinDoor__is_door_closed(&closed);
    ElevatorTimers__is_cabin_broken(&broken);
    ElevatorTimers__get_door_open_timer(&dtimer);
    ElevatorPanels__get_panel_direction(&pdir);
    assert(closed == true);
    assert(broken == false);
    assert(dtimer == 0);
    assert(pdir == ElevatorPanels__panel_dir_inactive);

    ElevatorControl__advance_time();

    printf("  -> OK (broken latched at %d ticks and cleared on door close)\n",
           ElevatorTimers__DOOR_OPEN_LIMIT);
}

static void scenario_6_immediate_door(void)
{
    bool flag = false;
    ElevatorPanels__BUTTON_LED_STATES led = ElevatorPanels__button_led_active;

    printf("[Scenario 6] Immediate door open/close commands...\n");

    ElevatorControl__press_door(ElevatorControl__button_door_open);
    ElevatorControl__open_door_immediately();
    CabinDoor__is_door_open(&flag);
    assert(flag == true);
    ElevatorPanels__get_door_led(ElevatorPanels__button_door_open, &led);
    assert(led == ElevatorPanels__button_led_inactive);
    ElevatorControl__release_door(ElevatorControl__button_door_open);

    ElevatorControl__advance_time();

    ElevatorControl__press_door(ElevatorControl__button_door_close);
    ElevatorControl__close_door_immediately();
    CabinDoor__is_door_closed(&flag);
    assert(flag == true);
    ElevatorPanels__get_door_led(ElevatorPanels__button_door_close, &led);
    assert(led == ElevatorPanels__button_led_inactive);
    ElevatorControl__release_door(ElevatorControl__button_door_close);

    printf("  -> OK (immediate open/close verified)\n");
}

static void scenario_7_floor_history(void)
{
    int32_t floor = 0;
    int32_t hist_sz = 0;
    int32_t hist_first = 0;
    int32_t hist_last = 0;

    printf("[Scenario 7] Floor history sliding window (seq of last 5 floors)...\n");

    /* Currently at floor 3 with history [1, 2, 3]. Travel down to floor 1 (adds 2, 1 => [1,2,3,2,1]). */
    register_and_release_internal(1);
    ElevatorControl__select_request();
    ElevatorControl__start_travel();
    ElevatorControl__move_travel();
    ElevatorControl__move_travel();
    CabinState__get_current_floor(&floor);
    assert(floor == 1);
    ElevatorControl__stop_at_target();
    ElevatorControl__serve_target();
    CabinState__get_history_size(&hist_sz);
    CabinState__get_first_visited_floor(&hist_first);
    CabinState__get_last_visited_floor(&hist_last);
    assert(hist_sz == 5 && hist_first == 1 && hist_last == 1);

    /* Travel up to floor 2: sliding window shifts [1,2,3,2,1] -> [2,3,2,1,2]. */
    register_and_release_internal(2);
    ElevatorControl__select_request();
    ElevatorControl__start_travel();
    ElevatorControl__move_travel();
    CabinState__get_current_floor(&floor);
    assert(floor == 2);
    ElevatorControl__stop_at_target();
    ElevatorControl__serve_target();
    CabinState__get_history_size(&hist_sz);
    CabinState__get_first_visited_floor(&hist_first);
    CabinState__get_last_visited_floor(&hist_last);
    assert(hist_sz == 5 && hist_first == 2 && hist_last == 2);

    printf("  -> OK (size=%d, first=%d, last=%d)\n", hist_sz, hist_first, hist_last);
}

int main(void)
{
    printf("=== correct_elevator B0-generated Simulation ===\n");
    ElevatorContext__INITIALISATION();
    ElevatorControl__INITIALISATION();

    scenario_1_scan_travel();
    scenario_2_overweight();
    scenario_3_hold_cancellation_and_last_rejection();
    scenario_4_maintenance();
    scenario_5_broken_timeout_and_recovery();
    scenario_6_immediate_door();
    scenario_7_floor_history();

    printf("RAN ALL SCENARIOS\n");
    return 0;
}
