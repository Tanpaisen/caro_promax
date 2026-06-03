#include "game.h"
#include "UI.h"   
#include "AI.h"   
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <string>

const float PI = 3.14159265f;

Game::Game()
{
    window = nullptr;
    renderer = nullptr;
    font = nullptr;
    running = true;
    
    currentPlayer = 1;
    winner = 0;
    draw = false;
    hoverButton = -1;
    vsComputer = false;
    gameState = Menu;

    scoreX = 0;
    scoreO = 0;
    scoreUpdated = false;

    gameBoard.reset(); 
}

bool Game::init()
{
    std::srand((unsigned)std::time(NULL));

    if (!SDL_Init(SDL_INIT_VIDEO)) return false;
    if (!TTF_Init()) return false;

    font = TTF_OpenFont("public/font.ttf", 24);
    if (!font)
    {
        SDL_Log("Lỗi tải Font: %s", SDL_GetError());
        return false;
    }

    // Kích thước cửa sổ 600x660 (Chừa 60px trên cùng làm thanh hiển thị điểm số)
    window = SDL_CreateWindow("Cờ Caro", 600, 660, 0);
    if (!window) return false;

    renderer = SDL_CreateRenderer(window, NULL);
    if (!renderer) return false;

    return true;
}

// Reset lại các trạng thái của trận đấu mới nhưng vẫn giữ nguyên điểm số tổng
void Game::resetGame()
{
    gameBoard.reset();
    currentPlayer = 1;
    winner = 0;
    draw = false;
    scoreUpdated = false;
}

void Game::handleEvents()
{
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_EVENT_QUIT)
        {
            running = false;
        }

        // --- XỬ LÝ SỰ KIỆN TẠI MÀN HÌNH MENU CHÍNH ---
        if (gameState == Menu)
        {
            if (event.type == SDL_EVENT_MOUSE_MOTION)
            {
                int x = event.motion.x;
                int y = event.motion.y;
                hoverButton = -1;

                // Kiểm tra tọa độ chuột xem có nằm đè lên các nút nhấn không
                if (x >= 150 && x <= 450 && y >= 200 && y <= 280) hoverButton = 0;
                if (x >= 150 && x <= 450 && y >= 320 && y <= 400) hoverButton = 1;
                if (x >= 150 && x <= 450 && y >= 440 && y <= 520) hoverButton = 2;
            }

            if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
            {
                if (hoverButton == 0) { vsComputer = false; gameState = Playing; scoreX = 0; scoreO = 0; resetGame(); }
                else if (hoverButton == 1) { vsComputer = true; gameState = Playing; scoreX = 0; scoreO = 0; resetGame(); }
                else if (hoverButton == 2) { running = false; }
            }
            continue;
        }

        // --- XỬ LÝ SỰ KIỆN KHI ĐANG TRONG TRẬN ĐẤU ---
        if (gameState == Playing)
        {
            if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
            {
                if (winner != 0 || draw) continue;
                if (vsComputer && currentPlayer != 1) continue; // Chặn người chơi click khi tới lượt máy nghĩ
                if (event.button.y < 60) continue;              // Bỏ qua vùng click chuột trên thanh điểm số

                // Tính toán chính xác hàng và cột dựa trên tọa độ trừ đi 60px khoảng cách thanh điểm
                int row = (int)((event.button.y - 60) / 200);
                int col = (int)(event.button.x / 200);

                if (gameBoard.place(row, col, currentPlayer))
                {
                    winner = gameBoard.checkWinner();
                    draw = gameBoard.checkDraw();

                    if (winner == 0 && !draw)
                    {
                        currentPlayer = (currentPlayer == 1) ? 2 : 1;
                        if (vsComputer && currentPlayer == 2)
                        {
                            computerMove();
                        }
                    }
                }
            }

            // Xử lý các phím tắt nhanh bằng bàn phím
            if (event.type == SDL_EVENT_KEY_DOWN)
            {
                if (event.key.key == SDLK_R) resetGame();               // R để chơi lại ván mới
                if (event.key.key == SDLK_ESCAPE) { gameState = Menu; } // ESC để quay lại màn hình chính
            }
        }
    }
}

