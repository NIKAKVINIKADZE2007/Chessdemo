#include"board.h"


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

    grid[0][0] = std::make_unique<Rook>(Color::Black,5);
    grid[0][1] = std::make_unique<Knight>(Color::Black,3);
    grid[0][2] = std::make_unique<Bishop>(Color::Black,3);
    grid[0][3] = std::make_unique<Queen>(Color::Black,9);
    grid[0][4] = std::make_unique<King>(Color::Black,0);
    grid[0][5] = std::make_unique<Bishop>(Color::Black,3);
    grid[0][6] = std::make_unique<Knight>(Color::Black,3);
    grid[0][7] = std::make_unique<Rook>(Color::Black,5);
    for (int c = 0; c < 8; ++c)
        grid[1][c] = std::make_unique<Pawn>(Color::Black,1);

    // White pawns (row 6) & back rank (row 7)
    for (int c = 0; c < 8; ++c)
        grid[6][c] = std::make_unique<Pawn>(Color::White,1);
    grid[7][0] = std::make_unique<Rook>(Color::White,5);
    grid[7][1] = std::make_unique<Knight>(Color::White,3);
    grid[7][2] = std::make_unique<Bishop>(Color::White,3);
    grid[7][3] = std::make_unique<Queen>(Color::White,9);
    grid[7][4] = std::make_unique<King>(Color::White,0);
    grid[7][5] = std::make_unique<Bishop>(Color::White,3);
    grid[7][6] = std::make_unique<Knight>(Color::White,3);
    grid[7][7] = std::make_unique<Rook>(Color::White,5);
}

Board::Board() {
    setupBoard();
}

void Board::restartGame() {
    capturedByWhite.clear();
    capturedByBlack.clear();
    currentTurn = Color::White;
    selectedPiece = nullptr;
    selectedPiecePos = {-1, -1};
    selectedMoves.clear();
    setupBoard();
}


bool Board::movePiece(Pos from,Pos to){
    if (!this->isInside(from) || !this->isInside(to) || this->isEmpty(from)) return false;


    Piece* piece = grid[from.row][from.col].get();
    if (piece->getColor()!=this->currentTurn) return false;

    std::vector<Pos> validMoves = piece->getPseudoLegalMoves(from, *this);
    if (std::find(validMoves.begin(), validMoves.end(), to) == validMoves.end()) {
        return false;
    }

    if (!isEmpty(to) && std::toupper(grid[to.row][to.col]->getSymbol()) == 'K') {
        return false;
    }

    std::unique_ptr<Piece> capturedPiece = std::move(grid[to.row][to.col]);
    grid[to.row][to.col] = std::move(grid[from.row][from.col]);

    bool stillcheck=this->isCheck(this->currentTurn);

    if (stillcheck){
        grid[from.row][from.col] = std::move(grid[to.row][to.col]);
        grid[to.row][to.col] = std::move(capturedPiece); 
        return false;
        
    }


    const int promotionRow = piece->getColor() == Color::White ? 0 : 7;
    if (piece->getSymbol() == (piece->getColor() == Color::White ? 'P' : 'p') &&
        to.row == promotionRow) {
        const Color pawnColor = piece->getColor();
        const char choice = showPromotionOptions(pawnColor);
        if (choice == '\0') {
            grid[from.row][from.col] = std::move(grid[to.row][to.col]);
            grid[to.row][to.col] = std::move(capturedPiece);
            return false;
        }

        switch (choice) {
            case 'Q': grid[to.row][to.col] = std::make_unique<Queen>(pawnColor, 9); break;
            case 'R': grid[to.row][to.col] = std::make_unique<Rook>(pawnColor, 5); break;
            case 'B': grid[to.row][to.col] = std::make_unique<Bishop>(pawnColor, 3); break;
            case 'N': grid[to.row][to.col] = std::make_unique<Knight>(pawnColor, 3); break;
        }

    }

    if (capturedPiece!=nullptr){
        if (capturedPiece->getColor()==Color::White){
            capturedByBlack.push_back(std::move(capturedPiece));
        }else {
            capturedByWhite.push_back(std::move(capturedPiece));
        }
    }


    currentTurn = (currentTurn == Color::White) ? Color::Black : Color::White;
    selectedPiece=nullptr;
    selectedPiecePos={-1,-1};
    selectedMoves.clear();



    return true;
}



