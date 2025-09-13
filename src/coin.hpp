#pragma once
#include <raylib.h>
class coin
{
public:
    coin(Texture2D imagepathidle);
    void render(Vector2 knightPos);
    Rectangle get_collision_coin(Vector2 knightPos);
    void setrespawnposition(Vector2 pos);
    bool getAlive() { return alive; }
    void setAlive(bool isAlive) { alive = isAlive; }

private:
    Texture2D texture;
    Vector2 position;
    Vector2 worldpos;
    float scale{1.5f};
    float scale_reducer{20.f};
    float runningTime{};
    float updateTime{1.f / 12.f};
    int maxFrames{5};
    int frame{0};
    Rectangle coinrec;
    float width{};
    float height{};
    bool alive{true};
};
