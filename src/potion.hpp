#pragma once
#include "raylib.h"
class Potion
{
public:
    Potion(Texture2D tex, float scale_image, float scale_reducer_image);
    void render(Vector2 knightPos);
    Rectangle get_collision_potion(Vector2 knightPos);
    bool isactive(){return active;}
    void deactivate() { active = false; }
    void activate_again() {active = true;}
    void setrespawnposition(Vector2 pos);

private:
    Texture2D texture;
    Vector2 position;
    float scale;
    float scale_reducer;
    bool active{true};
};