#include <raylib.h>

#include <string>

#include "inc/globs.hpp"
void DrawBoard(tTheme currentTheme) {
    Texture2D background = currentTheme.whiteBackground;
    int i = padding, j = padding;
    Rectangle srcRec = {0.0f, 0.0f, (float)background.width, (float)background.height};
    Rectangle dstRec = {(float)i, (float)j, (float)(boardHeight), (float)(boardHeight)};
    Vector2 origin = {0.0f, 0.0f};
    DrawTexturePro(background, srcRec, dstRec, origin, 0.0f, WHITE);
}
void DrawPiece(int curpiece, int x, int y, tTheme currentTheme) {
    bool isWhite = ((x & 1) == (y & 1));
    /// NOTE: i am thinking about not drawing cells one by one, but in every turn drawing the entire board before anythink as Texture
    int i = padding + cellWidth * x, j = padding + cellHeight * y;
    Texture2D& background = (isWhite ? currentTheme.whiteBackground : currentTheme.blackBackground);
    Rectangle srcRec = {0.0f, 0.0f, (float)background.width, (float)background.height};
    Rectangle dstRec = {(float)i, (float)j, (float)(cellWidth), (float)(cellHeight)};
    Vector2 origin = {0.0f, 0.0f};
    // DrawTexturePro(background, srcRec, dstRec, origin, 0.0f, WHITE);
    if (curpiece == 1)
        return;
    Texture2D piece;
    switch (curpiece) {
        case 1:  /// FREE
            ;
            break;
        case 2:  /// White Pawn
            piece = currentTheme.whitePawn;
            break;
        case 3:  /// White Rock
            piece = currentTheme.whiteRock;
            break;
        case 4:  /// White knight
            piece = currentTheme.whiteKnight;
            break;
        case 5:  /// White Bishop
            piece = currentTheme.whiteBishop;
            break;
        case 6:  /// White Queen
            piece = currentTheme.whiteQueen;
            break;
        case 7:  /// White King
            piece = currentTheme.whiteKing;
            break;
        case 8:  /// Black Pawn
            piece = currentTheme.blackPawn;
            break;
        case 9:  /// Black Rock
            piece = currentTheme.blackRock;
            break;
        case 10:  /// Black knight
            piece = currentTheme.blackKnight;
            break;
        case 11:  /// Black Bishop
            piece = currentTheme.blackBishop;
            break;
        case 12:  /// Black Queen
            piece = currentTheme.blackQueen;
            break;
        case 13:  /// Black King
            piece = currentTheme.blackKing;
            break;
    }
    Rectangle pieceRec = {0.0f, 0.0f, (float)piece.width, (float)piece.height};
    DrawTexturePro(piece, pieceRec, dstRec, origin, 0.0f, WHITE);
}
