#include <iostream>
#include <deque>
#include <vector>
#include <set>
#include <chrono>  // For sleep
#include <thread>  // For sleep
#include <cstdlib> // For system()
#include <limits>  // For numeric_limits

using namespace std;

// Define winning combinations using 1-based indexing for clarity
set<vector<int>> winning_combinations = {
    {1, 2, 3}, {4, 5, 6}, {7, 8, 9}, // Rows
    {1, 4, 7},
    {2, 5, 8},
    {3, 6, 9}, // Columns
    {1, 5, 9},
    {3, 5, 7} // Diagonals
};

// Function to clear the console screen
void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    // Assume POSIX system (Linux, macOS)
    system("clear");
#endif
}





// Modified print function using ASCII characters
void print(const vector<char> &board)
{
    clearScreen();
    cout << "\n   TIC-TAC-TOE\n\n";

    // Animate the board drawing slightly
    cout << " +---+---+---+" << endl;                 // Top border
    this_thread::sleep_for(chrono::milliseconds(50)); // Shorter delay

    // Print Row 1 (Positions 1, 2, 3 -> Indices 0, 1, 2)
    cout << " | " << board[0] << " | " << board[1] << " | " << board[2] << " |" << endl;
    cout.flush(); // Ensure output is shown immediately
    this_thread::sleep_for(chrono::milliseconds(50));
    cout << " +---+---+---+" << endl; // Separator
    this_thread::sleep_for(chrono::milliseconds(50));

    // Print Row 2 (Positions 4, 5, 6 -> Indices 3, 4, 5)
    cout << " | " << board[3] << " | " << board[4] << " | " << board[5] << " |" << endl;
    cout.flush();
    this_thread::sleep_for(chrono::milliseconds(50));
    cout << " +---+---+---+" << endl; // Separator
    this_thread::sleep_for(chrono::milliseconds(50));

    // Print Row 3 (Positions 7, 8, 9 -> Indices 6, 7, 8)
    cout << " | " << board[6] << " | " << board[7] << " | " << board[8] << " |" << endl;
    cout.flush();
    this_thread::sleep_for(chrono::milliseconds(50));
    cout << " +---+---+---+" << endl; // Bottom border
    this_thread::sleep_for(chrono::milliseconds(50));

    // Position guide remains the same as it already uses ASCII
    cout << "\nPositions correspond to number pad:\n";
    cout << " 1 | 2 | 3\n---|---|---\n 4 | 5 | 6\n---|---|---\n 7 | 8 | 9\n";
    cout << "Lowercase letters (x, o) are older moves, fading next.\n"; // Keep explanation if needed
}


// Function to check if a move is valid (within bounds and on an empty cell)
bool isCorrect(const vector<char> &board, int n)
{
    // Check if n is between 1 and 9 AND the corresponding board cell is empty
    return n >= 1 && n <= 9 && board[n - 1] == ' ';
}

// Function to get a valid move from the current player
int getPlayerMove(const vector<char> &board, char playerSymbol)
{
    int n;
    cout << "Player " << playerSymbol << ", enter your move (1-9): ";
    while (!(cin >> n) || !isCorrect(board, n))
    {
        // Clear error flags
        cin.clear();
        // Discard invalid input
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid move! Spot must be empty and between 1-9. Try again: ";
    }
    // Clear any potential leftover characters in the input buffer after a valid integer
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return n;
}

// Function to update the board state, player's moves deque and set
void updateBoard(vector<char> &board, deque<int> &playerDeque, set<int> &playerSet, int move, char symbol)
{
    // Place the new symbol (X or O)
    board[move - 1] = symbol;
    playerDeque.push_back(move); // Add move to the end of the deque
    playerSet.insert(move);      // Add move to the set for win checking

    // Check if the deque has reached its max size (3 active moves per player)
    if (playerDeque.size() > 3) // If more than 3 moves, the oldest needs to be removed
    {
        int oldestMove = playerDeque.front(); // Get the oldest move (from the front)
        playerSet.erase(oldestMove);          // Remove it from the set of active moves
        board[oldestMove - 1] = ' ';          // Clear the oldest move from the board
        playerDeque.pop_front();              // Remove it from the deque

        // Now, find the *new* oldest move (which was the second oldest)
        // and make it lowercase to indicate it will fade next.
        if (!playerDeque.empty())
        {
            int newOldestMove = playerDeque.front();
            board[newOldestMove - 1] = tolower(board[newOldestMove - 1]);
        }
    }
    // If exactly 3 moves, mark the oldest one (at the front) as fading (lowercase)
    else if (playerDeque.size() == 3)
    {
        int oldestMove = playerDeque.front();
        board[oldestMove - 1] = tolower(board[oldestMove - 1]); // Make it lowercase
    }
}

