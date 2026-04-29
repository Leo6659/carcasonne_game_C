#include "manette.h"
#include "raylib.h"
#include "game_structures.h"

manette InitGamepad(){
    JoyStick gauche ;
    JoyStick droit ;
    Gachette L2 ;
    Gachette R2 ;

    gauche.DeadZone.x = 0.1 ;
    gauche.DeadZone.y = 0.1 ;
    gauche.x = 0 ;
    gauche.y = 0 ;

    droit.DeadZone.x = 0.1 ;
    droit.DeadZone.y = 0.1 ;
    droit.x = 0 ;
    droit.y = 0 ;

    L2.DeadZone.x = -0.9 ;
    L2.DeadZone.y = -0.9 ;
    L2.val = 0 ;

    R2.DeadZone.x = -0.9 ;
    R2.DeadZone.y = -0.9 ;
    R2.val = 0 ;

    return (manette){gauche,droit,L2,R2} ;
}

void UpdateManette(manette* controller){
    controller->gauche.x = GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_X) ;
    controller->gauche.y = GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_Y) ;
    controller->droit.x = GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_X) ;
    controller->droit.y = GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_Y) ;
    controller->L2.val = GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_TRIGGER) ;
    controller->R2.val = GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_TRIGGER) ;

    // Si l'inclinaison du stick est inférieure à une DeadZone :
    if (controller->gauche.x > -controller->gauche.DeadZone.x && controller->gauche.x < controller->gauche.DeadZone.x)
        controller->gauche.x = 0.0f ;
    if (controller->gauche.y > -controller->gauche.DeadZone.y && controller->gauche.y < controller->gauche.DeadZone.y)
        controller->gauche.y = 0.0f ;
    if (controller->droit.x > -controller->droit.DeadZone.x && controller->droit.x < controller->droit.DeadZone.x)
        controller->droit.x = 0.0f ;
    if (controller->droit.y > -controller->droit.DeadZone.y && controller->droit.y < controller->droit.DeadZone.y)
        controller->droit.y = 0.0f ;
    if (controller->L2.val < controller->L2.DeadZone.x)
        controller->L2.val = -1.0f ;
    if (controller->R2.val < controller->R2.DeadZone.x) controller->R2.val = -1.0f ;
}

int SwitchClavierManette(int mode_actuel){
    if (IsKeyPressed(KEY_TAB) || IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        return CLAVIER ;
    if (IsGamepadButtonPressed(0,START))
        return MANETTE ;
    return mode_actuel;
}

void AdaptCursor(int mode){
    if (mode == CLAVIER) ShowCursor() ;
    else HideCursor() ;
}

int IsAnyGamepadInput() {
    for (int i = 0; i <= GAMEPAD_BUTTON_RIGHT_TRIGGER_2; i++) {
        if (IsGamepadButtonPressed(0, i)) {
            return 1 ;
        }
    }
    for (int i = 0; i < GetGamepadAxisCount(0); i++) {
        if (fabs(GetGamepadAxisMovement(0, i)) > 0.2f) {
            return 1 ;
        }
    }
    return 0 ;
}
