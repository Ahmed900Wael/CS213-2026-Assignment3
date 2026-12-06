#include <iostream>
#include <string>
using namespace std;

bool cell(int r, int c) {
    return (r >= 0 && r < 5 && c >= 0 && c < 5 && (abs(r - 2) + abs(c - 2) <= 2));
}

char checkWinner(const char board[5][5]) {
    char winner = ' ';

    // Rows
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c <= 2; c++) {
            if (cell(r, c) && cell(r, c + 1) && cell(r, c + 2) &&
                board[r][c] != ' ' && board[r][c] != '#' &&
                board[r][c] == board[r][c + 1] && board[r][c + 1] == board[r][c + 2]) {
                winner = board[r][c];
                break;
            }
        }
        if (winner != ' ') break;
    }

    // Columns
    if (winner == ' ') {
        for (int c = 0; c < 5; c++) {
            for (int r = 0; r <= 2; r++) {
                if (cell(r, c) && cell(r + 1, c) && cell(r + 2, c) &&
                    board[r][c] != ' ' && board[r][c] != '#' &&
                    board[r][c] == board[r + 1][c] && board[r + 1][c] == board[r + 2][c]) {
                    winner = board[r][c];
                    break;
                }
            }
            if (winner != ' ') break;
        }
    }

    // Diagonals
    if (winner == ' ') {
        for (int r = 0; r <= 2; r++) {
            for (int c = 0; c <= 2; c++) {
                if (cell(r, c) && cell(r + 1, c + 1) && cell(r + 2, c + 2) &&
                    board[r][c] != ' ' && board[r][c] != '#' &&
                    board[r][c] == board[r + 1][c + 1] && board[r + 1][c + 1] == board[r + 2][c + 2]) {
                    winner = board[r][c];
                    break;
                }
                else if (winner == ' ' && cell(r, c + 2) && cell(r + 1, c + 1) && cell(r + 2, c) &&
                         board[r][c + 2] != ' ' && board[r][c + 2] != '#' &&
                         board[r][c + 2] == board[r + 1][c + 1] && board[r + 1][c + 1] == board[r + 2][c]) {
                    winner = board[r][c + 2];
                    break;
                }
            }
            if (winner != ' ') break;
        }
    }

    return winner;
}

int main(){
    
    char board[5][5] = {
        {'#', '#',' ', '#', '#'},
        {'#', ' ',' ', ' ', '#'},
        {' ', ' ',' ', ' ', ' '},
        {'#', ' ',' ', ' ', '#'},
        {'#', '#',' ', '#', '#'}
    };

    const char playerX = 'X';
    const char playerO = 'O';
    char currentPlayer = playerX;
    int r = -1;
    int c = -1;
    char winner = ' ';

    for (int i = 0; i < 25; i++) {

        cout << "   |   |   |   |   " << endl;
        cout << " " << board[0][0] << " | " << board[0][1] << " | " << board[0][2] << " | "  << board[0][3] << " | " << board[0][4] << endl;
        cout << "___|___|___|___|___" << endl;
        cout << "   |   |   |   |   " << endl;
        cout << " " << board[1][0] << " | " << board[1][1] << " | " << board[1][2] << " | " << board[1][3] << " | " << board[1][4] << endl;
        cout << "___|___|___|___|___" << endl;
        cout << "   |   |   |   |   " << endl;
        cout << " " << board[2][0] << " | " << board[2][1] << " | " << board[2][2] << " | " << board[2][3] << " | " << board[2][4] << endl;
        cout << "___|___|___|___|___" << endl;
        cout << "   |   |   |   |   " << endl;
        cout << " " << board[3][0] << " | " << board[3][1] << " | " << board[3][2] << " | " << board[3][3] << " | " << board[3][4] << endl;
        cout << "___|___|___|___|___" << endl;
        cout << "   |   |   |   |   " << endl;
        cout << " " << board[4][0] << " | " << board[4][1] << " | " << board[4][2] << " | " << board[4][3] << " | " << board[4][4] << endl;
        
        
        

        cout << "Current Player is " << currentPlayer << endl;
        while (true) {
            cout << "Enter r c from 0-4 for row and column: ";
            cin >> r >> c;
            if (r < 0 || r > 4 || c < 0 || c > 4) {
                cout << "Invalid input, try again." << endl;
            }
            else if (board[r][c] != ' ') {
                cout << "Tile is full, try again." << endl;
            }
            else {
                break;
            }
            //reset values
            r = -1;
            c = -1;
            cin.clear(); //clear error flags
            cin.ignore(10000, '\n'); //discard values
            //(skips to the next new line \n up to 10000 char) already in input stream
            
        }
        
        board[r][c] = currentPlayer;
        currentPlayer = (currentPlayer == playerX) ? playerO : playerX;
        

        winner = checkWinner(board);
        if (winner != ' ') {
            break;
        }
    }



    if (winner != ' ') {
        cout << "Player" << winner << " is the winner!" << endl;
    }
    else {
        cout << "Tie!" << endl;
    }
    
    return 0;
}
