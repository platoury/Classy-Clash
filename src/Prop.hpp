#pragma once
#include "raylib.h"
class Prop
{
public:
    Prop(Texture2D tex, float set_scale);
    void setrespawnposition(Vector2 pos);
    void render(Vector2 knightPos);
    Rectangle get_collision_prop(Vector2 knightPos);

private:
    Texture2D texture{};
    Vector2 worldPos{};
    float scale{4.f};
    int scale_reducer{25};
};