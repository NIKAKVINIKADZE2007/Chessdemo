#include"piece.h"

Pawn::Pawn(Color c) : Piece(c) {}

char Pawn::getSymbol() const{
    return (this->color==Color::White) ? 'P' : 'p';
}

Rook::Rook(Color c) : Piece(c) {}


char Rook::getSymbol() const{
    return (this->color==Color::White) ? 'R' : 'r';
}


char Knight::getSymbol() const{
    return (this->color==Color::White) ? 'K' : 'k';
}


Knight::Knight(Color c) : Piece(c) {}


char Bishop::getSymbol() const{
    return (this->color==Color::White) ? 'B' : 'b';
}


Bishop::Bishop(Color c) : Piece(c) {}

char Queen::getSymbol() const{
    return (this->color==Color::White) ? 'Q' : 'q';
}

Queen::Queen(Color c) : Piece(c) {}


char King::getSymbol() const{
    return (this->color==Color::White) ? 'K' : 'k';
}

King::King(Color c) : Piece(c) {}