// Function to check if a player has won
bool checkWin(const set<int> &moves)
{
    if (moves.size() < 3)
        return false; // Cannot win with less than 3 moves

    // Iterate through all defined winning combinations
    for (const auto &win_combo : winning_combinations)
    {
        bool match = true;
        // Check if the player's current set of moves contains this winning combination
        for (int pos : win_combo)
        {
            if (moves.find(pos) == moves.end())
            {
                match = false; // Player doesn't have this position
                break;         // No need to check further positions in this combo
            }
        }
        if (match)
        {
            return true; // Found a winning combination
        }
    }
    return false; // No winning combination found
}

// Function to check if the board is full (no empty spaces left)
// Note: In this variant, a full board doesn't necessarily mean a draw if someone
// just won on the last move. Win check should happen first.
// However, if no one won and the board has no ' ' spaces, it's a draw.
bool isBoardFull(const vector<char> &board)
{
    for (char c : board)
    {
        if (c == ' ')     // If any space is empty
            return false; // The board is not full
    }
    return true; // All spaces are occupied
}

// --- Main Game Logic ---
int main()
{
    // Loop for playing multiple games
    do
    {
        vector<char> board(9, ' ');              // Initialize empty board (9 spaces)
        deque<int> playerX_deque, playerO_deque; // Deques to track move order
        set<int> playerX_set, playerO_set;       // Sets to track active moves for win checking
        bool playerX_turn = true;                // Player X starts
        bool gameOver = false;

        // Print initial instructions only once at the start
        if (playerX_deque.empty() && playerO_deque.empty())
        { // A check to print instructions only before the very first game
            clearScreen();
            cout << "   SPECIAL TIC-TAC-TOE \n"
                 << "-----------------------------------------\n"
                 << "RULES:\n"
                 << "- Two players, X and O, take turns placing their symbol.\n"
                 << "- Board positions are numbered 1-9 like a number pad:\n"
                 << "  1 | 2 | 3\n  ---------\n  4 | 5 | 6\n  ---------\n  7 | 8 | 9\n"
                 << "- Player X starts.\n"
                 << "- Enter a number (1-9) corresponding to an EMPTY square.\n"
                 << "- *** KEY RULE: Each player can only have 3 symbols on the board at a time! ***\n"
                 << "- When a player makes their 4th move, their 1st move disappears.\n"
                 << "- Active symbols are uppercase (X, O).\n"
                 << "- The symbol about to disappear on the *next* turn is lowercase (x, o).\n"
                 << "- Win by getting 3 of your *active* symbols in a row (horizontally, vertically, or diagonally).\n"
                 << "- The game ends if a player wins or if no more valid moves can lead to a win (stalemate/draw).\n"
                 << "-----------------------------------------\n"
                 << "Press Enter to start...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Wait for user to press Enter
        }

        print(board); // Show the initial empty board

        // Main game loop
        while (!gameOver)
        {
            char currentPlayerSymbol = playerX_turn ? 'X' : 'O';
            deque<int> &currentDeque = playerX_turn ? playerX_deque : playerO_deque;
            set<int> &currentSet = playerX_turn ? playerX_set : playerO_set;

            // Get move from the current player
            int move = getPlayerMove(board, currentPlayerSymbol);

            // Update board state
            updateBoard(board, currentDeque, currentSet, move, currentPlayerSymbol);

            // Print the updated board
            print(board);

            // Check for win condition
            if (checkWin(currentSet))
            {
                cout << "Player " << currentPlayerSymbol << " wins!\n";
                gameOver = true;
            }
            // Check for draw condition (board full, though less likely in this variant)
            // A draw might be better defined as a state where no win is possible (more complex)
            // For simplicity, we stick to the board full check after win check.
            else if (isBoardFull(board))
            {
                // Double check if the *other* player won simultaneously (unlikely but good practice)
                // This shouldn't happen with turn-based logic but handles edge cases.
                set<int> &otherSet = playerX_turn ? playerO_set : playerX_set;
                if (!checkWin(otherSet))
                {
                    cout << "It's a draw!\n";
                    gameOver = true;
                }
            }

            // Switch turns if the game is not over
            if (!gameOver)
            {
                playerX_turn = !playerX_turn;
            }
        }

        // Ask to play again
        cout << "Play again? (y/n): ";
        char again;
        cin >> again;
        // Clear input buffer before next potential game starts or program ends
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (again != 'y' && again != 'Y')
        {
            break; // Exit the outer loop if player doesn't want to play again
        }

    } while (true); // Loop indefinitely until player chooses not to replay

    cout << "Thanks for playing!" << endl;
    return 0;
}