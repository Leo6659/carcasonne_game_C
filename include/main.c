#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "game_structures.h"
#include "tuile_parseur.h"
#include "tuile_operations.h"
#include "tuile_validation.h"
#include "./view/base.h"
#include "./view/button_struct.h"
#include "./view/button.h"
#include "./view/menu.h"
#include "raylib.h"


int main(){
    SetConfigFlags(FLAG_VSYNC_HINT) ;
    init_app("Carcassonne", 1920, 1080, 60) ;
    ToggleFullscreen() ;

    Image acc = LoadImage("./view/images/ecran_titre.png") ;
    Music ost = LoadMusicStream("./view/ost/carca.ogg") ;

    Texture2D acceuil = LoadTextureFromImage(acc) ;
    UnloadImage(acc) ;
    PlayMusicStream(ost) ;
    bool pause = false ;

    char* buttonFX = "./view/sfx/button.wav" ;

    button Play = create_button(buttonFX, "./view/images/boutons/play_button.png", 1500, 100) ;
    button Regles = create_button(buttonFX, "./view/images/boutons/regles.png", 1500 , 250) ;

    Rectangle Taille_Play = {1500,100,300,100} ; // ajuster la hitbox à la nouvelle taille du bouton
    Play.f.b.width = Taille_Play.width ;         // plutôt que celle du fichier
    Play.f.b.height = Taille_Play.height ;

    Rectangle Taille_Regles = {1500,250,300,100} ;
    Regles.f.b.width = Taille_Play.width ;         // plutôt que celle du fichier
    Regles.f.b.height = Taille_Play.height ;

    while(!WindowShouldClose()){
        UpdateMusicStream(ost) ;
        pause = PlayPauseMusic(ost, pause) ;

        Vector2 souris = GetMousePosition() ;

        BeginDrawing() ;
            ClearBackground(WHITE) ;
            DrawTexture(acceuil,0,0,WHITE),
            DrawText("Carcassonne", 90, 90, 72, BLACK) ;
            DrawTexturePro(Play.tex,Play.f.rec,Taille_Play,(Vector2){0,0},0,WHITE) ;
            DrawTexturePro(Regles.tex,Regles.f.rec,Taille_Regles,(Vector2){0,0},0,WHITE) ;

            Check_Button_State(&Regles, souris) ;
            Check_Button_State(&Play, souris) ;
            Regles.action = false ;
            Play.action = false ;

            DrawFPS(10, 10);
        EndDrawing() ;
    }

    UnloadMusicStream(ost) ;
    Close() ;
}