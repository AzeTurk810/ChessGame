#pragma once

#include "theme.hpp"
#include <raylib.h>
#include <string>
#define ROWS 8
#define COLS 8

constexpr int screenWidth = 1200, screenHeight = 1200;
constexpr int padding = 100;
constexpr int boardWidth = screenWidth - padding * 2, boardHeight = screenHeight - padding * 2;

constexpr int cellWidth = boardWidth / COLS, cellHeight = boardHeight / ROWS;

enum CurrentMove {
    white,
    black
};

enum GameState {
    START,
    PLAYING,
    LOSE,
    WIN
};

struct Cell {
    int i, j;
    int piece;
    bool isFree;
    Color color;
};
void DrawBoard(tTheme currentTheme);
void DrawPiece(int curpiece, int x, int y, tTheme currentTheme);
void StartGuiDraw(GameState &state, int &level);
