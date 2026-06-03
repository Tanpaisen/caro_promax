#include "board.h"
#include <cstring>

// Reset toàn bộ bàn cờ về trạng thái trống (bằng 0)
void Board::reset()
{
    std::memset(matrix, 0, sizeof(matrix));
}

// Đặt quân cờ vào vị trí (hàng, cột) nếu ô đó còn trống
bool Board::place(int row, int col, int player)
{
    if (row >= 0 && row < 3 && col >= 0 && col < 3 && matrix[row][col] == 0)
    {
        matrix[row][col] = player;
        return true;
    }
    return false;
}

// Kiểm tra xem đã có ai thắng cuộc chưa (Trả về: 0 = chưa ai thắng, 1 = X, 2 = O)
int Board::checkWinner()
{
    // Kiểm tra tất cả các hàng dọc và hàng ngang
    for (int i = 0; i < 3; i++)
    {
        if (matrix[i][0] != 0 && matrix[i][0] == matrix[i][1] && matrix[i][1] == matrix[i][2]) return matrix[i][0];
        if (matrix[0][i] != 0 && matrix[0][i] == matrix[1][i] && matrix[1][i] == matrix[2][i]) return matrix[0][i];
    }
    // Kiểm tra 2 đường chéo
    if (matrix[0][0] != 0 && matrix[0][0] == matrix[1][1] && matrix[1][1] == matrix[2][2]) return matrix[0][0];
    if (matrix[0][2] != 0 && matrix[0][2] == matrix[1][1] && matrix[1][1] == matrix[2][0]) return matrix[0][2];

    return 0;
}

// Kiểm tra trạng thái hòa (Hết ô trống và không ai thắng)
bool Board::checkDraw()
{
    if (checkWinner() != 0) return false;
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (matrix[i][j] == 0) return false;
        }
    }
    return true;
}

// Lấy giá trị tại ô cờ cụ thể
int Board::get(int row, int col)
{
    if (row >= 0 && row < 3 && col >= 0 && col < 3) return matrix[row][col];
    return 0;
}

// Trả về tọa độ của hàng/cột/đường chéo chiến thắng để highlight giao diện
WinLine Board::getWinLine()
{
    // Kiểm tra hàng ngang thắng
    for (int i = 0; i < 3; i++) {
        if (matrix[i][0] != 0 && matrix[i][0] == matrix[i][1] && matrix[i][1] == matrix[i][2])
            return {i, 0, i, 1, i, 2};
    }
    // Kiểm tra hàng dọc thắng
    for (int i = 0; i < 3; i++) {
        if (matrix[0][i] != 0 && matrix[0][i] == matrix[1][i] && matrix[1][i] == matrix[2][i])
            return {0, i, 1, i, 2, i};
    }
    // Kiểm tra đường chéo chính
    if (matrix[0][0] != 0 && matrix[0][0] == matrix[1][1] && matrix[1][1] == matrix[2][2])
        return {0, 0, 1, 1, 2, 2};
    // Kiểm tra đường chéo phụ
    if (matrix[0][2] != 0 && matrix[0][2] == matrix[1][1] && matrix[1][1] == matrix[2][0])
        return {0, 2, 1, 1, 2, 0};

    return {-1, -1, -1, -1, -1, -1};
}