bool Board::isCheck(Color kingColor)const{
    Pos kingPos{-1, -1};
    char KingC=(kingColor==Color::White) ? 'K' : 'k';
    for (int r=0;r<8;r++)
        for (int c=0;c<8;c++)
            if (!this->isEmpty({r,c}) && grid[r][c].get()->getSymbol()==KingC){
                kingPos={r,c};
            }

    if (!isInside(kingPos)) return false;

  Color enemyColor=(kingColor==Color::White) ? Color::Black : Color::White;

  int straight[4][2]={{-1,0},{1,0},{0,-1},{0,1}};

  for (auto&d:straight){
    Pos currentPos{kingPos.row+d[0],kingPos.col+d[1]};
    while (this->isInside(currentPos)){
        if (!this->isEmpty(currentPos)){
            if (hasColorAt(currentPos,enemyColor)){
                char type = std::toupper(grid[currentPos.row][currentPos.col]->getSymbol());
                    if (type == 'R' || type == 'Q') return true;
            }
            break;
        }
        currentPos.row+=d[0];
        currentPos.col+=d[1];
    }
  }

  int diag[4][2]={{1,1},{1,-1},{-1,1},{-1,-1}};
    for (auto&d:diag){
        Pos currentPos{kingPos.row+d[0],kingPos.col+d[1]};
        while (this->isInside(currentPos)){
            if (!this->isEmpty(currentPos))
            {
                if (hasColorAt(currentPos,enemyColor)){
                    char type = std::toupper(grid[currentPos.row][currentPos.col]->getSymbol());
                    if (type == 'B' || type == 'Q') return true;
                }
                // A piece blocks every square farther along this ray.
                break;
            }
        currentPos.row+=d[0];
        currentPos.col+=d[1];
    }
    }

    int nightJusmp[8][2]={{2,-1},{2,1},{-2,1},{-2,-1},{1,2},{1,-2},{-1,-2},{-1,2}};
    for (auto& d:nightJusmp){
         Pos currentPos{kingPos.row+d[0],kingPos.col+d[1]};
         if (this->isInside(currentPos) && this->hasColorAt(currentPos,enemyColor)){
            char type=std::toupper(grid[currentPos.row][currentPos.col]->getSymbol());
            if (type=='N') return true;
         }
    }

   int pawnDir = (kingColor == Color::White) ? -1 : 1;
    for (int dc : {-1, 1}) {
        Pos p{kingPos.row + pawnDir, kingPos.col + dc};
        if (isInside(p) && hasColorAt(p, enemyColor) &&
            std::toupper(grid[p.row][p.col]->getSymbol()) == 'P') {
            return true;
        }
    }

    
    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) continue;
            Pos p{kingPos.row + dr, kingPos.col + dc};
            if (isInside(p) && hasColorAt(p, enemyColor) &&
                std::toupper(grid[p.row][p.col]->getSymbol()) == 'K') {
                return true;
            }
        }
    }

    return false;
}

std::vector<Pos> Board::getLegalMoves(Pos from) {
    std::vector<Pos> legalMoves;
    if (!isInside(from) || isEmpty(from)) return legalMoves;

    Piece* piece = grid[from.row][from.col].get();
    Color movingColor = piece->getColor();
    for (Pos to : piece->getPseudoLegalMoves(from, *this)) {
        if (!isEmpty(to) && std::toupper(grid[to.row][to.col]->getSymbol()) == 'K') {
            continue;
        }

        std::unique_ptr<Piece> capturedPiece = std::move(grid[to.row][to.col]);
        grid[to.row][to.col] = std::move(grid[from.row][from.col]);
        bool leavesKingSafe = !isCheck(movingColor);
        grid[from.row][from.col] = std::move(grid[to.row][to.col]);
        grid[to.row][to.col] = std::move(capturedPiece);

        if (leavesKingSafe) legalMoves.push_back(to);
    }
    return legalMoves;
}


bool Board::hasLegalMove(Color color){
    for (int r=0;r<8;r++){
        for (int c=0;c<8;c++){
            if (!hasColorAt({r,c},color)) continue;


           for (auto& moves:grid[r][c]->getPseudoLegalMoves({r,c},*this)){
            if (!isEmpty(moves) && std::toupper(grid[moves.row][moves.col]->getSymbol()) == 'K') {
                continue;
            }

            std::unique_ptr<Piece> movedTo = std::move(grid[moves.row][moves.col]);
            grid[moves.row][moves.col]=std::move(grid[r][c]);

            bool isSafe = !this->isCheck(color);

            grid[r][c]=std::move(grid[moves.row][moves.col]);
            grid[moves.row][moves.col]=std::move(movedTo);

            if (isSafe) return true;
            }
        
        }
    }   

return false;
}


bool Board::isCheckmate(Color c){
    return isCheck(c) && !hasLegalMove(c);
}

bool Board::isStalemate(Color c){
    return !isCheck(c) && !hasLegalMove(c);
}



char Board::getPieceAt(Pos p) const{
    if (!isInside(p) || isEmpty(p)) return '.';
    return this->grid[p.row][p.col]->getSymbol();
}
