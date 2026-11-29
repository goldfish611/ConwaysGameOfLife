#include "Icons.h"
#include "raylib.h"

//title
void Icons::drawTitle() {DrawText(TitleText, TitleX, TitleY, TitleSize, WHITE);}

//start button
void Icons::drawStart() {
    DrawRectangle(StartX, StartY, StartWidth, StartHeight, WHITE);
    DrawText(StartText, StartTextX, StartTextY, StartTextSize, BLACK);
}
bool Icons::isStartPressed() {
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        Vector2 mousePos = GetMousePosition();
        return (mousePos.x >= StartX && mousePos.x <= StartX+StartWidth && mousePos.y >= StartY && mousePos.y <= StartY+StartHeight);
    } else return false;
}

//play/pause button
void Icons::drawPlay() {DrawTriangle({PlayX1, PlayY1}, {PlayX1, PlayY2}, {PlayX2, PlayY3}, WHITE);}
void Icons::drawPause() {DrawRectangle(PauseX, PauseY, BUTTON_SIZE, BUTTON_SIZE, WHITE);}
bool Icons::isPlayPressed() {
    Vector2 mousePos = GetMousePosition();
    return (mousePos.x >= PlayX1 && mousePos.x <= PlayX1+BUTTON_SIZE && mousePos.y >= PlayY1 && mousePos.y <= PlayY1+BUTTON_SIZE);
}

//draw/erase button
void Icons::drawPen(bool DRAW) {
    if (DRAW) DrawRectangle(PenX, PenY, BUTTON_SIZE, BUTTON_SIZE, WHITE);
    else DrawRectangleLines(PenX, PenY, BUTTON_SIZE, BUTTON_SIZE, WHITE);
}
bool Icons::isPenPressed() {
    Vector2 mousePos = GetMousePosition();
    return (mousePos.x >= PenX && mousePos.x <= PenX+BUTTON_SIZE && mousePos.y >= PenY && mousePos.y <= PenY+BUTTON_SIZE);
}