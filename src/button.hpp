#pragma once
#include <raylib.h>
class button
{
public:
    button(const char *imagepath, Vector2 imageposition, float scale);
    ~button();
    void draw();
    bool ispressed(Vector2 mousepos, bool mousepressed);

private:
    Texture2D texture;
    Vector2 position;
};