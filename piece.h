#pragma once
#include "types.h"
#include "Board.h"

class Pawn:public Piece{
    Pawn(Color c);
    char getSymbol() const override;
    std::vector<Pos> getPseudoLegalMoves(Pos from, const Board& board) const override;

};


class Knight:public Piece{
    Knight(Color c);
    char getSymbol() const override;
    std::vector<Pos> getPseudoLegalMoves(Pos from, const Board& board) const override;
};


class Rook:public Piece{
    Rook(Color c);
    char getSymbol() const override;
    std::vector<Pos> getPseudoLegalMoves(Pos from, const Board& board) const override;

};


class Queen:public Piece{
    Queen(Color c);
    char getSymbol() const override;
    std::vector<Pos> getPseudoLegalMoves(Pos from, const Board& board) const override;
};

class Bishop : public Piece {
public:
    Bishop(Color c);
    char getSymbol() const override;
    std::vector<Pos> getPseudoLegalMoves(Pos from, const Board& board) const override;
};


class King : public Piece {
public:
    King(Color c);
    char getSymbol() const override;
    std::vector<Pos> getPseudoLegalMoves(Pos from, const Board& board) const override;
};