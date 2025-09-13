#include "raylib.h"
#include "character.hpp"
class Enemy
{
public:
    Enemy(Texture2D idle_texture, Texture2D run_texture,float set_scale,float set_maxframes);
    void setrespawnposition(Vector2 pos);
    void tick(float deltaTime, Vector2 knightPos, float speed, character &Knight, Enemy *allEnemies[], int enemyCount,float set_damagecooldown);
    void undoMovement();
    void enemygothit();

    Vector2 getWorldPos() { return worldPos; }

    Rectangle getCollisionRec();

    bool getAlive() { return alive; }
    void setAlive(bool isAlive) { alive = isAlive; }

    // damage checker for enemy
    int gethealth() { return health; }
    void takedamage(int dmg)
    {
        health -= dmg;
        if (health < 0)
            health = 0;
    }
    bool isdead() { return health <= 0; };

    float damageCooldownTimer = 0.f;
    float damageCooldown = 1.0f;

    // Knockback
    Vector2 knockbackVelocity = {0.f, 0.f};
    float knockbackTimer = 0.f;

private:
    Texture2D texture{LoadTexture("characters/knight_idle_spritesheet.png")};
    Texture2D idle{LoadTexture("characters/knight_idle_spritesheet.png")};
    Texture2D run{LoadTexture("characters/knight_run_spritesheet.png")};
    Vector2 screenPos{};
    Vector2 worldPos{};
    Vector2 worldPosLastFrame{};
    // 1 : facing right, -1 : facing left
    float rightLeft{1.f};
    // animation variables
    float runningTime{};
    int frame{};
    int maxFrames{6};
    float updateTime{1.f / 12.f};
    float speed;
    float width{};
    float height{};
    float scale{4.0f};

    bool alive{true};

    int health{200};
};
