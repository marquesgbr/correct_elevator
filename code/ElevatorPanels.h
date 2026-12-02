#ifndef _ElevatorPanels_h
#define _ElevatorPanels_h

#include <stdint.h>
#include <stdbool.h>
/* Clause SEES */
#include "ElevatorContext.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


/* Clause SETS */
typedef enum
{
    ElevatorPanels__panel_dir_inactive,
    ElevatorPanels__panel_dir_up,
    ElevatorPanels__panel_dir_down,
    ElevatorPanels__panel_dir_broken_elevator
    
} ElevatorPanels__PANEL_DIR_STATES;
#define ElevatorPanels__PANEL_DIR_STATES__max 4
typedef enum
{
    ElevatorPanels__button_door_close,
    ElevatorPanels__button_door_open
    
} ElevatorPanels__BUTTON_DOOR_OPTIONS;
#define ElevatorPanels__BUTTON_DOOR_OPTIONS__max 2
typedef enum
{
    ElevatorPanels__button_led_active,
    ElevatorPanels__button_led_inactive,
    ElevatorPanels__button_led_blinking
    
} ElevatorPanels__BUTTON_LED_STATES;
#define ElevatorPanels__BUTTON_LED_STATES__max 3
typedef enum
{
    ElevatorPanels__button_press,
    ElevatorPanels__button_released
    
} ElevatorPanels__BUTTON_PRESS_STATES;
#define ElevatorPanels__BUTTON_PRESS_STATES__max 2

/* Clause CONCRETE_CONSTANTS */
/* Basic constants */
/* Array and record constants */

/* Clause CONCRETE_VARIABLES */

extern void ElevatorPanels__INITIALISATION(void);

/* Clause OPERATIONS */

extern void ElevatorPanels__press_dir_button(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir);
extern void ElevatorPanels__release_dir_button(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir);
extern void ElevatorPanels__press_floor_button(int32_t ffloor);
extern void ElevatorPanels__release_floor_button(int32_t ffloor);
extern void ElevatorPanels__press_door_button(ElevatorPanels__BUTTON_DOOR_OPTIONS dbutton);
extern void ElevatorPanels__release_door_button(ElevatorPanels__BUTTON_DOOR_OPTIONS dbutton);
extern void ElevatorPanels__press_floor_button_and_blink_off(int32_t ffloor);
extern void ElevatorPanels__press_dir_button_and_blink_off(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir);
extern void ElevatorPanels__press_door_button_and_blink_off(ElevatorPanels__BUTTON_DOOR_OPTIONS dbutton);
extern void ElevatorPanels__set_dir_led(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir, ElevatorPanels__BUTTON_LED_STATES lstate);
extern void ElevatorPanels__set_floor_led(int32_t ffloor, ElevatorPanels__BUTTON_LED_STATES lstate);
extern void ElevatorPanels__set_door_led(ElevatorPanels__BUTTON_DOOR_OPTIONS dbutton, ElevatorPanels__BUTTON_LED_STATES lstate);
extern void ElevatorPanels__clear_door_led_and_display(ElevatorPanels__BUTTON_DOOR_OPTIONS dbutton, int32_t ffloor, ElevatorPanels__PANEL_DIR_STATES ddir);
extern void ElevatorPanels__clear_floor_request_leds(int32_t ffloor);
extern void ElevatorPanels__blink_dir_led(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir);
extern void ElevatorPanels__blink_floor_led(int32_t ffloor);
extern void ElevatorPanels__blink_door_led(ElevatorPanels__BUTTON_DOOR_OPTIONS dbutton);
extern void ElevatorPanels__all_leds_off(void);
extern void ElevatorPanels__enter_maintenance_display(void);
extern void ElevatorPanels__exit_maintenance_display(void);
extern void ElevatorPanels__clear_all_buttons(void);
extern void ElevatorPanels__release_floor_and_dir_buttons(void);
extern void ElevatorPanels__blink_floor_led_twice_and_switch_off(int32_t ffloor);
extern void ElevatorPanels__blink_floor_led_twice_and_keep_on(int32_t ffloor);
extern void ElevatorPanels__complete_floor_led_blink(int32_t ffloor);
extern void ElevatorPanels__complete_floor_led_blink_and_keep_on(int32_t ffloor);
extern void ElevatorPanels__complete_floor_blink_on_and_show_broken(int32_t ffloor);
extern void ElevatorPanels__blink_dir_led_twice_and_switch_off(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir);
extern void ElevatorPanels__complete_dir_led_blink(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir);
extern void ElevatorPanels__complete_pending_off(void);
extern void ElevatorPanels__step_floor_blink_on(void);
extern void ElevatorPanels__step_floor_blink_on_and_show_broken(void);
extern void ElevatorPanels__set_panel_floor(int32_t ffloor);
extern void ElevatorPanels__set_panel_direction(ElevatorPanels__PANEL_DIR_STATES ddir);
extern void ElevatorPanels__update_panel_display(int32_t ffloor, ElevatorPanels__PANEL_DIR_STATES ddir);
extern void ElevatorPanels__show_panel_broken(void);
extern void ElevatorPanels__clear_panel_broken(void);
extern void ElevatorPanels__change_excess_weight(bool on_off);
extern void ElevatorPanels__change_maintenance_indicator(bool on_off);
extern void ElevatorPanels__get_panel_floor(int32_t *res);
extern void ElevatorPanels__get_panel_direction(ElevatorPanels__PANEL_DIR_STATES *res);
extern void ElevatorPanels__is_panel_broken(bool *res);
extern void ElevatorPanels__is_excess_weight_on(bool *res);
extern void ElevatorPanels__is_dir_button_pressed(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir, bool *res);
extern void ElevatorPanels__is_floor_button_pressed(int32_t ffloor, bool *res);
extern void ElevatorPanels__is_door_button_pressed(ElevatorPanels__BUTTON_DOOR_OPTIONS dbutton, bool *res);
extern void ElevatorPanels__get_dir_led(int32_t ffloor, ElevatorContext__BUTTON_DIR_OPTIONS ddir, ElevatorPanels__BUTTON_LED_STATES *res);
extern void ElevatorPanels__get_floor_led(int32_t ffloor, ElevatorPanels__BUTTON_LED_STATES *res);
extern void ElevatorPanels__get_door_led(ElevatorPanels__BUTTON_DOOR_OPTIONS dbutton, ElevatorPanels__BUTTON_LED_STATES *res);
extern void ElevatorPanels__are_all_leds_inactive(bool *res);
extern void ElevatorPanels__has_pending_floor_blink_on(bool *res);

#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif /* _ElevatorPanels_h */
