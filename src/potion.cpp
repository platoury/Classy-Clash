#include "potion.hpp"
#include "raymath.h"
Potion::Potion(Texture2D tex, float scale_image, float scale_reducer_image) : texture(tex),
                                                                              scale(scale_image),
                                                                              scale_reducer(scale_reducer_image)
{
}
void Potion::setrespawnposition(Vector2 pos){
    position = pos;
}
void Potion::render(Vector2 Knightpos)
{
    if (!isactive())
    {
        return;
    }
    Vector2 screenPos{Vector2Subtract(position, Knightpos)};
    DrawTextureEx(texture, screenPos, 0.f, scale, WHITE);
}
Rectangle Potion::get_collision_potion(Vector2 knightPos)
{
    Vector2 screenPos{Vector2Subtract(position, knightPos)};

    return Rectangle{
        screenPos.x,
        screenPos.y,
        (texture.width * scale - scale_reducer),
        (texture.height * scale - scale_reducer)};
}
