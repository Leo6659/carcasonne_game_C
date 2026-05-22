#ifndef MANETTE_INPUTS
#define MANETTE_INPUTS
#include <math.h>

// Definit les noms des boutons PlaySation pour être plus clair
    #define TRIANGLE GAMEPAD_BUTTON_RIGHT_FACE_UP
    #define CARRE GAMEPAD_BUTTON_RIGHT_FACE_LEFT
    #define ROND GAMEPAD_BUTTON_RIGHT_FACE_RIGHT
    #define CROIX GAMEPAD_BUTTON_RIGHT_FACE_DOWN

    #define UP GAMEPAD_BUTTON_LEFT_FACE_UP
    #define DOWN GAMEPAD_BUTTON_LEFT_FACE_DOWN
    #define LEFT GAMEPAD_BUTTON_LEFT_FACE_LEFT
    #define RIGHT GAMEPAD_BUTTON_LEFT_FACE_RIGHT

    #define TOUCHE_L3 GAMEPAD_BUTTON_LEFT_THUMB
    #define TOUCHE_R3 GAMEPAD_BUTTON_RIGHT_THUMB

    #define START GAMEPAD_BUTTON_MIDDLE_RIGHT
    #define SELECT GAMEPAD_BUTTON_MIDDLE_LEFT
    #define INCONNU GAMEPAD_BUTTON_UNKNOWN

// Definit les fichiers pour afficher les boutons
    #define TEXTURE_CARRE      PsButtons[0]
    #define TEXTURE_BAS        PsButtons[1]
    #define TEXTURE_L3         PsButtons[2]
    #define TEXTURE_GAUCHE     PsButtons[3]
    #define TEXTURE_CERCLE     PsButtons[4]
    #define TEXTURE_R3         PsButtons[5]
    #define TEXTURE_DROITE     PsButtons[6]
    #define TEXTURE_START      PsButtons[7]
    #define TEXTURE_TRIANGLE   PsButtons[8]
    #define TEXTURE_HAUT       PsButtons[9]
    #define TEXTURE_CROIX      PsButtons[10]
    
// Definit les structures propres à la manette, étant une partie optionnelle du projet, elle ne se retrouve pas dans game_structures.h
    
    typedef struct AnglesMorts{
        float x ;
        float y ;
    } AnglesMorts ;

    typedef struct JoyStick {
        AnglesMorts DeadZone ;
        float x ;
        float y ;
    } JoyStick ;

    typedef struct Gachette {
        AnglesMorts DeadZone ;
        float val ;
    } Gachette ;

    typedef struct manette{
        JoyStick gauche ;
        JoyStick droit ;
        Gachette L2 ;
        Gachette R2 ;
    } manette ;

// Initialise les angles morts des Joystick et des Gachettes
manette InitGamepad() ;

// Met à jour la rotation des joysticks et la pression des gachettes
void UpdateManette(manette* controller) ;

// Vérifie si la moindre touche est pressée ou le moindre joystick tourné
int IsAnyGamepadInput() ;

// Passer à clavier/souris : TAB ou clic gauche, Passer à manette : START
int SwitchClavierManette(int mode_actuel) ;

// Fait apparaître/disparaître le curseur selon le mode de saisie
void AdaptCursor(int mode) ;

#endif