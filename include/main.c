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
    SetConfigFlags(FLAG_VSYNC_HINT) ; // Rend l'ost moins laggy

    init_app("Carcassonne", 0, 0, 60) ; // démarre en plein écran

    int hauteur = GetScreenHeight() ;
    int largeur = GetScreenWidth() ;

    Image acc = LoadImage("./view/images/ecran_titre.png") ;
    Music ost = LoadMusicStream("./view/ost/carca.ogg") ;

    Texture2D acceuil = LoadTextureFromImage(acc) ;
    UnloadImage(acc) ;
    PlayMusicStream(ost) ;
    bool pause = false ;

    char* buttonFX = "./view/sfx/button.wav" ;

    int posX = largeur - 300 - 50 ;

    int playY = Placer(hauteur, 10) ;
    int reglesY = Placer(hauteur, 25) ;

    button Play = create_button(buttonFX, "./view/images/boutons/play_button.png", posX, playY) ;
    button Regles = create_button(buttonFX, "./view/images/boutons/regles.png", posX, reglesY) ;

    Rectangle Taille_Play = {posX, playY, 300, 100} ;
    Rectangle Taille_Regles = {posX, reglesY, 300, 100} ;

    Play.f.b.width = 300 ;
    Play.f.b.height = 100 ;

    Regles.f.b.width = 300 ;
    Regles.f.b.height = 100 ;

    while(!WindowShouldClose()){
        UpdateMusicStream(ost) ;
        pause = PlayPauseMusic(ost, pause) ;

        Vector2 souris = GetMousePosition() ;

        BeginDrawing() ;
            ClearBackground(WHITE) ;
            DrawTexture(acceuil,0,0,WHITE) ;
            DrawText("Carcassonne", 90, 90, 72, BLACK) ;
            DrawTexturePro(Play.tex,Play.f.rec,Taille_Play,(Vector2){0,0},0,WHITE) ;
            DrawTexturePro(Regles.tex,Regles.f.rec,Taille_Regles,(Vector2){0,0},0,WHITE) ;

            Check_Button_State(&Regles, souris) ;
            Check_Button_State(&Play, souris) ;

            DrawFPS(10, 10);
        EndDrawing() ;
    }

    UnloadMusicStream(ost) ;
    Close() ;
}