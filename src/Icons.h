#ifndef ICONS_H
#define ICONS_H
#include <string>
#include <vector>
#include "raylib.h"

class Icons {
public:
    //screen
    inline static int SCREEN_HEIGHT = 500;
    inline static int SCREEN_WIDTH = 1250;
    inline static int SETTINGS_HEIGHT = 50;
    inline static int SIM_HEIGHT = SCREEN_HEIGHT-SETTINGS_HEIGHT;

    static void updateIcons();


    //title
    inline static const char * TitleText = "Conway's Game of Life!";
    inline static int TitleX = (SCREEN_WIDTH/2)-570;
    inline static int TitleY = (SCREEN_HEIGHT/2)-100;
    inline static const int TitleSize = 100;

    static void drawTitle();

    //start button
    inline static int StartHeight = 100;
    inline static int StartWidth = 200;
    inline static int StartX = (SCREEN_WIDTH/2)-(StartWidth/2);
    inline static int StartY = SCREEN_HEIGHT-150;
    inline static char * StartText = "Start";
    inline static int StartTextX = StartX+30;
    inline static int StartTextY = StartY+30;
    inline static int StartTextSize = 50;

    static void drawStart();
    static bool isStartPressed();

    //general settings
    inline static int BUTTON_SIZE = 30;
    inline static int SETTINGS_MARGIN = (SETTINGS_HEIGHT-BUTTON_SIZE)/2;
    inline static int BUTTON_BOUNDS = BUTTON_SIZE+SETTINGS_MARGIN;

    //sim grid
    inline static int TILE_SIZE = 25;
    inline static int GRID_WIDTH = (Icons::SCREEN_WIDTH/TILE_SIZE);
    inline static int GRID_HEIGHT = (Icons::SIM_HEIGHT/TILE_SIZE);
    inline static double WAIT_SECONDS = 0.1;
    inline static std::vector<std::vector<bool>> alive = std::vector<std::vector<bool>>(GRID_HEIGHT, std::vector<bool>(GRID_WIDTH, 0));
    inline static std::vector<std::vector<Vector3>> temperature = std::vector<std::vector<Vector3>>(GRID_HEIGHT, std::vector<Vector3>(GRID_WIDTH, {250, 0, 250}));

    //play button
    inline static int PlayX1 = SETTINGS_MARGIN;
    inline static int PlayX2 = SETTINGS_MARGIN+BUTTON_SIZE;
    inline static int PlayY1 = SCREEN_HEIGHT-SETTINGS_MARGIN-BUTTON_SIZE;
    inline static int PlayY2 = PlayY1+BUTTON_SIZE;
    inline static int PlayY3 = PlayY1+(BUTTON_SIZE/2);

    static void drawPlay();

    //pause button
    inline static int PauseX = SETTINGS_MARGIN;
    inline static int PauseY = SIM_HEIGHT+SETTINGS_MARGIN;

    static void drawPause();
    static bool isPlayPressed();

    //draw/erase button
    inline static int PenX = BUTTON_BOUNDS+SETTINGS_MARGIN;
    inline static int PenY = SIM_HEIGHT+SETTINGS_MARGIN;

    static void drawPen(bool DRAW);
    static bool isPenPressed();

    //clear button
    inline static int ClearX = (BUTTON_BOUNDS*2)+SETTINGS_MARGIN;
    inline static int ClearY = SIM_HEIGHT+SETTINGS_MARGIN;

    static void drawClear();
    static bool isClearPressed();

    //survival range
    inline static int sliderLen = 270;
    inline static int sliderY = SIM_HEIGHT+(SETTINGS_HEIGHT/2);
    inline static int sliderX = SCREEN_WIDTH-SETTINGS_MARGIN-sliderLen;
    inline static int sliderMarkY = sliderY-10;
    inline static int sliderMarkLen = 20;
    inline static int sliderMarkSpacing = sliderLen/9;
    inline static int sliderCircleR = 5;
    inline static int minS = 2;
    inline static int maxS = 3;

    static void drawSlider();
    static void dragSlider(int t);
    static bool surviveMin();
    static bool surviveMax();

    //birth range
    inline static int birthSliderX = sliderX-sliderLen-BUTTON_SIZE;
    inline static int minB = 3;
    inline static int maxB = 3;

    static bool birthMin();
    static bool birthMax();
}; 

#endif