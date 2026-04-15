#include "acceuil.h"
#include "raylib.h"
#include "button_struct.h"
#include "button.h"
#include "base.h"
#include "manette.h"

ecran_acceuil CreerEcranAcceuil(int largeur, int hauteur){
    //Background
        Image acc = LoadImage("data/images/ecran_titre.png") ;
        Texture2D acceuil = LoadTextureFromImage(acc) ;
    UnloadImage(acc) ;
    // OST
        Music ost = LoadMusicStream("data/ost/carca.ogg") ;
        PlayMusicStream(ost) ;

    char* buttonFX = "data/sfx/button.wav" ;

    int posX = largeur - 350 ;

    int playY = PourcentageDeNombre(hauteur, 10) ;
    int reglesY = PourcentageDeNombre(hauteur, 25) ;

    button Play = create_button(buttonFX, "data/images/boutons/play_button.png", posX, playY) ;
    button Regles = create_button(buttonFX, "data/images/boutons/regles.png", posX, reglesY) ;

    Rectangle Taille_Play = {posX, playY, 300, 100} ;
    Rectangle Taille_Regles = {posX, reglesY, 300, 100} ;

    Play.f.b.width = 300 ;
    Play.f.b.height = 100 ;

    Regles.f.b.width = 300 ;
    Regles.f.b.height = 100 ;

    ecran_acceuil thisScreen ;
    thisScreen.background = acceuil ;
    thisScreen.OST = ost ;
    thisScreen.Play = Play ;
    thisScreen.tPlay = Taille_Play ;
    thisScreen.Regles = Regles ;
    thisScreen.tRegle = Taille_Regles ;

    return thisScreen ;
}


void DessinerEcranAcceuil(ecran_acceuil* screen, Vector2 souris){
    ClearBackground(WHITE) ;
            DrawTexture(screen->background,0,0,WHITE) ;
            DrawTexturePro(screen->Play.tex,screen->Play.f.rec,screen->tPlay,(Vector2){0,0},0,WHITE) ;
            DrawTexturePro(screen->Regles.tex,screen->Regles.f.rec,screen->tRegle,(Vector2){0,0},0,WHITE) ;

            Check_Button_State(&screen->Regles, souris) ;
            Check_Button_State(&screen->Play, souris) ;
}

int CheckAcceuil(ecran_acceuil* screen){
    if (screen->Regles.action){
            OpenURL("https://media.play-in.com/pdf/rules_games/carcassonne_jeu_de_base_-_nouvelle_edition_regles_fr.pdf") ;
        }
    if (screen->Play.action){
        screen->Regles.action = false ;
        screen->Play.action = false ;
        return 1 ;

    }
    screen->Regles.action = false ;
    screen->Play.action = false ;
    return 0 ;
}

void CheckAcceuilManette(Vector2* souris, int largeur, int hauteur){
    if (IsGamepadButtonPressed(0,HAUT)){
        if (souris->y == PourcentageDeNombre(hauteur, 10))
            *souris = (Vector2){largeur-350, PourcentageDeNombre(hauteur, 25)} ;
        else
            *souris = (Vector2){largeur-350, PourcentageDeNombre(hauteur, 10)} ;
    }
    else if (IsGamepadButtonPressed(0,BAS)){
        if (souris->y == PourcentageDeNombre(hauteur, 25))
            *souris = (Vector2){largeur-350, PourcentageDeNombre(hauteur, 10)} ;
        else
            *souris = (Vector2){largeur-350, PourcentageDeNombre(hauteur, 25)} ;
    }
}