#include "view/text.h"

void DrawBlinking_(Rectangle REC, char*name, int frame, Color couleur){
    if (((frame/20)%2) == 0) DrawText("_", (int)REC.x + 8 + MeasureText(name, 40), (int)REC.y + 12, 40, couleur);
}

bool IsAnyKeyPressed(){
    bool keyPressed = false;
    int key = GetKeyPressed();

    if ((key >= 32) && (key <= 126)) keyPressed = true;

    return keyPressed;
}