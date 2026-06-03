#include "Game.h"

int main()
{
    Game game;

    // Khởi tạo hệ thống phần cứng đồ họa SDL, nếu thất bại thì dừng chương trình
    if (!game.init())
        return 1;

    // Bắt đầu vòng lặp quản lý trò chơi
    game.run();
    
    // Giải phóng bộ nhớ dọn dẹp tài nguyên trước khi thoát hoàn toàn
    game.clean();

    return 0;
}