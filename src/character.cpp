#include "character.hpp"
#include "raymath.h"
#include "Enemy.hpp"
character::character(int windowwidth, int windowheight)
{
    worldpos = {windowheight / 2.f, windowwidth / 2.f};
}

character::~character()
{
    UnloadTexture(texture);
}
void character::animation(float scale_animation, int maxframes_animation)
{
    scale = scale_animation;
    maxframes = maxframes_animation;
}
void character::setskin(Texture2D newIdle, Texture2D newRun)
{
    idle = newIdle;
    run = newRun;
    texture = idle;
    width = static_cast<float>(texture.width) / maxframes;
    height = static_cast<float>(texture.height);
    // to set the character in the center of the screen
    screenpos = {
        static_cast<float>(GetScreenWidth()) / 2.0f - scale * (0.5f * width),
        static_cast<float>(GetScreenHeight()) / 2.0f - scale * (0.5f * height)};
}

void character::setnewposition()
{
    worldpos = {150.f, 150.f};
    health = 100;
}

void character::weapon_skin(Texture2D skin, Vector2 offset_right_weapon, Vector2 offset_left_weapon, float scale_weapon)
{
    weapon = skin;
    scale_private_weapon = scale_weapon;
    offset_right = offset_right_weapon;
    offset_left = offset_left_weapon;
}
void character::trick_game_logic(float deltatime)
{
    if (!getAlive())
    {
        return;
    }
    worldposlastframe = worldpos;
    Vector2 direction = {0.f, 0.f};

    if (IsKeyDown(KEY_A))
    {
        direction.x -= 1.f;
    }
    if (IsKeyDown(KEY_D))
    {
        direction.x += 1.f;
    }
    if (IsKeyDown(KEY_W))
    {
        direction.y -= 1.f;
    }
    if (IsKeyDown(KEY_S))
    {
        direction.y += 1.f;
    }

    if (Vector2Length(direction) != 0.0f)
    {
        worldpos = Vector2Add(worldpos, Vector2Scale(Vector2Normalize(direction), speed));
        rightleft = direction.x < 0.f ? -1.f : 1.f;
        texture = run;
        footsteptimer -= deltatime;
        if (footsteptimer <= 0.f)
        {
            PlaySound(footsteps);
            footsteptimer = footstepcooldown; // Reset timer
        }
    }
    else
    {
        texture = idle;
        footsteptimer = 0.f;
    }
    // animation
    runningtime += deltatime;
    if (runningtime >= updatetime)
    {
        frame++;
        runningtime = 0;
        if (frame >= maxframes)
        {
            frame = 0;
        }
    }
    Vector2 origin{};
    float rotation_sword{};
    if (rightleft > 0.f)
    {
        origin = {0.f, weapon.height * scale_private_weapon};
        offset = offset_right;
        weaponcollisionrec = {
            getscreenpos().x + offset.x,
            getscreenpos().y + offset.y - weapon.height * scale_private_weapon,
            weapon.width * scale_private_weapon,
            weapon.height * scale_private_weapon};
        rotation_sword = IsMouseButtonDown(MOUSE_BUTTON_LEFT) ? 35.f : 0.f;
    }
    else
    {
        origin = {weapon.width * scale_private_weapon, weapon.height * scale_private_weapon};
        offset = offset_left;
        weaponcollisionrec = {
            getscreenpos().x + offset.x - weapon.width * scale_private_weapon,
            getscreenpos().y + offset.y - weapon.height * scale_private_weapon,
            weapon.width * scale_private_weapon,
            weapon.height * scale_private_weapon};
        rotation_sword = IsMouseButtonDown(MOUSE_BUTTON_LEFT) ? -35.f : 0.f;
    }
    // Draw the character
    Rectangle source{frame * width, 0.f, rightleft * width, height};
    Rectangle dest{screenpos.x, screenpos.y, scale * width, scale * height};
    DrawTexturePro(texture, source, dest, {0, 0}, 0.f, WHITE);
    // draw the sword
    Rectangle source_sword{0.f, 0.f, static_cast<float>(weapon.width) * rightleft, static_cast<float>(weapon.height)};
    Rectangle dest_sword{getscreenpos().x + offset.x, getscreenpos().y + offset.y, weapon.width * scale_private_weapon, weapon.height * scale_private_weapon};
    DrawTexturePro(weapon, source_sword, dest_sword, origin, rotation_sword, WHITE);
    // reduce cooldown timer
    if (damageCooldownTimer > 0)
    {
        damageCooldownTimer -= deltatime;
    }
}
void character::undomovement()
{
    worldpos = worldposlastframe;
}
void character::regeneration()
{
    health += 30;
    if (health > 100)
        health = 100; // Clamp health
}
Rectangle character::get_collision_knight()
{
    return Rectangle{
        screenpos.x,
        screenpos.y,
        (width * scale - scale_reducer),
        (height * scale - scale_reducer)};
}
