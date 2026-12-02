#include "raylib.h"
#include "Icons.h"
#include <vector>
#include <iostream>
#include <algorithm>

bool checkStatus(Vector2 pos) {
    const int SURVIVE_LOWER_BOUND = 2;
    const int SURVIVE_UPPER_BOUND = 3;
    const int BIRTH_LOWER_BOUND = 3;
    const int BIRTH_UPPER_BOUND = 3;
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
    if (Icons::alive[pos.y][pos.x]) return (aliveNeighbors >= SURVIVE_LOWER_BOUND && aliveNeighbors <= SURVIVE_UPPER_BOUND);
    else return (aliveNeighbors >= BIRTH_LOWER_BOUND && aliveNeighbors <= BIRTH_UPPER_BOUND);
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
            BeginDrawing();
            ClearBackground(BLACK);
            Icons::drawTitle();
            Icons::drawStart();
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) START = Icons::isStartPressed();
            EndDrawing();
        } else {
            BeginDrawing();
            ClearBackground(BLACK);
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

            for (int row = 0; row < Icons::GRID_HEIGHT; row++) {
                for (int col = 0; col < Icons::GRID_WIDTH; col++) {
                    if (Icons::alive[row][col]) {
                        int tile_R = Icons::temperature[row][col].x;
                        int tile_G = Icons::temperature[row][col].y;
                        int tile_B = Icons::temperature[row][col].z;

                        if (tile_R == 250 && tile_B == 250) {
                            Icons::temperature[row][col].z = 0;
                            tile_B = 0;
                        }

                        if (ACTIVE) {
                            if (tile_R > 0) {
                                Icons::temperature[row][col].x -= 10;
                                tile_R -= 10;
                            }
                            if (tile_B < 250) {
                                Icons::temperature[row][col].z += 10;
                                tile_B += 10;
                            }
                        }

                        Color tileTemperature = {tile_R, tile_G, tile_B, 255};
                        DrawRectangle(col*Icons::TILE_SIZE+((Icons::SCREEN_WIDTH-(Icons::GRID_WIDTH*Icons::TILE_SIZE))/2), row*Icons::TILE_SIZE, Icons::TILE_SIZE, Icons::TILE_SIZE, tileTemperature);
                    } else {
                        int tile_R = Icons::temperature[row][col].x;
                        int tile_B = Icons::temperature[row][col].z;
                        if (!(tile_R == 250 && tile_B == 250)) {
                            Icons::temperature[row][col].x = 250;
                            Icons::temperature[row][col].z = 250;
                        }
                        DrawRectangleLines(col*Icons::TILE_SIZE+((Icons::SCREEN_WIDTH-(Icons::GRID_WIDTH*Icons::TILE_SIZE))/2), row*Icons::TILE_SIZE, Icons::TILE_SIZE, Icons::TILE_SIZE, WHITE);
                    }
                }
            }

            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                Vector2 mousePos = GetMousePosition();
                const int gridX = (mousePos.x/Icons::TILE_SIZE);
                const int gridY = (mousePos.y/Icons::TILE_SIZE);
                if (!ACTIVE && mousePos.y <= Icons::SIM_HEIGHT && DRAW) Icons::alive[gridY][gridX] = 1;
                else if (!ACTIVE && mousePos.y <= Icons::SIM_HEIGHT && !DRAW) Icons::alive[gridY][gridX] = 0;
            }

            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                if (Icons::isPlayPressed()) ACTIVE = !ACTIVE;
                else if (Icons::isPenPressed()) DRAW = !DRAW;
                else if (Icons::isClearPressed()) Icons::alive = std::vector<std::vector<bool>>(Icons::GRID_HEIGHT, std::vector<bool>(Icons::GRID_WIDTH, 0));
            }
            EndDrawing();
        }
    }

    CloseWindow();
    return 0;
}