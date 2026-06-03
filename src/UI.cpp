#include "UI.h"

void UI::drawText(SDL_Renderer* renderer, TTF_Font* font, const char* text, int x, int y, SDL_Color color)
{
    if (!renderer || !font || !text) return;

    // Khởi tạo Surface chứa văn bản vẽ hòa trộn màu sắc (Blended)
    SDL_Surface* surface = TTF_RenderText_Blended(font, text, 0, color);
    if (!surface) return;

    // Tạo Texture từ Surface để tối ưu tốc độ render bằng GPU
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (!texture)
    {
        SDL_DestroySurface(surface);
        return;
    }

    float w = (float)surface->w;
    float h = (float)surface->h;
    SDL_FRect dstRect = { (float)x, (float)y, w, h };
    
    // Đẩy Texture lên màn hình
    SDL_RenderTexture(renderer, texture, NULL, &dstRect);

    // Giải phóng vùng đệm bộ nhớ tránh rò rỉ RAM (Memory Leak)
    SDL_DestroyTexture(texture);
    SDL_DestroySurface(surface);
}