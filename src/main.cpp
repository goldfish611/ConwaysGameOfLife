#include "raylib.h"
#include "Icons.h"
#include <vector>
#include <iostream>
#include <algorithm>

bool checkStatus(Vector2 pos) {
    const int dy[8] = {1, 1, 1, 0, 0, -1, -1, -1};
    const int dx[8] = {-1, 0, 1, -1, 1, -1, 0, 1};
    int aliveNeighbors = 0;
    for (int i = 0; i < 8; i++) {
        int checkY = pos.y + dy[i];
        int checkX = pos.x + dx[i];
        if (checkY < Icons::GRID_HEIGHT && checkY >= 0 && checkX < Icons::GRID_WIDTH && checkX >= 0 && Icons::alive[checkY][checkX]) {
            aliveNeighbors++;
        }
    }
    if (Icons::alive[pos.y][pos.x]) return (aliveNeighbors >= Icons::minS && aliveNeighbors <= Icons::maxS);
    else return (aliveNeighbors >= Icons::minB && aliveNeighbors <= Icons::maxB);
}

Color updateTemperature(bool ACTIVE, int row, int col) {
    if (Icons::alive[row][col]) {
        int tile_R = Icons::temperature[row][col].x;
        int tile_G = Icons::temperature[row][col].y;
        int tile_B = Icons::temperature[row][col].z;

        if (tile_R == 250 && tile_B == 250) {
            Icons::temperature[row][col].z = 0;
            tile_B = 0;
        }

        if (ACTIVE) {
            if (tile_R == 250 && tile_G < 250) {
                Icons::temperature[row][col].y += 25;
                tile_G += 25;
            } else if (tile_R > 0 && tile_G == 250) {
                Icons::temperature[row][col].x -= 25;
                tile_R -= 25;
            } else if (tile_B < 250 && tile_G == 250) {
                Icons::temperature[row][col].z += 25;
                tile_B += 25;
            } else if (tile_B == 250 && tile_G > 0) {
                Icons::temperature[row][col].y -= 25;
                tile_G -= 25;
            }
        }
        return {tile_R, tile_G, tile_B, 255};
    } else {
        int tile_R = Icons::temperature[row][col].x;
        int tile_B = Icons::temperature[row][col].z;
        if (!(tile_R == 250 && tile_B == 250)) {
            Icons::temperature[row][col].x = 250;
            Icons::temperature[row][col].y = 0;
            Icons::temperature[row][col].z = 250;
        }
        return WHITE;
    }
}

int main() {
    bool ACTIVE = false;
    bool DRAW = false;
    bool START = false;

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(Icons::SCREEN_WIDTH, Icons::SCREEN_HEIGHT, "Sim");
    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        if(IsKeyPressed(KEY_F11)) ToggleFullscreen();
        if (IsWindowResized()) {
            Icons::SCREEN_HEIGHT = GetScreenHeight();
            Icons::SCREEN_WIDTH = GetScreenWidth();
            Icons::updateIcons();
        }
        if (!START) {
            //title screen
            BeginDrawing();
            ClearBackground(BLACK);
            Icons::drawTitle();
            Icons::drawStart();
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) START = Icons::isStartPressed();
            EndDrawing();
        } else {
            BeginDrawing();
            ClearBackground(BLACK);

            //update evolution
            if (ACTIVE) {
                Icons::drawPause();
                std::vector<std::vector<bool>> next(Icons::GRID_HEIGHT, std::vector<bool>(Icons::GRID_WIDTH, 0));

                for (int row = 0; row < Icons::GRID_HEIGHT; row++) {
                    for (int col = 0; col < Icons::GRID_WIDTH; col++) {
                        next[row][col] = checkStatus(Vector2{col, row});
                    }
                }
                Icons::alive = next;
                WaitTime(Icons::WAIT_SECONDS);
            } else {
                Icons::drawPlay();
            }

            Icons::drawPen(DRAW);
            Icons::drawClear();
            Icons::drawSlider();

            //draw grid
            for (int row = 0; row < Icons::GRID_HEIGHT; row++) {
                for (int col = 0; col < Icons::GRID_WIDTH; col++) {
                    Color tileTemperature = updateTemperature(ACTIVE, row, col);
                    if (Icons::alive[row][col]) DrawRectangle(col*Icons::TILE_SIZE+((Icons::SCREEN_WIDTH-(Icons::GRID_WIDTH*Icons::TILE_SIZE))/2), row*Icons::TILE_SIZE, Icons::TILE_SIZE, Icons::TILE_SIZE, tileTemperature);
                    else DrawRectangleLines(col*Icons::TILE_SIZE+((Icons::SCREEN_WIDTH-(Icons::GRID_WIDTH*Icons::TILE_SIZE))/2), row*Icons::TILE_SIZE, Icons::TILE_SIZE, Icons::TILE_SIZE, tileTemperature);
                }
            }

            //draw
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                Vector2 mousePos = GetMousePosition();
                const int gridX = (mousePos.x/Icons::TILE_SIZE);
                const int gridY = (mousePos.y/Icons::TILE_SIZE);
                if (!ACTIVE && mousePos.y <= Icons::SIM_HEIGHT && DRAW) Icons::alive[gridY][gridX] = 1;
                else if (!ACTIVE && mousePos.y <= Icons::SIM_HEIGHT && !DRAW) Icons::alive[gridY][gridX] = 0;
            }

            //settings check
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                if (Icons::isPlayPressed()) ACTIVE = !ACTIVE;
                else if (Icons::isPenPressed()) DRAW = !DRAW;
                else if (Icons::isClearPressed()) Icons::alive = std::vector<std::vector<bool>>(Icons::GRID_HEIGHT, std::vector<bool>(Icons::GRID_WIDTH, 0));
                else if (Icons::surviveMin()) Icons::dragSlider(1);
                else if (Icons::surviveMax()) Icons::dragSlider(2);
                else if (Icons::birthMin()) Icons::dragSlider(3);
                else if (Icons::birthMax()) Icons::dragSlider(4);
            }
            EndDrawing();
        }
    }

    CloseWindow();
    return 0;
}