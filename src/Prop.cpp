#include "Prop.hpp"
#include "raymath.h"

Prop::Prop(Texture2D tex, float set_scale) : texture(tex),
                                             scale(set_scale)
{
}
void Prop::setrespawnposition(Vector2 pos)
{
    worldPos = pos;
}
void Prop::render(Vector2 knightPos)
{
    Vector2 screenPos{Vector2Subtract(worldPos, knightPos)};
    DrawTextureEx(texture, screenPos, 0.f, scale, WHITE);
}

Rectangle Prop::get_collision_prop(Vector2 knightPos)
{
    Vector2 screenPos{Vector2Subtract(worldPos, knightPos)};

    return Rectangle{
        screenPos.x,
        screenPos.y,
        (texture.width * scale - scale_reducer),
        (texture.height * scale - scale_reducer)};
}
