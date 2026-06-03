#include "AI.h"
#include <algorithm>

// Hàm kiểm tra thắng cuộc nội bộ phục vụ cho thuật toán Minimax duyệt cây mẫu
int AI::checkWinner(int board[3][3])
{
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] && board[i][0] == board[i][1] && board[i][1] == board[i][2]) return board[i][0];
        if (board[0][i] && board[0][i] == board[1][i] && board[1][i] == board[2][i]) return board[0][i];
    }
    if (board[0][0] && board[0][0] == board[1][1] && board[1][1] == board[2][2]) return board[0][0];
    if (board[0][2] && board[0][2] == board[1][1] && board[1][1] == board[2][0]) return board[0][2];

    return 0;
}

// Hàm kiểm tra hòa nội bộ cho AI
bool AI::checkDraw(int board[3][3])
{
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == 0) return false;
    return true;
}

// Thuật toán Minimax cây quyết định tìm nước đi tối ưu (AI là Maximizer, Player là Minimizer)
int AI::minimax(int board[3][3], int depth, bool isMax)
{
    int score = checkWinner(board);

    if (score == 2) return 10 - depth;  // AI thắng (Ưu tiên thắng nhanh nhất)
    if (score == 1) return depth - 10;  // Người thắng (AI cản bước đi tối ưu nhất của người)
    if (checkDraw(board)) return 0;     // Hòa cờ

    if (isMax)
    {
        int best = -1000;
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                if (board[i][j] == 0)
                {
                    board[i][j] = 2; // Giả lập AI đi thử
                    best = std::max(best, minimax(board, depth + 1, false));
                    board[i][j] = 0; // Hoàn tác ván thử
                }
            }
        }
        return best;
    }
    else
    {
        int best = 1000;
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                if (board[i][j] == 0)
                {
                    board[i][j] = 1; // Giả lập Người chơi đi thử
                    best = std::min(best, minimax(board, depth + 1, true));
                    board[i][j] = 0; // Hoàn tác ván thử
                }
            }
        }
        return best;
    }
}

// Hàm duyệt qua tất cả các ô trống để đưa ra nước đi tốt nhất dựa trên điểm số Minimax trả về
void AI::makeMove(int board[3][3])
{
    int bestVal = -1000;
    int bestRow = -1;
    int bestCol = -1;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] == 0)
            {
                board[i][j] = 2;
                int moveVal = minimax(board, 0, false);
                board[i][j] = 0;

                if (moveVal > bestVal)
                {
                    bestRow = i;
                    bestCol = j;
                    bestVal = moveVal;
                }
            }
        }
    }

    if (bestRow != -1 && bestCol != -1)
    {
        board[bestRow][bestCol] = 2; // Áp dụng nước đi tốt nhất được tìm thấy
    }
}