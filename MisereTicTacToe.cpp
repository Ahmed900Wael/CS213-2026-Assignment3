#include <iostream>
#include <string>
using namespace std;

int main() {
    char board[3][3] = {
        {' ', ' ', ' '},
        {' ', ' ', ' '},
        {' ', ' ', ' '}
    };

    const char playerX = 'X';
    const char playerO = 'O';
    char currentPlayer = playerX;
    int r = -1;
    int c = -1;
    char loser = ' ';
    char winner = ' ';

    cout << "=== Misere Tic-Tac-Toe ===" << endl;
    cout << "Rule: Getting 3 in a row LOSES the game!" << endl << endl;

    for (int i = 0; i < 9; i++) {
 
        cout << "   |   |   " << endl;
        cout << " " << board[0][0] << " | " << board[0][1] << " | " << board[0][2] << endl;
        cout << "___|___|___" << endl;
        cout << "   |   |   " << endl;
        cout << " " << board[1][0] << " | " << board[1][1] << " | " << board[1][2] << endl;
        cout << "___|___|___" << endl;
        cout << "   |   |   " << endl;
        cout << " " << board[2][0] << " | " << board[2][1] << " | " << board[2][2] << endl;
        cout << "   |   |   " << endl;

        if (winner != ' ') {
            break;
        }


        cout << "Current Player is " << currentPlayer << endl;
        while (true) {
            cout << "Enter r c from 0-2 for row and column: ";
            cin >> r >> c;
            if (r < 0 || r > 2 || c < 0 || c > 2) {
                cout << "Invalid input, try again." << endl;
            }
            else if (board[r][c] != ' ') {
                cout << "Tile is full, try again." << endl;
            }
            else {
                break;
            }
            // reset values
            r = -1;
            c = -1;
            cin.clear(); // clear error flags
            cin.ignore(10000, '\n'); // discard values
            // (skips to the next new line \n up to 10000 char) already in input stream
        }

        board[r][c] = currentPlayer;


        
        // rows
        for (int row = 0; row < 3; row++) {
            if (board[row][0] != ' ' && board[row][0] == board[row][1] && board[row][1] == board[row][2]) {
                loser = board[row][0];
                break;
            }
        }

        // columns
        if (loser == ' ') {
            for (int col = 0; col < 3; col++) {
                if (board[0][col] != ' ' && board[0][col] == board[1][col] && board[1][col] == board[2][col]) {
                    loser = board[0][col];
                    break;
                }
            }
        }

        // diagonal
        if (loser == ' ') {
            if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
                loser = board[0][0];
            }
            else if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
                loser = board[0][2];
            }
        }

        if (loser != ' ') {
            winner = (loser == playerX) ? playerO : playerX;
        }
        else {
            currentPlayer = (currentPlayer == playerX) ? playerO : playerX;
        }
    }

    if (winner != ' ') {
        cout << "Player " << loser << " got 3 in a row! Player " << winner << " is the winner!" << endl;
    }
    else {
        cout << "Tie!" << endl;
    }

    return 0;
}
