#pragma once
#include <raylib.h>

class character
{
public:
    character(int windowwidth, int windowheight);
    ~character();
    // the main Logic of the character
    void trick_game_logic(float deltatime);
    void undomovement();
    void animation(float scale_animation, int maxframes_animation);
    void setskin(Texture2D newidle, Texture2D newrun);
    void setnewposition();
    // alive and dead when health is equal 0 or less than 0
    bool getAlive() { return alive; }
    void setAlive(bool isAlive) { alive = isAlive; }
    // collision of the weapon and the Knight rectangles
    Rectangle get_weapon_collision() { return weaponcollisionrec; }
    Rectangle get_collision_knight();

    // the position of the Knight character
    Vector2 getworldpos() { return worldpos; }
    Vector2 getscreenpos() { return screenpos; }

    // damage checker for the Knight
    int gethealth() { return health; }
    void takedamage(float dmg)
    {
        health -= dmg;
        if (health < 0)
            health = 0;
    }
    bool isdead() { return health <= 0; }
    bool canTakeDamage() const { return damageCooldownTimer <= 0; }
    void resetDamageCooldown() { damageCooldownTimer = damageCooldown; }
    // health renegeration
    void regeneration();
    // weapon
    void weapon_skin(Texture2D skin, Vector2 offset_right_weapon, Vector2 offset_left_weapon, float scale_weapon);
    // footstep sounds
    Sound footsteps;
    float footstepcooldown = 0.4f;
    float footsteptimer = 0.f;
    void setFootstepSound(Sound sound) { footsteps = sound; }

private:
    float damageCooldownTimer{0.f};
    float damageCooldown{0.5f}; // 0.5 seconds between taking damage
    Texture2D texture{};
    Texture2D idle{};
    Texture2D run{};
    Texture2D weapon;

    Rectangle weaponcollisionrec{};

    Vector2 screenpos;
    Vector2 worldpos;
    Vector2 worldposlastframe;
    Vector2 offset;
    Vector2 offset_right;
    Vector2 offset_left;

    bool is_walking{false};
    float scale;
    float rightleft{-1.f};
    float runningtime{};
    float updatetime{1.f / 12.f};
    float speed{4.f};
    float width{};
    float height{};
    float scale_private_weapon;

    int maxframes;
    int frame{};
    float scale_reducer{20.f};

    bool alive{true};

    int health{100};
};
