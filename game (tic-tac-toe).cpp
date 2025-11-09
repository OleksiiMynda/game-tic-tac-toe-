#include <iostream>
#include <fstream>
using namespace std;

struct Player {
    string name;
    char symbol;
};

struct Game {
    char board[3][3];
};

void printBoard(const Game& game) {
    cout << "\nCurrent board:\n";
    ofstream File("game_state.txt");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << "[" << game.board[i][j] << "]";
            File << "[" << game.board[i][j] << "]";
        }
        cout << endl;
        File << endl;
    }

    File.close();
}

bool checkWin(const Game& game, char symbol) {
    for (int i = 0; i < 3; i++) {
        if ((game.board[i][0] == symbol && game.board[i][1] == symbol && game.board[i][2] == symbol) ||
            (game.board[0][i] == symbol && game.board[1][i] == symbol && game.board[2][i] == symbol))
            return true;
    }
    if ((game.board[0][0] == symbol && game.board[1][1] == symbol && game.board[2][2] == symbol) ||
        (game.board[0][2] == symbol && game.board[1][1] == symbol && game.board[2][0] == symbol))
        return true;

    return false;
}

int main() {
    srand(time(0));

    Player player1, player2;
    Game game;

    
    cout << "Enter name for Player 1: ";
    cin >> player1.name;
    player1.symbol = 'X';

    cout << "Enter name for Player 2: ";
    cin >> player2.name;
    player2.symbol = 'O';

    cout << player1.name << " will play as " << player1.symbol << endl;
    cout << player2.name << " will play as " << player2.symbol << endl;

    
    string whoStarts[] = { player1.name, player2.name };
    int startingPlayerIndex = rand() % 2;
    cout << whoStarts[startingPlayerIndex] << " will start the game!" << endl;

    
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            game.board[i][j] = ' ';
        }
    }

    
    Player currentPlayer = (startingPlayerIndex == 0) ? player1 : player2;
        
    printBoard(game);
    
    int totalMoves = 0;
    bool gameOver = false;
    int currentPlayerIndex = startingPlayerIndex;
    int row, col;

    while (!gameOver) {
        Player currentPlayer = (currentPlayerIndex == 0) ? player1 : player2;\
        cout << "\n" << currentPlayer.name << " (" << currentPlayer.symbol << ")'s turn.\n";
        cout << "\nEnter row (0–2): ";
        cin >> row;
        cout << "Enter column (0–2): ";
        cin >> col;

        if (row >= 0 && row < 3 && col >= 0 && col < 3 && game.board[row][col] == ' ') {
            game.board[row][col] = currentPlayer.symbol;
            totalMoves++;
            printBoard(game);

            
            if (checkWin(game, currentPlayer.symbol)) {
                cout << "\n" << currentPlayer.name << " wins! \n";
                gameOver = true;
            }
            else if (totalMoves == 9) {
                cout << "\nIt's a draw! Game over.\n";
                gameOver = true;
            }
            else {
                currentPlayerIndex = 1 - currentPlayerIndex;
            }
        }
        else {
            cout << "Invalid move! Try again.\n";
        }
    }

    cout << "\nGame state saved to game_state.txt\n";

    return 0;
}