#pragma once

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

class UI
{
public:
    // Hàm tĩnh hỗ trợ vẽ chuỗi văn bản lên màn hình bằng thư viện SDL3_ttf
    static void drawText(SDL_Renderer* renderer, TTF_Font* font, const char* text, int x, int y, SDL_Color color);
};