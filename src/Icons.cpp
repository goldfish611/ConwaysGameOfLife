#include "Icons.h"
#include "raylib.h"
#include <vector>
#include <iostream>
#include <cmath>

//resize screen
void Icons::updateIcons() {
    SIM_HEIGHT = SCREEN_HEIGHT-SETTINGS_HEIGHT;

    TitleX = (SCREEN_WIDTH/2)-570;

    StartX = (SCREEN_WIDTH/2)-(StartWidth/2);
    StartY = SCREEN_HEIGHT-150;
    StartTextX = StartX+30;
    StartTextY = StartY+30;

    GRID_WIDTH = (Icons::SCREEN_WIDTH/TILE_SIZE);
    GRID_HEIGHT = (Icons::SIM_HEIGHT/TILE_SIZE);

    alive = std::vector<std::vector<bool>>(GRID_HEIGHT, std::vector<bool>(GRID_WIDTH, 0));
    temperature = std::vector<std::vector<Vector3>>(GRID_HEIGHT, std::vector<Vector3>(GRID_WIDTH, {250, 0, 250}));

    PlayY1 = SCREEN_HEIGHT-SETTINGS_MARGIN-BUTTON_SIZE;
    PlayY2 = PlayY1+BUTTON_SIZE;
    PlayY3 = PlayY1+(BUTTON_SIZE/2);

    PauseY = SIM_HEIGHT+SETTINGS_MARGIN;

    PenY = SIM_HEIGHT+SETTINGS_MARGIN;

    ClearY = SIM_HEIGHT+SETTINGS_MARGIN;

    sliderY = SIM_HEIGHT+(SETTINGS_HEIGHT/2);
    sliderX = SCREEN_WIDTH-SETTINGS_MARGIN-sliderLen;
    sliderMarkY = sliderY-10;
    sliderMarkSpacing = sliderLen/9;
}

//title
void Icons::drawTitle() {DrawText(TitleText, TitleX, TitleY, TitleSize, WHITE);}

//start button
void Icons::drawStart() {
    DrawRectangle(StartX, StartY, StartWidth, StartHeight, WHITE);
    DrawText(StartText, StartTextX, StartTextY, StartTextSize, BLACK);
}
bool Icons::isStartPressed() {
    Vector2 mousePos = GetMousePosition();
    return (mousePos.x >= StartX && mousePos.x <= StartX+StartWidth && mousePos.y >= StartY && mousePos.y <= StartY+StartHeight);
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

//clear button
void Icons::drawClear() {
    DrawRectangleLines(ClearX, ClearY, BUTTON_SIZE, BUTTON_SIZE, WHITE);
    DrawLine(ClearX, ClearY, ClearX+BUTTON_SIZE, ClearY+BUTTON_SIZE, WHITE);
    DrawLine(ClearX+BUTTON_SIZE, ClearY, ClearX, ClearY+BUTTON_SIZE, WHITE);
}
bool Icons::isClearPressed() {
    Vector2 mousePos = GetMousePosition();
    return (mousePos.x >= ClearX && mousePos.x <= ClearX+BUTTON_SIZE && mousePos.y >= ClearY && mousePos.y <= ClearY+BUTTON_SIZE);
}

//birth/death slider
void Icons::drawBirthSlider() {
    DrawLine(sliderX, sliderY, sliderX+sliderLen, sliderY, WHITE);
    for (int i = 0; i <= 9; i++) {
        DrawLine(sliderX+(i*sliderMarkSpacing), sliderMarkY, sliderX+(i*sliderMarkSpacing), sliderMarkY+sliderMarkLen, WHITE);
    }
    DrawCircle(sliderX+(sliderMarkSpacing*minS), sliderY, sliderCircleR, BLUE);
    DrawCircle(sliderX+(sliderMarkSpacing*maxS), sliderY, sliderCircleR, BLUE);
    DrawLine(sliderX+(sliderMarkSpacing*minS), sliderY, sliderX+(sliderMarkSpacing*maxS), sliderY, BLUE);
}
void Icons::dragSlider(int t) {
    Vector2 mousepos = GetMousePosition();
    if (t == 1) {
        int x = std::round((mousepos.x-sliderX)/sliderMarkSpacing);
        if (x <= maxS && x >= 0 && x <= 9) minS = x;
    } else if (t == 2) {
        int x = std::round((mousepos.x-sliderX)/sliderMarkSpacing);
        if (x >= minS && x >= 0 && x <= 9) maxS = x;
    }
}
bool Icons::birthMin() {
    Vector2 mousepos = GetMousePosition();
    return (mousepos.y > SCREEN_HEIGHT-SETTINGS_HEIGHT && mousepos.x > sliderX+(minS*sliderMarkSpacing)-(sliderMarkSpacing) && mousepos.x < sliderX+(minS*sliderMarkSpacing)+(sliderMarkSpacing));
}
bool Icons::birthMax() {
    Vector2 mousepos = GetMousePosition();
    return (mousepos.y > SCREEN_HEIGHT-SETTINGS_HEIGHT && mousepos.x > sliderX+(maxS*sliderMarkSpacing)-(sliderMarkSpacing) && mousepos.x < sliderX+(maxS*sliderMarkSpacing)+(sliderMarkSpacing));
}