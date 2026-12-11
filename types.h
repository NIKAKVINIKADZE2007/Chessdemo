#pragma once
#include <vector>
#include <SFML/Graphics.hpp>
#include <memory>
#include <iostream>
#include <string>
#include<map>
#include<algorithm>
enum class Color { White, Black };


struct Pos {
    int row;
    int col;
    bool operator==(const Pos& other) const {
        return row == other.row && col == other.col;
    }
};


class Board;

class Piece {
protected:
    Color color;

public:
    Piece(Color c) {
        this->color=c;
    }
    
    // Crucial in C++: always include a virtual destructor in a base class
    virtual ~Piece() = default;

    Color getColor() const { return color; }

    virtual char getSymbol() const = 0;
    virtual std::vector<Pos> getPseudoLegalMoves(Pos from, const Board& board) const = 0;
};
