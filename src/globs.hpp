#pragma once
 
#include <raylib.h>
#include <string>
#define ROWS 8
#define COLS 8

constexpr int screenWidth = 1200, screenHeight = 1200;
constexpr int padding = 100;
constexpr int boardWidth = screenWidth - padding * 2, boardHeight = screenHeight - padding * 2;

constexpr int cellWidth = boardWidth / COLS, cellHeight = boardHeight / ROWS;

enum GameState {
    START,
    PLAYING,
    LOSE,
    WIN
};

struct Cell {
    int i, j;
    std::string piece;
    bool isFree;
    Color color;

    void DrawCell(void) {
        DrawRectangle(i * cellWidth + padding, j * cellHeight + padding, cellWidth, cellHeight, color);
    }
};
void StartGuiDraw(GameState &state, int &level);

