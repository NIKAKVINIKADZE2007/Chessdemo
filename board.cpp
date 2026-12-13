#include"board.h"

 std::pair<char, std::string> pieceFiles[]={
        {'P', "assets/wp.png"}, {'R', "assets/wr.png"}, {'N', "assets/wn.png"},
        {'B', "assets/wb.png"}, {'Q', "assets/wq.png"}, {'K', "assets/wk.png"},
        {'p', "assets/bp.png"}, {'r', "assets/br2.png"}, {'n', "assets/bn.png"},
        {'b', "assets/bb.png"}, {'q', "assets/bq.png"}, {'k', "assets/bk.png"}
};

bool Board::loadPiaces(){
    for (const auto& [sym, path] : pieceFiles) {
        if (!textures[sym].loadFromFile(path)) {
            std::cerr << "Could not load " << path << "\n";
            return false;
        }
        textures[sym].setSmooth(true);
    }
    return true;

}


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


void Board::printBoard(){
    this->loadPiaces();
    window.create(sf::VideoMode({1200, 800}), "Chess SFML");

    Pos selectedSquare{-1, -1};

   
    sf::RectangleShape square({TILE_SIZE, TILE_SIZE});
    sf::CircleShape moveMarker(TILE_SIZE / 4);
    moveMarker.setFillColor({70, 135, 85, 190});

    bool gameOver = false;
    std::string gameOverMessage;
    sf::Font font;
    const bool fontLoaded = font.openFromFile("C:/Windows/Fonts/arial.ttf");
    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouse->button == sf::Mouse::Button::Left) {
                    if (gameOver) continue;

                    int x = mouse->position.x;
                    int y = mouse->position.y;
                    if (x < 200 || x >= 200 + 8 * TILE_SIZE ||
                        y < 0 || y >= 8 * TILE_SIZE) {
                        continue;
                    }

                    int col = (x - 200) / static_cast<int>(TILE_SIZE);
                    int row = y / static_cast<int>(TILE_SIZE);
                    Pos clicked{row, col};

                    if (this->hasColorAt(clicked, this->getTurn())) {
                        selectedSquare = clicked;
                        selectedPiece = grid[row][col].get();
                        selectedPiecePos = clicked;
                        selectedMoves = getLegalMoves(selectedPiecePos);
                    } else if (selectedSquare.row != -1) {
                        bool moveSucceeded = this->movePiece(selectedSquare, clicked);
                        selectedSquare = {-1, -1};
                        selectedPiece = nullptr;
                        selectedPiecePos = {-1, -1};
                        selectedMoves.clear();

                        if (moveSucceeded) {
                            Color sideToMove = this->getTurn();
                            if (this->isCheckmate(sideToMove)) {
                                gameOverMessage = sideToMove == Color::White
                                    ? "Black wins by checkmate!"
                                    : "White wins by checkmate!";
                                gameOver = true;
                            } else if (this->isStalemate(sideToMove)) {
                                gameOverMessage = "Game over: stalemate";
                                gameOver = true;
                            }
                        }
                    }
                }
            }
        }

        window.clear(sf::Color(40, 40, 40));
        for (int r=0;r<8;r++){
            for (int c=0;c<8;c++){
                drawSquare({r,c}, square, moveMarker);
            }
        }
        drawCapturedPieces();

        if (gameOver) {

            showCheckMateBanner(gameOverMessage, font, fontLoaded);
        }


        window.display();
    }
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


void Board::showCheckMateBanner(const std::string& messageText, const sf::Font& font, bool fontLoaded) {
    sf::RectangleShape panel({600.f, 180.f});
    panel.setPosition({300.f, 310.f});
    panel.setFillColor({25, 30, 35, 235});
    window.draw(panel);

    if (!fontLoaded) return;

    sf::Text message(font, messageText, 36);
    message.setFillColor(sf::Color::White);
    const float textWidth = message.getLocalBounds().size.x;
    message.setPosition({600.f - textWidth / 2.f, 375.f});
    window.draw(message);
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
            // A piece blocks every square farther along this ray.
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


void Board::drawSquare(Pos pos, sf::RectangleShape& square, sf::CircleShape& moveMarker){
    square.setFillColor((pos.row + pos.col) % 2 == 0 ? lightSquare : darkSquare);
    square.setPosition({200 + pos.col * TILE_SIZE, pos.row * TILE_SIZE});
    window.draw(square);

    char sym=this->getPieceAt(pos);

    if (selectedPiece!=nullptr){
        if (std::find(selectedMoves.begin(), selectedMoves.end(), pos) != selectedMoves.end()){
            moveMarker.setPosition({200 + pos.col * TILE_SIZE + TILE_SIZE / 4,
                                    pos.row * TILE_SIZE + TILE_SIZE / 4});
            this->window.draw(moveMarker);
        }
    }

    if (sym=='.') return;
    sf::Sprite sprite(textures.at(sym));
    sf::Vector2u texSize = textures.at(sym).getSize();
    sprite.setScale({TILE_SIZE / texSize.x, TILE_SIZE / texSize.y});
    sprite.setPosition({200 + pos.col * TILE_SIZE, pos.row * TILE_SIZE});
    window.draw(sprite);

}

void Board::drawCapturedPieces(){
    float panelX=170;
    float panely=10;
    
    for (const auto& piece:capturedByBlack){
        const auto size = textures.at(piece->getSymbol()).getSize();
        sf::Sprite sprite(textures.at(piece->getSymbol()));
        sprite.setScale({25.f/size.x,25.f/size.y});
        sprite.setPosition({panelX,panely});
        window.draw(sprite);
        panely+=30;
    }
    panely=770;
    for (const auto& piece:capturedByWhite){
        const auto size = textures.at(piece->getSymbol()).getSize();
        sf::Sprite sprite(textures.at(piece->getSymbol()));
        sprite.setScale({25.f/size.x,25.f/size.y});
        sprite.setPosition({panelX,panely});
        window.draw(sprite);
        panely-=30;
    }

}