#ifndef ICONS_H
#define ICONS_H
#include <string>

class Icons {
public:
    //screen
    inline static const int SIM_HEIGHT = 1000;
    inline static const int SETTINGS_HEIGHT = 50;
    inline static const int SCREEN_HEIGHT = SETTINGS_HEIGHT + SIM_HEIGHT;
    inline static const int SCREEN_WIDTH = 1500;


    //title
    inline static const char * TitleText = "Conway's Game of Life!";
    inline static const int TitleX = (SCREEN_WIDTH/2)-570;
    inline static const int TitleY = 350;
    inline static const int TitleSize = 100;

    static void drawTitle();

    //start button
    inline static const int StartHeight = 100;
    inline static const int StartWidth = 200;
    inline static const int StartX = (SCREEN_WIDTH/2)-(StartWidth/2);
    inline static const int StartY = SCREEN_HEIGHT-150;
    inline static const char * StartText = "Start";
    inline static const int StartTextX = StartX+30;
    inline static const int StartTextY = StartY+30;
    inline static const int StartTextSize = 50;

    static void drawStart();
    static bool isStartPressed();

    //general settings
    inline static const int BUTTON_SIZE = 30;
    inline static const int SETTINGS_MARGIN = (SETTINGS_HEIGHT-BUTTON_SIZE)/2;
    inline static const int BUTTON_BOUNDS = BUTTON_SIZE+SETTINGS_MARGIN;

    //play button
    inline static const int PlayX1 = SETTINGS_MARGIN;
    inline static const int PlayX2 = SETTINGS_MARGIN+BUTTON_SIZE;
    inline static const int PlayY1 = SCREEN_HEIGHT-SETTINGS_MARGIN-BUTTON_SIZE;
    inline static const int PlayY2 = PlayY1+BUTTON_SIZE;
    inline static const int PlayY3 = PlayY1+(BUTTON_SIZE/2);

    static void drawPlay();

    //pause button
    inline static const int PauseX = SETTINGS_MARGIN;
    inline static const int PauseY = SIM_HEIGHT+SETTINGS_MARGIN;

    static void drawPause();
    static bool isPlayPressed();

    //draw/erase button
    inline static const int PenX = BUTTON_BOUNDS+SETTINGS_MARGIN;
    inline static const int PenY = SIM_HEIGHT+SETTINGS_MARGIN;

    static void drawPen(bool DRAW);
    static bool isPenPressed();
};

#endif