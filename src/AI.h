#pragma once

class AI
{
private:
    static int checkWinner(int board[3][3]);
    static bool checkDraw(int board[3][3]);
    static int minimax(int board[3][3], int depth, bool isMax);

public:
    // Tính toán và thực hiện nước đi tối ưu nhất cho Máy bằng thuật toán Minimax
    static void makeMove(int board[3][3]);
};