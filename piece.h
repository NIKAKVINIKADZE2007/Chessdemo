#pragma once
#include "types.h"
class Board;

class Pawn:public Piece{
public:
    Pawn(Color c,int value);
    char getSymbol() const override;
    std::vector<Pos> getPseudoLegalMoves(Pos from, const Board& board) const override;

};


class Knight:public Piece{
public:
    Knight(Color c,int value);
    char getSymbol() const override;
    std::vector<Pos> getPseudoLegalMoves(Pos from, const Board& board) const override;
};


class Rook:public Piece{
public:
    Rook(Color c,int value);
    char getSymbol() const override;
    std::vector<Pos> getPseudoLegalMoves(Pos from, const Board& board) const override;

};


class Queen:public Piece{
public:
    Queen(Color c,int value);
    char getSymbol() const override;
    std::vector<Pos> getPseudoLegalMoves(Pos from, const Board& board) const override;
};

class Bishop : public Piece {
public:
    Bishop(Color c,int value);
    char getSymbol() const override;
    std::vector<Pos> getPseudoLegalMoves(Pos from, const Board& board) const override;
};


class King : public Piece {
public:
    King(Color c,int value);
    char getSymbol() const override;
    std::vector<Pos> getPseudoLegalMoves(Pos from, const Board& board) const override;
};
