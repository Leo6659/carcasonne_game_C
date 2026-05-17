#include "game_structures.h"
#include <stdlib.h>

Meeple init_meeple(Vector2 localisation , char position_interne, int id_joueur,)
{
    Meeple m ;
    m.localisation = localisation ;
    m.position_interne = position_interne ;
    m.id_joueur = id_joueur ;
    return m ;

}