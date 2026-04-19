#include "view/ecran_jeu.h"

bool Slide(Texture2D img,int x_dep, int x_arrivee,int y_dep, int y_arrivee,float* t, float vitesse){
    
    if (*t < 1.0f) *t += vitesse ;
    if (*t > 1.0f) *t = 1.0f ;

    int x = x_dep + (int)((x_arrivee - x_dep) * (*t)) ;
    int y = y_dep + (int)((y_arrivee - y_dep) * (*t)) ;

    DrawTexture(img, x, y, WHITE) ;

    if (*t >= 1.0f)
        return true ;
    return false ;
}

void AnimationMelange(Texture2D image, int* etape_melange, int largeur_ecran, int hauteur_ecran, float* etat_etape, bool* etape_finie){
    if (*etape_melange == 1){
        *etape_finie = Slide(image,largeur_ecran/2,largeur_ecran/2,hauteur_ecran/2+50,hauteur_ecran/2,etat_etape+1,0.3f);
        if (*etape_finie)
            (*etape_melange)++ ;
    }
    else if (*etape_melange == 2){
        *etape_finie = Slide(image,largeur_ecran/2,largeur_ecran/2,hauteur_ecran/2,hauteur_ecran/2+50,etat_etape+2,0.3f);
        if (*etape_finie)
            (*etape_melange)++ ;
    }

    DrawTexture(image,largeur_ecran/2,hauteur_ecran/2,WHITE) ;
    DrawTexture(image,largeur_ecran/2,hauteur_ecran/2-15,WHITE) ;

    if (*etape_melange == 0){
        *etape_finie = Slide(image,largeur_ecran/2,largeur_ecran/2,hauteur_ecran/2,hauteur_ecran/2+50,etat_etape,0.3f) ;
        if (*etape_finie)
            (*etape_melange)++ ;
    }
    else if (*etape_melange == 3){
        *etape_finie = Slide(image,largeur_ecran/2,largeur_ecran/2,hauteur_ecran/2+50,hauteur_ecran/2,etat_etape+3,0.3f) ;
        if (*etape_finie)
            (*etape_melange)++ ;
    }
}