// Đồng bộ trạng thái từ ma trận của Board sang cho thuật toán AI xử lý nước đi tốt nhất
void Game::computerMove()
{
    int tempMatrix[3][3];
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            tempMatrix[i][j] = gameBoard.get(i, j);

    AI::makeMove(tempMatrix); 

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (tempMatrix[i][j] == 2 && gameBoard.get(i, j) == 0) {
                gameBoard.place(i, j, 2);
                break;
            }
        }
    }

    winner = gameBoard.checkWinner();
    draw = gameBoard.checkDraw();

    if (winner == 0 && !draw)
    {
        currentPlayer = 1;
    }
}

void Game::renderMenu()
{
    SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
    SDL_RenderClear(renderer);

    SDL_Color white = { 255, 255, 255, 255 };
    SDL_Color green = { 0, 255, 0, 255 };

    UI::drawText(renderer, font, "Cờ Caro", 160, 80, white);

    // Vẽ 3 hộp chứa văn bản lựa chọn của Menu chính
    for (int i = 0; i < 3; i++)
    {
        SDL_FRect btn = { 150.0f, 200.0f + i * 120.0f, 300.0f, 80.0f };
        if (hoverButton == i) SDL_SetRenderDrawColor(renderer, 70, 70, 70, 255); // Đổi màu khi hover chuột
        else SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255);
        
        SDL_RenderFillRect(renderer, &btn);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderRect(renderer, &btn);
    }

    UI::drawText(renderer, font, "Player vs Player", 210, 225, (hoverButton == 0) ? green : white);
    UI::drawText(renderer, font, "Player vs Computer", 195, 345, (hoverButton == 1) ? green : white);
    UI::drawText(renderer, font, "Exit", 280, 465, (hoverButton == 2) ? green : white);
}

void Game::renderBoard()
{
    SDL_Color white = { 255, 255, 255, 255 };

    // --- 1. Vẽ thanh hiển thị điểm số phía trên ---
    std::string scoreText;
    if (vsComputer) {
        scoreText = "You: " + std::to_string(scoreX) + "   |   Computer: " + std::to_string(scoreO);
    } else {
        scoreText = "Player X: " + std::to_string(scoreX) + "   |   Player O: " + std::to_string(scoreO);
    }
    UI::drawText(renderer, font, scoreText.c_str(), 150, 15, white);

    SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
    SDL_RenderLine(renderer, 0, 60, 600, 60); // Đường kẻ phân tách thanh điểm với bàn cờ

    // --- 2. Tô màu xanh nổi bật cho 3 ô thắng cuộc nếu có người thắng ---
    if (winner != 0) {
        WinLine wl = gameBoard.getWinLine();
        if (wl.r1 != -1) {
            SDL_SetRenderDrawColor(renderer, 40, 100, 40, 255); 
            int rows[3] = {wl.r1, wl.r2, wl.r3};
            int cols[3] = {wl.c1, wl.c2, wl.c3};
            for (int i = 0; i < 3; i++) {
                SDL_FRect winBox = { (float)cols[i] * 200, (float)rows[i] * 200 + 60, 200.0f, 200.0f };
                SDL_RenderFillRect(renderer, &winBox);
            }
        }
    }

    // --- 3. Vẽ các đường lưới phân chia ô bàn cờ ---
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderLine(renderer, 200, 60, 200, 660);
    SDL_RenderLine(renderer, 400, 60, 400, 660);
    SDL_RenderLine(renderer, 0, 260, 600, 260);
    SDL_RenderLine(renderer, 0, 460, 600, 460);

    // --- 4. Quét mảng để vẽ các quân cờ X và O ---
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (gameBoard.get(i, j) == 1) drawX(i, j);
            if (gameBoard.get(i, j) == 2) drawO(i, j);
        }
    }

    // --- 5. Phủ màn hình mờ kết quả cuối ván ---
    if (winner != 0 || draw) {
        renderEndScreen();
    }
}

