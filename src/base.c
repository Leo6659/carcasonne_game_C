#include "base.h"
#include "ecran_jeu.h"
#include "manette.h"
#include <stdlib.h>

void init_app(char* name, int w, int h, int fps){
    InitWindow(w, h, name) ;
    InitAudioDevice() ;      // Initialize audio device
    SetTargetFPS(fps) ;
}

void Close_button(button bt) {
    UnloadTexture(bt.tex);
    UnloadSound(bt.fx);
}

void CameraControls(Camera2D* camera, char key_pressed, int hauteur_ecran, int largeur_ecran){
    if (IsKeyDown(KEY_LEFT))
        camera->target.x -= PourcentageDeNombre(largeur_ecran,1) ;
    if (IsKeyDown(KEY_RIGHT))
        camera->target.x += PourcentageDeNombre(largeur_ecran,1) ;
    if (IsKeyDown(KEY_UP))
        camera->target.y += PourcentageDeNombre(hauteur_ecran,1) ;
    if (IsKeyDown(KEY_DOWN))
        camera->target.y -= PourcentageDeNombre(hauteur_ecran,1) ;
    if (key_pressed == '+')
        camera->zoom = camera->zoom*1.1 ;
    if (key_pressed == '-')
        camera->zoom = camera->zoom/1.1 ;
}

void CameraControlsManette(Camera2D* camera, manette controller, int hauteur_ecran, int largeur_ecran){
    camera->target.x += PourcentageDeNombre(largeur_ecran,controller.droit.x)/2 ;
    camera->target.y += PourcentageDeNombre(largeur_ecran,controller.droit.y)/2 ;
    if (IsGamepadButtonDown(0,GAMEPAD_BUTTON_RIGHT_TRIGGER_1))
        camera->zoom = camera->zoom*1.05 ;
    else if (IsGamepadButtonDown(0,GAMEPAD_BUTTON_RIGHT_TRIGGER_2))
        camera->zoom = camera->zoom/1.05 ;
    else if (IsGamepadButtonPressed(0,TOUCHE_R3)){ // Reset la cam avec R3
        camera->zoom = 2 ;
        camera->target = (Vector2){ TAILLE_IMAGE_TUILE/2, TAILLE_IMAGE_TUILE/2 } ;
    }
}

typedef enum {acceuil, jeu, parametres} state ;

bool PlayPauseMusic(Music musique, bool pause){
    if (IsKeyPressed(KEY_GRAVE)||IsGamepadButtonPressed(0,SELECT)){
        if (pause)
            ResumeMusicStream(musique) ;
        else
            PauseMusicStream(musique) ;
        pause =! pause ;      
    }
    return pause ;
}

int PourcentageDeNombre(int nombre, int pourcentage){
    return (int)(nombre * (pourcentage / 100.0f)) ;
}

void ClosePsButtonsTexture(Texture2D* PsButtons){
    for(int i=0;i<11;i++)
        UnloadTexture(PsButtons[i]);

    free(PsButtons);
}

void Close(){
    CloseAudioDevice();
    CloseWindow();
}