#include"board.h"
#include <iostream>
#include <algorithm>

bool Board::isInside(Pos p)const {
    return p.col>=0 && p.col<8 && p.row>=0 && p.row<8;
}


bool Board::isEmpty(Pos p)const {
    if (!isInside(p)) return false;
    return this->grid[p.row][p.col]==nullptr;
}


bool Board::hasColorAt(Pos p,Color c)const {
    return !this->isEmpty(p) && grid[p.row][p.col]->getColor()==c;
}

void Board::setupBoard(){
    for (int r=0;r<8;r++){
        for (int c=0;c<8;c++){
            grid[r][c]=nullptr;
        }
    }

    grid[0][0] = std::make_unique<Rook>(Color::Black);
    grid[0][1] = std::make_unique<Knight>(Color::Black);
    grid[0][2] = std::make_unique<Bishop>(Color::Black);
    grid[0][3] = std::make_unique<Queen>(Color::Black);
    grid[0][4] = std::make_unique<King>(Color::Black);
    grid[0][5] = std::make_unique<Bishop>(Color::Black);
    grid[0][6] = std::make_unique<Knight>(Color::Black);
    grid[0][7] = std::make_unique<Rook>(Color::Black);
    for (int c = 0; c < 8; ++c)
        grid[1][c] = std::make_unique<Pawn>(Color::Black);

    // White pawns (row 6) & back rank (row 7)
    for (int c = 0; c < 8; ++c)
        grid[6][c] = std::make_unique<Pawn>(Color::White);
    grid[7][0] = std::make_unique<Rook>(Color::White);
    grid[7][1] = std::make_unique<Knight>(Color::White);
    grid[7][2] = std::make_unique<Bishop>(Color::White);
    grid[7][3] = std::make_unique<Queen>(Color::White);
    grid[7][4] = std::make_unique<King>(Color::White);
    grid[7][5] = std::make_unique<Bishop>(Color::White);
    grid[7][6] = std::make_unique<Knight>(Color::White);
    grid[7][7] = std::make_unique<Rook>(Color::White);
}

Board::Board() {
    setupBoard();
}


void Board::printBoard() const {
    std::cout << "\n";
    for (int r = 0; r < 8; ++r) {
        std::cout << (8 - r) << "  ";
        for (int c = 0; c < 8; ++c) {
            if (grid[r][c]) {
                std::cout << grid[r][c]->getSymbol() << ' ';
            } else {
                std::cout << ". ";
            }
        }
        std::cout << "\n";
    }
    std::cout << "\n   a b c d e f g h\n\n";
}

bool Board::movePiece(Pos from,Pos to){
    if (!this->isInside(from) || !this->isInside(to) || this->isEmpty(from)) return false;


    Piece* piece = grid[from.row][from.col].get();
    if (piece->getColor()!=this->currentTurn) return false;

    std::vector<Pos> validMoves = piece->getPseudoLegalMoves(from, *this);
    if (std::find(validMoves.begin(), validMoves.end(), to) == validMoves.end()) {
        return false;
    }

    grid[to.row][to.col] = std::move(grid[from.row][from.col]);
    currentTurn = (currentTurn == Color::White) ? Color::Black : Color::White;
    return true;
}