// Vẽ quân cờ X bằng 2 đường chéo chéo nhau toán học căn chỉnh từ tâm ô cờ
void Game::drawX(int row, int col)
{
    SDL_SetRenderDrawColor(renderer, 235, 75, 75, 255); 
    int centerX = col * 200 + 100;
    int centerY = row * 200 + 100 + 60; 
    int offset = 60;
    SDL_RenderLine(renderer, centerX - offset, centerY - offset, centerX + offset, centerY + offset);
    SDL_RenderLine(renderer, centerX + offset, centerY - offset, centerX - offset, centerY + offset);
}

// Vẽ quân cờ O bằng việc nối 360 đoạn thẳng nhỏ liên tục tạo nên một vòng tròn hoàn chỉnh
void Game::drawO(int row, int col)
{
    SDL_SetRenderDrawColor(renderer, 75, 150, 235, 255); 
    int centerX = col * 200 + 100;
    int centerY = row * 200 + 100 + 60; 
    int radius = 60;
    
    for (int i = 0; i < 360; i++)
    {
        float angle1 = i * PI / 180.0f;
        float angle2 = (i + 1) * PI / 180.0f;
        SDL_RenderLine(renderer, 
            centerX + std::cos(angle1) * radius, centerY + std::sin(angle1) * radius,
            centerX + std::cos(angle2) * radius, centerY + std::sin(angle2) * radius);
    }
}

// Màn hình Overlay bán trong suốt (Alpha blending) thông báo kết quả chung cuộc của ván đấu
void Game::renderEndScreen()
{
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 15, 15, 15, 220); // Màu đen mờ (Alpha = 220)
    SDL_FRect overlay = { 0.0f, 60.0f, 600.0f, 600.0f };
    SDL_RenderFillRect(renderer, &overlay);

    SDL_Color gold = { 255, 215, 0, 255 };
    SDL_Color white = { 255, 255, 255, 255 };

    UI::drawText(renderer, font, "=========================", 110, 240, gold);
    
    if (winner == 1) {
        std::string winStr = vsComputer ? "       YOU WIN!       " : "    PLAYER X WINS!    ";
        UI::drawText(renderer, font, winStr.c_str(), 140, 280, gold);
    } else if (winner == 2) {
        std::string winStr = vsComputer ? "    COMPUTER WINS!    " : "    PLAYER O WINS!    ";
        UI::drawText(renderer, font, winStr.c_str(), 140, 280, gold);
    } else if (draw) {
        UI::drawText(renderer, font, "       DRAW GAME!       ", 140, 280, white);
    }

    UI::drawText(renderer, font, "=========================", 110, 320, gold);

    UI::drawText(renderer, font, "Press R to Restart", 195, 400, white);
    UI::drawText(renderer, font, "Press ESC to Menu", 200, 450, white);
}

void Game::render()
{
    SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);
    SDL_RenderClear(renderer);

    if (gameState == Menu) renderMenu();
    else if (gameState == Playing) renderBoard();

    SDL_RenderPresent(renderer);
}

// Hàm cập nhật trạng thái cộng điểm (Đảm bảo chỉ tăng 1 điểm duy nhất cho mỗi ván đấu kết thúc)
void Game::update()
{
    if (gameState == Playing && !scoreUpdated)
    {
        if (winner == 1) { scoreX++; scoreUpdated = true; }
        else if (winner == 2) { scoreO++; scoreUpdated = true; }
        else if (draw) { scoreUpdated = true; }
    }
}

// Vòng lặp trò chơi chính (Game loop) duy trì tốc độ khung hình ở mức ~60 FPS
void Game::run()
{
    while (running)
    {
        handleEvents();
        update();
        render();
        SDL_Delay(16); 
    }
}

// Giải phóng tài nguyên hệ thống, dọn dẹp bộ nhớ con trỏ trước khi đóng ứng dụng hoàn toàn
void Game::clean()
{
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    if (font) TTF_CloseFont(font);
    TTF_Quit();
    SDL_Quit();
}