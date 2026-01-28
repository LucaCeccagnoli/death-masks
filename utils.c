#include "header.h"

void DrawTextCentered(const Rectangle bounds, int fontSize, Color color, const char *text)
{
    Vector2 textSize = MeasureTextEx(GetFontDefault(), text, fontSize, 1.0f);
    Vector2 textPosition = {
        bounds.x + (bounds.width/2) - (textSize.x/2),
        bounds.y + (bounds.height/2) - (textSize.y/2)
    };
    DrawTextEx(GetFontDefault(), text, textPosition, fontSize, 1.0f, color);
}

void DrawTextRight(const Rectangle bounds, int fontSize, Color color, const char *text)
{
    Vector2 textSize = MeasureTextEx(GetFontDefault(), text, fontSize, 1.0f);
    Vector2 textPosition = {
        bounds.x + bounds.width - textSize.x,
        bounds.y + (bounds.height / 2) - (textSize.y / 2)
    };
    DrawTextEx(GetFontDefault(), text, textPosition, fontSize, 1.0f, color);
}