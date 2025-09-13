#include "Enemy.hpp"
#include "raymath.h"
Enemy::Enemy(Texture2D idle_texture, Texture2D run_texture, float set_scale, float set_maxframes) : texture(idle_texture),
                                                                                                    idle(idle_texture),
                                                                                                    run(run_texture),
                                                                                                    scale(set_scale),
                                                                                                    maxFrames(set_maxframes)
{
    width = texture.width / maxFrames;
    height = texture.height;
}

void Enemy::setrespawnposition(Vector2 pos)
{
    worldPos = pos;
    health = 200;
}

void Enemy::tick(float deltaTime, Vector2 knightPos, float speed, character &Knight, Enemy *allEnemies[], int enemyCount, float set_damagecooldown)

{
    if (!getAlive())
        return;
    damageCooldown = set_damagecooldown;
    worldPosLastFrame = worldPos;
    // Apply knockback if active
    if (knockbackTimer > 0.f)
    {
        worldPos = Vector2Add(worldPos, Vector2Scale(knockbackVelocity, deltaTime));
        knockbackTimer -= deltaTime;
        // Skip normal movement while being knocked back
        return;
    }
    // Move toward knight
    Vector2 toTarget = Vector2Subtract(knightPos, worldPos);
    float distance = Vector2Length(toTarget);

    // Face the player
    rightLeft = (toTarget.x < 0) ? -1.0f : 1.0f;

    // Normalize and scale
    toTarget = Vector2Normalize(toTarget);
    toTarget = Vector2Scale(toTarget, speed);
    if (damageCooldownTimer > 0)
    {
        damageCooldownTimer -= deltaTime;
    }
    // Separation force
    Vector2 separationForce = {0, 0};
    const float separationDistance = 300.0f;

    for (int i = 0; i < enemyCount; i++)
    {
        if (allEnemies[i] == this || !allEnemies[i]->getAlive())
            continue;

        Vector2 toOther = Vector2Subtract(worldPos, allEnemies[i]->getWorldPos());
        float distance = Vector2Length(toOther);

        if (distance < separationDistance && distance > 0.01f)
        {
            Vector2 away = Vector2Scale(Vector2Normalize(toOther), (separationDistance - distance) / separationDistance);
            separationForce = Vector2Add(separationForce, away);
        }
    }

    // Combine movement toward Knight and separation force
    Vector2 move = Vector2Add(toTarget, separationForce);
    move = Vector2Normalize(move);
    move = Vector2Scale(move, speed);

    if (distance > 5.0f)
        worldPos = Vector2Add(worldPos, move);

    if (distance > 5.0f) // avoid jitter if too close
        worldPos = Vector2Add(worldPos, toTarget);

    // Animate
    runningTime += deltaTime;
    if (runningTime >= updateTime)
    {
        frame++;
        runningTime = 0.f;
        if (frame >= maxFrames)
            frame = 0;
    }
    // attacking delay waves

    // Calculate screen position relative to player
    screenPos = {
        worldPos.x - knightPos.x + 384 / 2.0f,
        worldPos.y - knightPos.y + 384 / 2.0f};

    Rectangle source{frame * width, 0.f, rightLeft * width, height};
    Rectangle dest{screenPos.x, screenPos.y, scale * width, scale * height};
    DrawTexturePro(texture, source, dest, Vector2{}, 0.f, WHITE);
}

void Enemy::undoMovement()
{
    worldPos = worldPosLastFrame;
}

Rectangle Enemy::getCollisionRec()
{
    return Rectangle{
        screenPos.x,
        screenPos.y,
        width * scale,
        height * scale};
}
