#include "board.h"
#include <iostream>
#include <string>

Pos parseSquare(char file, char rank) {
    return Pos{8 - (rank - '0'), file - 'a'};
}

int main() {
    Board board;
    std::string input;
    std::string replaygame;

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
        } else {
            Color nextTurn = board.getTurn();
            if (board.isCheckmate(nextTurn)) {
                board.printBoard();
                std::cout << "CheckMate\n";
                std::cout << "Would you like to play again?\n";
                std::cout << "1. Yes   2. No\n";
                std::cin >> replaygame;

                if (replaygame == "1" || replaygame == "Yes") {
                    board.setupBoard();
                    continue;
                } else if (replaygame == "2" || replaygame == "No") {
                    break;
                } else {
                    std::cout << "Invalid input. Starting a new game.\n";
                    board.setupBoard();
                    continue;
                }
            }

            if (board.isCheck(nextTurn)) {
                std::cout << "Check!\n";
            }
        }
    }

    return 0;
}
