#include "button.hpp"

button::button(const char *imagepath, Vector2 imageposition, float scale)
{
    Image image = LoadImage(imagepath);
    int originalwidth = image.width;
    int originalheight = image.height;
    int newwidth = static_cast<int>(originalwidth * scale);
    int newheight = static_cast<int>(originalheight * scale);
    ImageResize(&image, newwidth, newheight);
    texture = LoadTextureFromImage(image);
    position = imageposition;
}

button::~button()
{
    UnloadTexture(texture);
}

void button::draw()
{
    DrawTextureV(texture, position, WHITE);
}

bool button::ispressed(Vector2 mousepos, bool mousepressed)
{
    Rectangle rect = {position.x, position.y, static_cast<int>(texture.width), static_cast<int>(texture.height)};
    if (CheckCollisionPointRec(mousepos, rect) && mousepressed)
    {
        return true;
    }
    return false;
}
