#include "view/acceuil.h"
#include "raylib.h"
#include "view/button_struct.h"
#include "view/button.h"
#include "view/menu.h"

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

    int playY = Placer(hauteur, 10) ;
    int reglesY = Placer(hauteur, 25) ;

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
            DrawText("lien ouvert", 500,500,30,RED) ;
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