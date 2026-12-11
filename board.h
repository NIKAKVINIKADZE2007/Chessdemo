
#pragma once
#include "piece.h"


class Board {
private:
    std::unique_ptr<Piece> grid[8][8];
    Color currentTurn = Color::White;

public:
    Board();
    std::map<char, sf::Texture> textures;
    float TILE_SIZE=100.0f;
    const sf::Color darkSquare{181, 136, 99};
    const sf::Color lightSquare{240, 217, 181};
    sf::RenderWindow window;
    

    bool isCheckmate(Color c);
    bool hasLegalMove(Color c);
    bool isInside(Pos p) const;
    bool isEmpty(Pos p) const;
    bool hasColorAt(Pos p, Color c) const;
    bool isCheck(Color c) const;
    bool loadPiaces();
    Color getTurn() const { return currentTurn; }
    char getPieceAt(Pos p) const;
    

  
    void setupBoard();
    void printBoard();
    void drawSquare(Pos p);
    bool movePiece(Pos from, Pos to);
};

