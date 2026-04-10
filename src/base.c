#include "base.h"
#include "ecran_jeu.h"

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

typedef enum {acceuil, jeu, parametres} state ;

bool PlayPauseMusic(Music musique, bool pause){
    if (IsKeyPressed(KEY_GRAVE)){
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

void Close(){
    CloseAudioDevice();
    CloseWindow();
}