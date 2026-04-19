#ifndef STRUCT_BUTTON
#define STRUCT_BUTTON

typedef struct frame {
    float h ; // height
    Rectangle rec ;
    Rectangle b ; // bounds(collision)
} frame ;

typedef struct bouton {
    Sound fx ;
    Texture2D tex ;
    frame f ;
    int state ;
    bool action ;
} button ;

#endif