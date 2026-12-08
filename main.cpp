#include "board.h"
#include <iostream>
#include <string>

Pos parseSquare(char file, char rank) {
    return Pos{8 - (rank - '0'), file - 'a'};
}

int main() {
    Board board;
    std::string input;

    while (true) {
        board.printBoard();
        std::cout << (board.getTurn() == Color::White ? "White" : "Black")
                  << " to move (e.g., e2e4, or 'quit'): ";
        std::cin >> input;

        if (input == "quit") break;
        if (input.size() != 4) {
            std::cout << "Invalid format. Use 4 characters like e2e4.\n";
            continue;
        }

        Pos from = parseSquare(input[0], input[1]);
        Pos to = parseSquare(input[2], input[3]);

        if (!board.movePiece(from, to)) {
            std::cout << "Illegal move! Try again.\n";
        } else if (board.isCheck(board.getTurn())) {
            std::cout <<"Check!\n";
        }
    }

    return 0;
}
