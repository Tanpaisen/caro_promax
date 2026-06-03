
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

// Xóa màn hình
void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Vẽ bàn cờ
void drawBoard(const vector<vector<char>> &board)
{
    cout << "\n    1   2   3\n";
    cout << "  -------------\n";

    for (int i = 0; i < 3; i++)
    {
        cout << i + 1 << " | ";

        for (int j = 0; j < 3; j++)
        {
            cout << board[i][j] << " | ";
        }

        cout << "\n  -------------\n";
    }
}

// Kiểm tra thắng
char checkWin(const vector<vector<char>> &board)
{

    for (int i = 0; i < 3; i++)
    {

        if (board[i][0] != ' ' &&
            board[i][0] == board[i][1] &&
            board[i][1] == board[i][2])
            return board[i][0];

        if (board[0][i] != ' ' &&
            board[0][i] == board[1][i] &&
            board[1][i] == board[2][i])
            return board[0][i];
    }

    if (board[0][0] != ' ' &&
        board[0][0] == board[1][1] &&
        board[1][1] == board[2][2])
        return board[0][0];

    if (board[0][2] != ' ' &&
        board[0][2] == board[1][1] &&
        board[1][1] == board[2][0])
        return board[0][2];

    return ' ';
}

// Kiểm tra hòa
bool checkDraw(const vector<vector<char>> &board)
{

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == ' ')
                return false;

    return true;
}

// Máy đánh ngẫu nhiên
void computerMove(vector<vector<char>> &board)
{

    int row, col;

    do
    {
        row = rand() % 3;
        col = rand() % 3;
    } while (board[row][col] != ' ');

    board[row][col] = 'O';
}

int main()
{

    srand(time(0));

    int scorePlayer = 0;
    int scoreComputer = 0;

    char playAgain = 'Y';

    while (playAgain == 'Y' || playAgain == 'y')
    {

        vector<vector<char>> board(3, vector<char>(3, ' '));

        char winner = ' ';

        while (true)
        {

            clearScreen();

            cout << "===== TIC TAC TOE =====\n";
            cout << "Player (X): " << scorePlayer
                 << " | Computer (O): " << scoreComputer
                 << "\n";

            drawBoard(board);

            int row, col;

            cout << "\nNhap dong va cot (1-3): ";
            cin >> row >> col;

            if (row < 1 || row > 3 ||
                col < 1 || col > 3 ||
                board[row - 1][col - 1] != ' ')
            {

                cout << "\nNuoc di khong hop le!\n";
                system("pause");
                continue;
            }

            board[row - 1][col - 1] = 'X';

            winner = checkWin(board);

            if (winner != ' ' || checkDraw(board))
                break;

            computerMove(board);

            winner = checkWin(board);

            if (winner != ' ' || checkDraw(board))
                break;
        }

        clearScreen();

        drawBoard(board);

        if (winner == 'X')
        {
            cout << "\nBAN THANG!\n";
            scorePlayer++;
        }
        else if (winner == 'O')
        {
            cout << "\nMAY THANG!\n";
            scoreComputer++;
        }
        else
        {
            cout << "\nHOA CO!\n";
        }

        cout << "\nChoi lai? (Y/N): ";
        cin >> playAgain;
    }

    cout << "\n===== KET QUA CUOI CUNG =====\n";
    cout << "Player: " << scorePlayer << endl;
    cout << "Computer: " << scoreComputer << endl;

    return 0;
}