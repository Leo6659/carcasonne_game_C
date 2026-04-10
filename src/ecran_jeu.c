#include "ecran_jeu.h"
#include <stdlib.h>
#include <stdio.h>

Texture2D* InitImagesTuiles(){
    Texture2D* tilepack = (Texture2D*)malloc(24*sizeof(Texture2D)) ;
    char nom_fichier[26] ; // Taille de "data/images/tuiles/23.png", chaîne la plus longue possible + "\0"
    for (int i = 0; i<24; i++){
        sprintf(nom_fichier,"data/images/tuiles/%d.png", i+1) ;
        Image tmp = LoadImage(nom_fichier) ;
        tilepack[i] = LoadTextureFromImage(tmp) ;
        UnloadImage(tmp) ;
    }
    return tilepack ;
}

void CloseImagesTuiles(Texture2D* tilepack, int n){
    for (int i = 0; i<n; i++)
        UnloadTexture(tilepack[i]) ;
    free(tilepack) ;
}

bool Slide(Texture2D img,float zoom, int x_dep, int x_arrivee,int y_dep, int y_arrivee,float* t, float vitesse){
    
    if (*t < 1.0f) *t += vitesse ;
    if (*t > 1.0f) *t = 1.0f ;

    int x = x_dep + (int)((x_arrivee - x_dep) * (*t)) ;
    int y = y_dep + (int)((y_arrivee - y_dep) * (*t)) ;

    DrawTextureEx(img, (Vector2){x,y} , 0, zoom , WHITE) ;

    if (*t >= 1.0f)
        return true ;
    return false ;
}

void AnimationMelange(Texture2D image, int* etape_melange, int largeur_ecran, int hauteur_ecran, float* etat_etape, bool* etape_finie){
    if (*etape_melange == 1){
        *etape_finie = Slide(image,1,largeur_ecran/2,largeur_ecran/2,hauteur_ecran/2+50,hauteur_ecran/2,etat_etape+1,0.3f);
        if (*etape_finie)
            (*etape_melange)++ ;
    }
    else if (*etape_melange == 2){
        *etape_finie = Slide(image,1,largeur_ecran/2,largeur_ecran/2,hauteur_ecran/2,hauteur_ecran/2+50,etat_etape+2,0.3f);
        if (*etape_finie)
            (*etape_melange)++ ;
    }

    DrawTexture(image,largeur_ecran/2,hauteur_ecran/2,WHITE) ;
    DrawTexture(image,largeur_ecran/2,hauteur_ecran/2-15,WHITE) ;

    if (*etape_melange == 0){
        *etape_finie = Slide(image,1,largeur_ecran/2,largeur_ecran/2,hauteur_ecran/2,hauteur_ecran/2+50,etat_etape,0.3f) ;
        if (*etape_finie)
            (*etape_melange)++ ;
    }
    else if (*etape_melange == 3){
        *etape_finie = Slide(image,1,largeur_ecran/2,largeur_ecran/2,hauteur_ecran/2+50,hauteur_ecran/2,etat_etape+3,0.3f) ;
        if (*etape_finie)
            (*etape_melange)++ ;
    }
}