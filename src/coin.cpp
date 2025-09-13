#include "coin.hpp"
#include "raylib.h"
#include "raymath.h"

coin::coin(Texture2D imagepathidle)
{
    texture = imagepathidle;
    width = texture.width / maxFrames;
    height = texture.height;
    coinrec = {0, 0, width, height}; // single frame size
}

void coin::setrespawnposition(Vector2 pos)
{
    worldpos = pos;
}

void coin::render(Vector2 knightPos)
{
    if (!getAlive())
        return;

    // Update animation frame
    runningTime += GetFrameTime();
    if (runningTime >= updateTime)
    {
        frame++;
        runningTime = 0.f;
        if (frame >= maxFrames)
            frame = 0;
    }

    // Set coinrec to current frame
    coinrec.x = frame * width;
    coinrec.y = 0;

    Vector2 screenPos = Vector2Subtract(worldpos, knightPos);

    Rectangle dest = {
        screenPos.x,
        screenPos.y,
        coinrec.width * scale,
        coinrec.height * scale
    };

    DrawTexturePro(texture, coinrec, dest, Vector2{0, 0}, 0.0f, WHITE);
}

Rectangle coin::get_collision_coin(Vector2 knightPos)
{
    Vector2 screenPos = Vector2Subtract(worldpos, knightPos);
    return Rectangle{
        screenPos.x,
        screenPos.y,
        coinrec.width * scale,
        coinrec.height * scale};
}