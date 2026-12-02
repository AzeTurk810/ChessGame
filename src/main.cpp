/*
 * Hi this is project for fun, I would REALLY LIKED after SAT and AP's to develop a GOOD games
 */
#include <raylib.h>

#include <algorithm>
#include <cassert>
#include <cstdio>
#include <iostream>
#include <ostream>
#include <string>
#define RAYGUI_IMPLEMENTATION
#include <enet/enet.h>
#include <raygui.h>

#include <cstdlib>
#include <ctime>

#include "inc/client.hpp"
#include "inc/globs.hpp"

tTheme currentTheme;
std::string HOME_DIR = "./";
Color BlackCellColor = BROWN;
Color WhiteCellColour = WHITE;
CurrentMove currentTurn = white;
struct Point {
    int x, y;
};

Point selecetCell = {-1, -1};

inline void Draw(void);
inline void ResetGame(void);
inline void DrawIndexs(void);
inline bool IndexIsValid(int i, int j);
inline void Select(int i, int j);
inline void MovePiece(int i, int j);
inline void DrawSelected();
inline std::string FINDDIR(std::string dir);
Sound move1;
Cell grid[COLS][ROWS];

int main(int argc, char** argv) {
    srand(time(0));
    std::string theme = "Set2";

    InitWindow(screenWidth, screenHeight, "Raylib ChessGame");
    InitAudioDevice();
    SetTargetFPS(60);
    ResetGame();
    /// WARNING:
    std::string path = FINDDIR("resources/images/" + theme + "/Background/whiteBG.png");
    assert(FileExists(path.c_str()) && "Error: White background image file not found!");
    currentTheme.whiteBackground = LoadTexture(path.c_str());
    {  /// White Pawn
        std::string path = FINDDIR("resources/images/" + theme + "/White/pawn.png");
        assert(FileExists(path.c_str()) && "Error: White pawn image file not found!");
        currentTheme.whitePawn = LoadTexture(path.c_str());
    }
    {  /// White Knight
        std::string path = FINDDIR("resources/images/" + theme + "/White/knight.png");
        assert(FileExists(path.c_str()) && "Error: White knight image file not found!");
        currentTheme.whiteKnight = LoadTexture(path.c_str());
    }
    {  /// White Bishop
        std::string path = FINDDIR("resources/images/" + theme + "/White/bishop.png");
        assert(FileExists(path.c_str()) && "Error: White bishop image file not found!");
        currentTheme.whiteBishop = LoadTexture(path.c_str());
    }
    {  /// White Rook
        std::string path = FINDDIR("resources/images/" + theme + "/White/rook.png");
        assert(FileExists(path.c_str()) && "Error: White rook image file not found!");
        currentTheme.whiteRock = LoadTexture(path.c_str());
    }
    {  /// White King
        std::string path = FINDDIR("resources/images/" + theme + "/White/king.png");
        assert(FileExists(path.c_str()) && "Error: White king image file not found!");
        currentTheme.whiteKing = LoadTexture(path.c_str());
    }
    {  /// White Queen
        std::string path = FINDDIR("resources/images/" + theme + "/White/queen.png");
        assert(FileExists(path.c_str()) && "Error: White queen image file not found!");
        currentTheme.whiteQueen = LoadTexture(path.c_str());
    }
    {  /// Black Pawn
        std::string path = FINDDIR("resources/images/" + theme + "/Black/pawn.png");
        assert(FileExists(path.c_str()) && "Error: Black pawn image file not found!");
        currentTheme.blackPawn = LoadTexture(path.c_str());
    }
    {  /// Black Knight
        std::string path = FINDDIR("resources/images/" + theme + "/Black/knight.png");
        assert(FileExists(path.c_str()) && "Error: Black knight image file not found!");
        currentTheme.blackKnight = LoadTexture(path.c_str());
    }
    {  /// Black Bishop
        std::string path = FINDDIR("resources/images/" + theme + "/Black/bishop.png");
        assert(FileExists(path.c_str()) && "Error: Black bishop image file not found!");
        currentTheme.blackBishop = LoadTexture(path.c_str());
    }
    {  /// Black Rook
        std::string path = FINDDIR("resources/images/" + theme + "/Black/rook.png");
        assert(FileExists(path.c_str()) && "Error: Black rook image file not found!");
        currentTheme.blackRock = LoadTexture(path.c_str());
    }
    {  /// Black King
        std::string path = FINDDIR("resources/images/" + theme + "/Black/king.png");
        assert(FileExists(path.c_str()) && "Error: Black king image file not found!");
        currentTheme.blackKing = LoadTexture(path.c_str());
    }
    {  /// Black Queen
        std::string path = FINDDIR("resources/images/" + theme + "/Black/queen.png");
        assert(FileExists(path.c_str()) && "Error: Black queen image file not found!");
        currentTheme.blackQueen = LoadTexture(path.c_str());
    }
    {  /// 1Move
        std::string path = FINDDIR((std::string) "resources/sounds/" + "1move_1.mp3");
        assert(FileExists(path.c_str()) && "Error: Black queen image file not found!");
        move1 = LoadSound(path.c_str());
    }
    currentTheme.Selected = BLUE;
    currentTheme.Background = BLANK;
    client client;
    client.clientInitilaze();
    client.clientCreate();
    /// Every Frame
    while (!WindowShouldClose()) {
        BeginDrawing();
        Draw();
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 mPos = GetMousePosition();
            int indexI = (mPos.x - padding) / cellWidth;
            int indexJ = (mPos.y - padding) / cellHeight;
            if (IndexIsValid(indexI, indexJ)) {
                Select(indexI, indexJ);
            }
        }
        EndDrawing();
    }
    UnloadSound(move1);
    CloseAudioDevice();
    CloseWindow();
    client.clientRemove();
    client.clientDeinitilaze();
    return 0;
}

