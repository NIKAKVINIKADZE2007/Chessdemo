
#pragma once
#include "piece.h"


class Board {
private:
    std::unique_ptr<Piece> grid[8][8];
    Color currentTurn = Color::White;
    bool boardFlipped = false;

public:
    Board();
    std::map<char, sf::Texture> textures;
    float TILE_SIZE=100.0f;
    const sf::Color darkSquare{181, 136, 99};
    const sf::Color lightSquare{240, 217, 181};
    sf::RenderWindow window;

    Piece* selectedPiece=nullptr;
    Pos selectedPiecePos{-1,-1};
    std::vector<Pos> selectedMoves;


    std::vector<std::unique_ptr<Piece>> capturedByWhite;
    std::vector<std::unique_ptr<Piece>> capturedByBlack;
    

    bool isCheckmate(Color c);
    bool hasLegalMove(Color c);
    bool isInside(Pos p) const;
    bool isStalemate(Color c);
    bool isEmpty(Pos p) const;
    bool hasColorAt(Pos p, Color c) const;
    bool isCheck(Color c) const;
    std::vector<Pos> getLegalMoves(Pos from);
    bool loadPiaces();
    Color getTurn() const { return currentTurn; }
    char getPieceAt(Pos p) const;
    
    

    void showCheckMateBanner(const std::string& message, const sf::Font& font, bool fontLoaded);
    char showPromotionOptions(Color color);
    void setupBoard();
    void restartGame();
    void drawRestartOption(bool fontLoaded, const sf::Font& font);
    void printBoard();
    void drawSquare(Pos p, sf::RectangleShape& square, sf::CircleShape& moveMarker);
    bool movePiece(Pos from, Pos to);
    void drawCapturedPieces();
};

