#pragma once

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "board.h" 

class Game
{
public:
    Game();
    enum GameState { Menu, Playing };

    bool init();
    void run();
    void handleEvents();
    void update();
    void render();
    void resetGame();
    
    void drawX(int row, int col);
    void drawO(int row, int col);
    void clean();
    void computerMove();
    void renderMenu();
    void renderBoard();
    void renderEndScreen(); 
    
    bool vsComputer;   // Cờ kiểm tra chế độ: true = Đấu với máy, false = 2 Người chơi
    int hoverButton;   // Chỉ số nút Menu đang được di chuột qua
    
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    TTF_Font* font;
    bool running;

    Board gameBoard; 
    int currentPlayer; // Người chơi hiện tại: 1 = X, 2 = O
    int winner;        // Kết quả trận đấu: 0 = chưa kết thúc, 1 = X thắng, 2 = O thắng
    bool draw;         // Trạng thái hòa ván

    // Hệ thống tích lũy điểm số của trò chơi
    int scoreX;
    int scoreO;
    bool scoreUpdated; // Cờ đánh dấu tránh việc cộng điểm liên tục trong vòng lặp vô hạn

    GameState gameState;
};