inline void Draw(void) {
    ClearBackground(currentTheme.Background);
    DrawBoard(currentTheme);
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            DrawPiece(grid[i][j].piece, i, j, currentTheme);
        }
    }
    DrawIndexs();
    DrawSelected();
}

inline void initGrid(void) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            Color curColor = ((i + j) & 1) ? BlackCellColor : WhiteCellColour;
            grid[i][j] = (Cell){.i = i, .j = j, .piece = 1, .isFree = true, .color = curColor};
        }
    }
    for (int i = 0; i < COLS; i++) {
        grid[i][6].piece = 2;
    }
    grid[0][7].piece = 3;
    grid[7][7].piece = 3;
    grid[6][7].piece = 4;
    grid[1][7].piece = 4;
    grid[2][7].piece = 5;
    grid[5][7].piece = 5;
    grid[3][7].piece = 6;
    grid[4][7].piece = 7;
    for (int i = 0; i < COLS; i++) {
        grid[i][1].piece = 8;
    }
    grid[0][0].piece = 9;
    grid[7][0].piece = 9;
    grid[6][0].piece = 10;
    grid[1][0].piece = 10;
    grid[2][0].piece = 11;
    grid[5][0].piece = 11;
    grid[3][0].piece = 12;
    grid[4][0].piece = 13;
}

inline void DrawIndexs(void) {
    for (int i = 0; i < ROWS; i++) {
        std::string curchar = "a";
        curchar[0] += i;
        int posX = cellHeight * i + cellHeight / 2 + padding - 14;
        int posY = boardHeight + padding + 10;
        DrawText(curchar.c_str(), posX, posY, 28, RED);
    }
    for (int j = 0; j < COLS; j++) {
        std::string curchar = "8";
        curchar[0] -= j;
        int posX = padding - 14 - 10;
        int posY = cellWidth * j + cellWidth / 2 + padding - 14;
        DrawText(curchar.c_str(), posX, posY, 28, RED);
    }
}

inline void ResetGame(void) {
    initGrid();
}

std::string FINDDIR(std::string dir) {
    return (std::string(HOME_DIR) + dir);
}

bool IndexIsValid(int i, int j) {
    return std::min(i, j) >= 0 && std::max(i, j) < COLS;
}

inline void Select(int i, int j) {
    if (grid[i][j].piece == 1 && selecetCell.x == -1)
        return;
    if (currentTurn == white && grid[i][j].piece > 7 && selecetCell.x == -1)
        return;
    if (currentTurn == black && grid[i][j].piece < 8 && selecetCell.x == -1)
        return;
    Point nxt = {(int)i, (int)j};
    if (nxt.x == selecetCell.x && nxt.y == selecetCell.y) {
        selecetCell = {(int)-1, (int)-1};
        return;
    }
    if (selecetCell.x == -1) {
        selecetCell = nxt;
    } else {
        MovePiece(i, j);
        selecetCell = {(int)-1, (int)-1};
    }
}

inline void MovePiece(int i, int j) {
    assert(selecetCell.x != -1);
    grid[i][j].piece = grid[selecetCell.x][selecetCell.y].piece;
    grid[selecetCell.x][selecetCell.y].piece = 1;
    PlaySound(move1);
    currentTurn = (currentTurn == white ? black : white);
}

inline void DrawSelected() {
    if (selecetCell.x == -1)
        return;
    int i = padding + selecetCell.x * cellWidth;
    int j = padding + selecetCell.y * cellHeight;
    DrawRectangle(i, j, cellWidth, cellHeight, currentTheme.Selected);
}
