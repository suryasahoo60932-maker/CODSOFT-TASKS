
#include <iostream>
#include <limits>
using namespace std;

// Display the game board
void displayBoard(const char board[3][3]) {
    cout << "\n";
    for (int i = 0; i < 3; i++) {
        cout << " ";
        for (int j = 0; j < 3; j++) {
            cout << board[i][j];
            if (j < 2) cout << " | ";
        }
        cout << "\n";
        if (i < 2) cout << "---+---+---\n";
    }
    cout << "\n";
}

// Initialize the board
void initializeBoard(char board[3][3]) {
    char num = '1';

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = num++;
        }
    }
}

// Check whether a player has won
bool checkWin(const char board[3][3], char player) {

    // Check rows and columns
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == player &&
            board[i][1] == player &&
            board[i][2] == player)
            return true;

        if (board[0][i] == player &&
            board[1][i] == player &&
            board[2][i] == player)
            return true;
    }

    // Check diagonals
    if (board[0][0] == player &&
        board[1][1] == player &&
        board[2][2] == player)
        return true;

    if (board[0][2] == player &&
        board[1][1] == player &&
        board[2][0] == player)
        return true;

    return false;
}

// Check whether the game is a draw
bool checkDraw(const char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] != 'X' &&
                board[i][j] != 'O')
                return false;
        }
    }
    return true;
}

// Play one game
void playGame() {
    char board[3][3];
    initializeBoard(board);

    char currentPlayer = 'X';
    bool gameOver = false;

    cout << "\n===== TIC-TAC-TOE =====\n";
    cout << "Player 1: X | Player 2: O\n";

    while (!gameOver) {

        displayBoard(board);

        int position;

        cout << "Player " << currentPlayer
             << ", enter position (1-9): ";

        if (!(cin >> position)) {
            cout << "Invalid input. Enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (position < 1 || position > 9) {
            cout << "Choose a position between 1 and 9.\n";
            continue;
        }

        // Convert position into row and column
        int row = (position - 1) / 3;
        int col = (position - 1) % 3;

        // Check whether position is occupied
        if (board[row][col] == 'X' ||
            board[row][col] == 'O') {
            cout << "Position already occupied!\n";
            continue;
        }

        // Update the board
        board[row][col] = currentPlayer;

        // Check winner
        if (checkWin(board, currentPlayer)) {
            displayBoard(board);
            cout << "Player " << currentPlayer << " wins!\n";
            gameOver = true;
        }

        // Check draw
        else if (checkDraw(board)) {
            displayBoard(board);
            cout << "Game Draw!\n";
            gameOver = true;
        }

        // Switch player
        else {
            currentPlayer =
                (currentPlayer == 'X') ? 'O' : 'X';
        }
    }
}

int main() {
    char playAgain;

    do {
        playGame();

        cout << "\nPlay again? (y/n): ";
        cin >> playAgain;

    } while (playAgain == 'y' || playAgain == 'Y');

    cout << "\nThanks for playing!\n";

    return 0;
}

