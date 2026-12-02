#include <stdio.h>
#include "ElevatorControl.h"

int main(void)
{
    ElevatorControl__INITIALISATION();
    ElevatorControl__refresh_display();

    ElevatorControl__press_internal(2);
    ElevatorControl__register_internal(2);

    ElevatorControl__press_door(ElevatorPanels__button_door_close);
    ElevatorControl__close_door_immediately();

    ElevatorControl__select_request();
    ElevatorControl__start_travel();
    ElevatorControl__move_travel();
    ElevatorControl__stop_at_target();
    ElevatorControl__serve_target();
    ElevatorControl__refresh_display();

    printf("elevator C smoke test completed\n");
    return 0;
}
