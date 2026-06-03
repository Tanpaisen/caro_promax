#pragma once

// Cấu trúc lưu trữ tọa độ của 3 ô thắng cuộc để vẽ đường gạch nối/highlight
struct WinLine {
    int r1, c1, r2, c2, r3, c3;
};

class Board
{
private:
    int matrix[3][3]; // Ma trận lưu bàn cờ: 0 = trống, 1 = X, 2 = O

public:
    void reset();
    bool place(int row, int col, int player);
    int checkWinner();
    bool checkDraw();
    int get(int row, int col);
    WinLine getWinLine();
};