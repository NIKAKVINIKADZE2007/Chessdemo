
#pragma once
#include "piece.h"
#include <memory>

class Board {
private:
    std::unique_ptr<Piece> grid[8][8];
    Color currentTurn = Color::White;

public:
    Board();

    bool isCheckmate(Color c);
    bool hasLegalMove(Color c);
    bool isInside(Pos p) const;
    bool isEmpty(Pos p) const;
    bool hasColorAt(Pos p, Color c) const;
    bool isCheck(Color c) const;
    Color getTurn() const { return currentTurn; }
    Piece getPieceAt(Pos p);

  
    void setupBoard();
    void printBoard() const;
    bool movePiece(Pos from, Pos to);
};
