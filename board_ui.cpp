#include "board.h"


 std::pair<char, std::string> pieceFiles[]={
        {'P', "assets/wp.png"}, {'R', "assets/wr.png"}, {'N', "assets/wn.png"},
        {'B', "assets/wb.png"}, {'Q', "assets/wq.png"}, {'K', "assets/wk.png"},
        {'p', "assets/bp.png"}, {'r', "assets/br2.png"}, {'n', "assets/bn.png"},
        {'b', "assets/bb.png"}, {'q', "assets/bq.png"}, {'k', "assets/bk.png"}
};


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


char Board::showPromotionOptions(Color color) {
    const char symbols[] = {
        color == Color::White ? 'Q' : 'q',
        color == Color::White ? 'R' : 'r',
        color == Color::White ? 'B' : 'b',
        color == Color::White ? 'N' : 'n'
    };
    constexpr float firstX = 380.f;
    constexpr float optionY = 355.f;

    sf::RectangleShape panel({480.f, 140.f});
    panel.setPosition({360.f, 330.f});
    panel.setFillColor({35, 38, 42, 245});
    sf::RectangleShape option({90.f, 90.f});

    while (window.isOpen()) {
        for (int r = 0; r < 8; ++r) {
            for (int c = 0; c < 8; ++c) {
                sf::RectangleShape square({TILE_SIZE, TILE_SIZE});
                square.setFillColor((r + c) % 2 == 0 ? lightSquare : darkSquare);
                square.setPosition({200.f + c * TILE_SIZE, r * TILE_SIZE});
                window.draw(square);

                const char symbol = getPieceAt({r, c});
                if (symbol == '.') continue;
                sf::Sprite sprite(textures.at(symbol));
                const sf::Vector2u size = textures.at(symbol).getSize();
                sprite.setScale({TILE_SIZE / size.x, TILE_SIZE / size.y});
                sprite.setPosition({200.f + c * TILE_SIZE, r * TILE_SIZE});
                window.draw(sprite);
            }
        }

        window.draw(panel);
        for (int i = 0; i < 4; ++i) {
            const float x = firstX + i * 110.f;
            option.setPosition({x, optionY});
            option.setFillColor({240, 217, 181});
            window.draw(option);

            sf::Sprite sprite(textures.at(symbols[i]));
            const sf::Vector2u size = textures.at(symbols[i]).getSize();
            sprite.setScale({70.f / size.x, 70.f / size.y});
            sprite.setPosition({x + 10.f, optionY + 10.f});
            window.draw(sprite);
        }
        window.display();

        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
                return '\0';
            }
            if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouse->button != sf::Mouse::Button::Left) continue;
                const int x = mouse->position.x;
                const int y = mouse->position.y;
                if (y < optionY || y >= optionY + 90.f) continue;
                for (int i = 0; i < 4; ++i) {
                    const float left = firstX + i * 110.f;
                    if (x >= left && x < left + 90.f)
                        return static_cast<char>(std::toupper(symbols[i]));
                }
            }
        }
    }
    return '\0';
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