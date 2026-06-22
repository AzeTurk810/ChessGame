#pragma once
#define RAYGUI_IMPLEMENTATION
#include "globs.hpp"
#include <cstdlib>
#include <ctime>
#include <raygui.h>
#include <raylib.h>

inline void Draw(void);
inline void ResetGame(void);
Cell grid[COLS][ROWS];

int main() {
    srand(time(0));

    InitWindow(screenWidth, screenHeight, "Raylib ChessGame");
    InitAudioDevice();
    SetTargetFPS(60);
    ResetGame();
    /// Every Frame
    while (!WindowShouldClose()) {
        BeginDrawing();
        Draw();
        EndDrawing();
    }
    CloseAudioDevice();
    CloseWindow();
    return 0;
}

inline void Draw(void) {
    ClearBackground(GREEN);
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j].DrawCell();
        }
    }
}

inline void initGrid(void) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            Color curColor = ((i + j) & 1) ? BROWN : WHITE;
            grid[i][j] = (Cell) {.i = i, .j = j, .piece = "empty", .isFree = true, .color = curColor};
        }
    }
}

inline void ResetGame(void) {
    initGrid();
}
