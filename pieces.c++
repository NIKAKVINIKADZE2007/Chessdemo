#include"piece.h"
#include "board.h"

Pawn::Pawn(Color c,int value) : Piece(c,value) {}

char Pawn::getSymbol() const{
    return (this->color==Color::White) ? 'P' : 'p';
}


std::vector<Pos> Pawn::getPseudoLegalMoves(Pos from, const Board& board) const{
    std::vector<Pos> moves;
    int dir=(this->color==Color::White) ? -1 : 1;
    int startRow=(this->color==Color::White) ? 6 : 1;

    Pos oneStep{from.row + dir, from.col};
    if (board.isInside(oneStep) && board.isEmpty(oneStep)) {
        moves.push_back(oneStep);
        Pos twoStep{from.row + 2 * dir, from.col};
        if (from.row == startRow && board.isInside(twoStep) && board.isEmpty(twoStep)) moves.push_back(twoStep);
    }

    for (int dc:{-1,1}){
        Pos diag{from.row + dir, from.col + dc};
        if (board.isInside(diag) && !board.isEmpty(diag) && !board.hasColorAt(diag,this->color))
        {
            moves.push_back(diag);
        }
    }
    return moves;
}

Rook::Rook(Color c,int value) : Piece(c,value) {}


char Rook::getSymbol() const{
    return (this->color==Color::White) ? 'R' : 'r';
}


std::vector<Pos> Rook::getPseudoLegalMoves(Pos from,const Board& board) const {
 std::vector<Pos> moves;
 int dirs[4][2]={{-1,0},{1,0},{0,-1},{0,1}};
 for (auto& d : dirs) {
    Pos currentPos{from.row+d[0],from.col+d[1]};
    while (board.isInside(currentPos)){
        if (board.isEmpty(currentPos)){
            moves.push_back(currentPos);
        }else {
            if (!board.hasColorAt(currentPos,this->color)) { moves.push_back(currentPos);}
            break;
        }
        currentPos.row+=d[0];
        currentPos.col+=d[1];
    }
 }
 return moves;
}


char Knight::getSymbol() const{
    return (this->color==Color::White) ? 'N' : 'n';
}


Knight::Knight(Color c,int value) : Piece(c,value) {}


std::vector<Pos> Knight::getPseudoLegalMoves(Pos from,const Board& board) const {
    std::vector<Pos> moves;
    int dirs[8][2]={{2,-1},{2,1},{-2,1},{-2,-1},{1,2},{1,-2},{-1,-2},{-1,2}};
    for (auto& d:dirs){
        Pos currentPos{from.row+d[0],from.col+d[1]};
        if (board.isInside(currentPos) && !board.hasColorAt(currentPos,this->color)) moves.push_back(currentPos);
    }
    return moves;
}


char Bishop::getSymbol() const{
    return (this->color==Color::White) ? 'B' : 'b';
}


Bishop::Bishop(Color c,int value) : Piece(c,value) {}

std::vector<Pos> Bishop::getPseudoLegalMoves(Pos from,const Board& board) const {
     std::vector<Pos> moves;
     int dirs[4][2]={{1,1},{1,-1},{-1,1},{-1,-1}};
     for (auto& d:dirs){
        Pos currentPos{from.row+d[0],from.col+d[1]};
        while (board.isInside(currentPos)){
            if (board.isEmpty(currentPos)){
                moves.push_back(currentPos);
            }else {
                if (!board.hasColorAt(currentPos,this->color)){moves.push_back(currentPos);}
                break;
            }
            currentPos.row+=d[0];
            currentPos.col+=d[1];
        }
     }
     return moves;

}

char Queen::getSymbol() const{
    return (this->color==Color::White) ? 'Q' : 'q';
}

Queen::Queen(Color c,int value) : Piece(c,value) {}


std::vector<Pos> Queen::getPseudoLegalMoves(Pos from, const Board& board) const {
        std::vector<Pos> moves;
        const int dirs[8][2] = {
            {-1, 0}, {1, 0}, {0, -1}, {0, 1},
            {-1, -1}, {-1, 1}, {1, -1}, {1, 1}
        };
        for (auto& d : dirs) {
            Pos curr{from.row + d[0], from.col + d[1]};
            while (board.isInside(curr)) {
                if (board.isEmpty(curr)) {
                    moves.push_back(curr);
                } else {
                    if (!board.hasColorAt(curr, color)) moves.push_back(curr);
                    break;
                }
                curr.row += d[0];
                curr.col += d[1];
            }
        }
        return moves;
    }


char King::getSymbol() const{
    return (this->color==Color::White) ? 'K' : 'k';
}

King::King(Color c,int value) : Piece(c,value) {}



std::vector<Pos> King::getPseudoLegalMoves(Pos from,const Board& board)const{
    std::vector<Pos> moves;
    int dirs[8][2]={{1,1},{1,-1},{1,0},{0,1},
    {0,-1},{-1,0},{-1,-1},{-1,1}};
    for (auto&d :dirs){
        Pos currentPos{from.row+d[0],from.col+d[1]};
        if (board.isInside(currentPos) && !board.hasColorAt(currentPos,this->color)) moves.push_back(currentPos);
    }
    return moves;

}
