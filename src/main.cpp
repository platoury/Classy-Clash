#include <raylib.h>
#include <stdio.h>
#include "button.hpp"
#include "character.hpp"
#include "raymath.h"
#include "Prop.hpp"
#include "Enemy.hpp"
#include "potion.hpp"
#include "coin.hpp"
#include <stdbool.h>
#define MAX_LEVEL 5
// GAME LOGIC
enum Gamescreen
{
    MENU,
    GAME,
    SHOP,
    SHOP_2,
    LOADING,
    WIN_THEME,
    LOSE_THEME,
    PAUSE

};
enum SkinType
{
    SKIN_DEFAULT,
    SKIN_HOODED,
    SKIN_PINKMONSTER,
    SKIN_WHITEMONSTER,
    SKIN_BLUEMONSTER
};
SkinType selected_skin = SKIN_DEFAULT;
Gamescreen currentscreen = MENU;
// set screen win
void set_screen_win(Texture2D image, SkinType skin);
// function for attacking
void handleattackhero(Enemy &enemy, character &hero, float damage, Sound &death_sound, Sound damge_sound);
void handleattackenemy(Enemy &enemy, character &hero, float damage, Sound &enemy_damage_sound, float intensity_damage_shake, float duration_damage_shake); // function for selecting the skin
void set_skin_button(button &unlock_button, button &select_button, bool &is_bought, int gold_needed, int level_needed, SkinType choose_skin, Sound select_sound);
struct Skin
{
    float skin_scale;
    Texture2D skinidle;
    Texture2D skinrun;
    Texture2D skinimage;
    Vector2 skinposition;
    Rectangle skinrectangle;
};
Skin LoadSkin(const char *imagepathidle, const char *imagepathrun, const char *imagepathdisplay, Vector2 imageposition, float imagescale);
// Screen shake variables
float shakeDuration = 0.0f;
float shakeIntensity; // how strong the shake is
Vector2 shakeOffset = {0, 0};
// adjust the damage for each skin and enemy
float damage_default{30};
float damage_hooded{60};
float damage_blue{85};
float damage_white{100};
float damage_pink{130};
float set_damage_Knight;
int enemies_killed = 0;
// level up system and gold system
int level = 1;
int gold = 0;
// items bought
bool blue_bought{false};
// select logic
bool default_unlocked{false};
bool hooded_unlocked{false};
bool blue_unlocked{false};
bool white_unlocked{false};
bool pink_unlocked{false};
// Pause Logic
bool pause{false};
int main(void)
{
    const int window_width{500};
    const int window_height{500};
    InitWindow(window_width, window_height, "Classy CLash");
    InitAudioDevice();
    SetTargetFPS(60);
    bool gameopened{true};
    // vectors
    Vector2 map_pos{0, 0};
    float map_scale{4.5f};
    // set game icon
    Image icon = LoadImage("Background/Icon.png");
    SetWindowIcon(icon);
    // textures
    Texture2D background_main_menu = LoadTexture("Background/main menu.png");
    Texture2D background_game;
    Texture2D pause_menu = LoadTexture("Background/pause.png");
    Texture2D level_1 = LoadTexture("Background/level 1.png");
    Texture2D level_2 = LoadTexture("Background/level 2.png");
    Texture2D level_3 = LoadTexture("Background/level 3.png");
    Texture2D level_4 = LoadTexture("Background/level 4.png");
    Texture2D level_5 = LoadTexture("Background/level 5.png");
    // for shop background
    Texture2D shop_background = LoadTexture("Background/Shop.png");
    Texture2D classy_clash_logo = LoadTexture("Background/Classy Clash Logo.png");
    Texture2D shop_2_background = LoadTexture("Background/Shop 2.png");
    // textures for Loading screen
    Texture2D Loading_1 = LoadTexture("Background/Loading level 1.png");
    Texture2D Loading_2 = LoadTexture("Background/Loading level 2.png");
    Texture2D Loading_3 = LoadTexture("Background/Loading level 3.png");
    Texture2D Loading_4 = LoadTexture("Background/Loading level 4.png");
    Texture2D Loading_5 = LoadTexture("Background/Loading level 5.png");

    // textures for the win theme
    // win screen for default monster
    Texture2D win_background = LoadTexture("Background/win theme.png");
    // textures for the lose theme
    // texture for default monster
    Texture2D lose_background = LoadTexture("Background/lose theme.png");
    // textures for SKINS (CHARACTERS)
    // Normal Skin
    Skin default_monster = LoadSkin("characters/knight_idle_spritesheet.png", "characters/knight_run_spritesheet.png", "characters/normal character.png", {0, 19.1}, 7.0f);
    // custom skins
    // RED skin
    Skin hooded_monster = LoadSkin("characters/hooded idle spritesheet.png", "characters/hooded run spritesheet.png", "characters/hooded character.jpg", {193.2, 108.9}, 4.0f);
    // Pink Monster
    Skin pink_monster = LoadSkin("characters/Pink_Monster_Idle.png", "characters/Pink_Monster_Run.png", "characters/Pink_Monster.png", {367.2, 219.2f}, 4.0f);
    // White Monster
    Skin white_monster = LoadSkin("characters/White_Monster_Idle.png", "characters/White_Monster_Run.png", "characters/White_Monster.png", {0, 219.2f}, 4.0f);
    // Blue Monster
    Skin blue_monster = LoadSkin("characters/Blue_Monster_Idle.png", "characters/Blue_Monster_Run.png", "characters/Blue_Monster.png", {365.3, 13.9}, 4.0f);
    // weapon skins
    // sword for default Knight
    Texture2D sword_default = LoadTexture("characters/weapon_sword.png");
    // sword for pink Knight
    Texture2D sword_pink = LoadTexture("characters/weapon_sword_pink_new.png");
    // sword for hooded Knight
    Texture2D sword_hooded = LoadTexture("characters/weapon_sword_hooded.png");
    // sword for blue Knight
    Texture2D sword_blue = LoadTexture("characters/weapon_sword_blue.png");
    // sword for white Knight
    Texture sword_white = LoadTexture("characters/weapon_sword_white.png");
    // set icon

    // Load Sounds of the game
    Sound goblin_damage_sound = LoadSound("Sounds/damaged.wav");
    Sound slime_damage_sound = LoadSound("Sounds/slime_damage.wav");
    Sound skeleton_damage_sound = LoadSound("Sounds/skeleton_damage.wav");
    Sound deathofbat = LoadSound("Sounds/bat death.wav");
    Sound deathofgoblin = LoadSound("Sounds/death of goblin.wav");
    Sound Knight_hit = LoadSound("Sounds/Knight hit.wav");
    Sound coin_collect = LoadSound("Sounds/coin_collect.wav");
    Sound button_sound = LoadSound("Sounds/button sound.wav");
    Sound health_sound = LoadSound("Sounds/health sound.wav");
    Sound win_sound = LoadSound("Sounds/win sound.wav");
    Sound lose_sound = LoadSound("Sounds/lose sound.wav");
    Sound buy_sound = LoadSound("Sounds/buy_sound.wav");
    Sound damge_sound = LoadSound("Sounds/damage_hit.wav");
    Music menumusic = LoadMusicStream("Sounds/Background_sound.wav");
    Music gamemusic = LoadMusicStream("Sounds/game music.wav");
    // Initializes classes for Rock and others obstucles
    // Rock
    int number_rocks = 8;
    Prop *rocks[number_rocks];
    Texture2D rock = LoadTexture("Background/Rock.png");
    for (int i = 0; i < number_rocks; i++)
    {
        rocks[i] = new Prop(rock, 4.f);
        float x = GetRandomValue(1000, 2000);
        float y = GetRandomValue(1000, 2000);
        rocks[i]->setrespawnposition(Vector2{x, y});
    }
    // Log
    int number_logs = 8;
    Prop *logs[number_logs];
    Texture2D log = LoadTexture("Background/Log.png");
    for (int i = 0; i < number_logs; i++)
    {
        logs[i] = new Prop(log, 4.f);
        float x = GetRandomValue(1000, 2000);
        float y = GetRandomValue(1000, 2000);
        logs[i]->setrespawnposition(Vector2{x, y});
    }
    // trees level 3 4 5
    int number_trees345 = 3;
    Prop *trees345[number_trees345];
    Texture2D tree345 = LoadTexture("Background/tree 3_4_5.png");
    for (int i = 0; i < number_trees345; i++)
    {
        trees345[i] = new Prop(tree345, 3.f);
        float x = GetRandomValue(700, 1000);
        float y = GetRandomValue(700, 1000);
        trees345[i]->setrespawnposition(Vector2{x, y});
    }
    // tree level 1_2
    int number_trees12 = 3;
    Prop *trees12[number_trees12];
    Texture2D tree12 = LoadTexture("Background/tree 1_2.png");
    for (int i = 0; i < number_trees12; i++)
    {
        trees12[i] = new Prop(tree12, 3.f);
        float x = GetRandomValue(700, 1000);
        float y = GetRandomValue(700, 1000);
        trees12[i]->setrespawnposition(Vector2{x, y});
    }
    // Initializes classes for coin variables
    int number_gold_coin = 10;
    coin *gold_coin[number_gold_coin];
    Texture2D gold_coin_image = LoadTexture("coins/gold coin.png");
    for (int i = 0; i < number_gold_coin; i++)
    {
        gold_coin[i] = new coin(gold_coin_image);
        float x = GetRandomValue(600, 1500);
        float y = GetRandomValue(300, 700);
        gold_coin[i]->setrespawnposition(Vector2{x, y});
    }
    // Initializes classes for health potion
    int number_potions = 5;
    Texture2D potion_health_image = LoadTexture("Background/health potion.png");
    Potion *potions_health[number_potions];
    for (int i = 0; i < number_potions; i++)
    {
        potions_health[i] = new Potion(potion_health_image, 1.5f, 0.f);
        float x = GetRandomValue(500, 1700);
        float y = GetRandomValue(350, 700);
        potions_health[i]->setrespawnposition(Vector2{x, y});
    }

    // Initializes classes for button variables
    button startup_button("Buttons/start_button.png", {141.6, 112.1}, 0.17f);
    button shop_button("Buttons/shop_button.png", {143.9, 210.3}, 0.17f);
    button exit_button("Buttons/exit_button.png", {141.6, 304.7}, 0.17f);
    button right_button("Buttons/Right_Button.png", {430, 430}, 0.8f);
    button left_button("Buttons/Left_Button.png", {8, 430}, 0.8f);
    button exit_pause("Buttons/exit_button.png", {102.5, 232.7}, 0.22f);
    button resume("Buttons/resume.png", {95.5, 93.5}, 0.22f);
    // for default
    button select_default("Buttons/select.png", {0.f, 128.7f}, 0.2f);
    // for blue
    button unlock_blue("Buttons/unlock blue.png", {373.4, 148.6f}, 0.2f);
    button select_blue("Buttons/select.png", {373.4f, 148.6f}, 0.2f);
    // for hooded
    button unlock_hooded("Buttons/unlock hooded.png", {191.1f, 234.6f}, 0.2f);
    button select_hooded("Buttons/select.png", {191.1f, 234.6f}, 0.2f);
    bool hooded_bought{false};
    // for white
    button unlock_white("Buttons/unlock white.png", {0.f, 348.2f}, 0.2f);
    button select_white("Buttons/select.png", {0.f, 348.2f}, 0.2f);
    bool white_bought{false};
    // for pink
    button unlock_pink("Buttons/unlock pink.png", {375.5f, 348.2f}, 0.2f);
    button select_pink("Buttons/select.png", {375.5f, 348.2f}, 0.2f);
    bool pink_bought{false};

    // Initializes classes for Enemy variables
    // creating new enemies
    // Enemy goblins
    int number_goblin = 10;
    Enemy *goblins[number_goblin];
    Texture goblinidle = LoadTexture("characters/goblin_idle_spritesheet.png");
    Texture goblinrun = LoadTexture("characters/goblin_run_spritesheet.png");
    for (int i = 0; i < number_goblin; i++)
    {
        goblins[i] = new Enemy(goblinidle, goblinrun, 4.f, 6);
        float x = GetRandomValue(500, 2000);
        float y = GetRandomValue(500, 1500);
        goblins[i]->setrespawnposition(Vector2{x, y});
    }
    // Enemy slimes
    int number_slimes = 5;
    Enemy *slimes[number_slimes];
    Texture slimeidle = LoadTexture("characters/slime_idle_spritesheet.png");
    Texture slimerun = LoadTexture("characters/slime_run_spritesheet.png");
    for (int i = 0; i < number_slimes; i++)
    {
        slimes[i] = new Enemy(slimeidle, slimerun, 4.f, 6);
        float x = GetRandomValue(500, 2000);
        float y = GetRandomValue(500, 1500);
        slimes[i]->setrespawnposition(Vector2{x, y});
    }
    // Enemey skeletones
    int number_skeletons = 7;
    Enemy *skeletones[number_skeletons];
    Texture skeletonidle = LoadTexture("characters/skeleton-idle.png");
    Texture skeletonrun = LoadTexture("characters/skeleton-walk.png");
    for (int i = 0; i < number_skeletons; i++)
    {
        skeletones[i] = new Enemy(skeletonidle, skeletonrun, 2.f, 6);
        float x = GetRandomValue(500, 2000);
        float y = GetRandomValue(500, 1500);
        skeletones[i]->setrespawnposition(Vector2{x, y});
    }
    // Enemy Bats
    int number_bats = 8;
    Enemy *bats[number_bats];
    Texture batidle = LoadTexture("characters/bat.png");
    Texture batrun = LoadTexture("");
    for (int i = 0; i < number_bats; i++)
    {
        bats[i] = new Enemy(batidle, batrun, 2.f, 2);
        float x = GetRandomValue(500, 2000);
        float y = GetRandomValue(500, 1500);
        bats[i]->setrespawnposition(Vector2{x, y});
    }
    // center the Knigth character at the center of the screen
    character Knight{window_width, window_height};
    // Loading variables
    float Loadingtime{};
    const float maxLoadingtime{4.0f};
    // Winning Loading variables
    float Loadingtime_win{};
    const float maxLoadingtime_win{6.f};
    // Losing Loading variables
    float Loadingtime_lose{};
    const float maxLoadingtime_lose{6.f};
    Music *currentmusic = NULL;
    // footsteps sounds
    Sound footstepsound = LoadSound("Sounds/footsteps.wav");
    Knight.footsteps = footstepsound;
    // set game icon
    while (gameopened)
    {
        BeginDrawing();
        ClearBackground(WHITE);
        // music background
        if (currentmusic != NULL)
        {
            UpdateMusicStream(*currentmusic);
        }
        if (currentscreen == MENU && currentmusic != &menumusic)
        {
            if (currentmusic != NULL)
                StopMusicStream(*currentmusic); // Stop previous music
            currentmusic = &menumusic;
            PlayMusicStream(*currentmusic);
        }
        else if (currentscreen == GAME && currentmusic != &gamemusic)
        {
            if (currentmusic != NULL)
                StopMusicStream(*currentmusic);

            currentmusic = &gamemusic;
            PlayMusicStream(*currentmusic);
        }
        if (currentscreen == MENU)
        {
            // reseting position when we restart again
            Knight.setnewposition();
            DrawTexture(background_main_menu, 0, 0, WHITE);
            DrawTextureEx(classy_clash_logo, {85, 10}, 0, 0.18f, WHITE);
            DrawText(TextFormat("GOLD: %d", gold), 5, 100, 28, YELLOW);
            DrawText(TextFormat("LEVEL: %d", level), 5, 140, 28, WHITE);
            DrawText(TextFormat("KILLS: %d", enemies_killed), 5, 180, 28, RED);
            startup_button.draw();
            exit_button.draw();
            shop_button.draw();
            Knight.setAlive(true);
            pause = false;
            for (int i = 0; i < number_goblin; i++)
            {
                goblins[i]->setAlive(true);
                goblins[i]->setrespawnposition(Vector2{(float)GetRandomValue(500, 200), (float)GetRandomValue(500, 1500)});
            }
            for (int i = 0; i < number_slimes; i++)
            {
                slimes[i]->setAlive(true);
                slimes[i]->setrespawnposition(Vector2{(float)GetRandomValue(500, 200), (float)GetRandomValue(500, 1500)});
            }
            for (int i = 0; i < number_skeletons; i++)
            {
                skeletones[i]->setAlive(true);
                skeletones[i]->setrespawnposition(Vector2{(float)GetRandomValue(500, 200), (float)GetRandomValue(500, 1500)});
            }
            for (int i = 0; i < number_bats; i++)
            {
                bats[i]->setAlive(true);
                bats[i]->setrespawnposition(Vector2{(float)GetRandomValue(500, 200), (float)GetRandomValue(500, 1500)});
            }
            for (int i = 0; i < number_potions; i++)
            {
                potions_health[i]->activate_again();
            }
            for (int i = 0; i < number_gold_coin; i++)
            {
                gold_coin[i]->setAlive(true);
                gold_coin[i]->setrespawnposition(Vector2{(float)GetRandomValue(300, 900), (float)GetRandomValue(300, 900)});
            }
            // mouse settings for collision pointers
            Vector2 mouseposition = GetMousePosition();
            bool mousepressed = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
            if (startup_button.ispressed(mouseposition, mousepressed))
            {
                // Apply selected skin before starting the game
                PlaySound(button_sound);
                if (selected_skin == SKIN_DEFAULT)
                {
                    Knight.animation(4.f, 6);
                    Knight.setskin(default_monster.skinidle, default_monster.skinrun);
                    Knight.weapon_skin(sword_default, {35.f, 55.f}, {25.f, 55.f}, 4.0f);
                    set_damage_Knight = damage_default;
                }
                if (selected_skin == SKIN_HOODED)
                {
                    Knight.animation(3.f, 6);
                    Knight.setskin(hooded_monster.skinidle, hooded_monster.skinrun);
                    Knight.weapon_skin(sword_hooded, {53.f, 75.f}, {38.f, 75.f}, 4.f);
                    set_damage_Knight = damage_hooded;
                }
                if (selected_skin == SKIN_BLUEMONSTER)
                {
                    Knight.animation(2.5f, 4);
                    Knight.setskin(blue_monster.skinidle, blue_monster.skinrun);
                    Knight.weapon_skin(sword_blue, {35.f, 75.f}, {45.f, 75.f}, 2.0f);
                    set_damage_Knight = damage_blue;
                }
                if (selected_skin == SKIN_WHITEMONSTER)
                {
                    Knight.animation(2.5f, 4);
                    Knight.setskin(white_monster.skinidle, white_monster.skinrun);
                    Knight.weapon_skin(sword_white, {30.f, 75.f}, {50.f, 75.f}, 2.0f);
                    set_damage_Knight = damage_white;
                }
                if (selected_skin == SKIN_PINKMONSTER)
                {
                    Knight.animation(2.5f, 4);
                    Knight.setskin(pink_monster.skinidle, pink_monster.skinrun);
                    Knight.weapon_skin(sword_pink, {35.f, 70.f}, {45.f, 70.f}, 2.f);
                    set_damage_Knight = damage_pink;
                }
                currentscreen = LOADING;
                Loadingtime = 0.f;
                Loadingtime_win = 0.f;
                Loadingtime_lose = 0.f;
            }
            if (shop_button.ispressed(mouseposition, mousepressed))
            {
                PlaySound(button_sound);
                currentscreen = SHOP;
            }
            if (exit_button.ispressed(mouseposition, mousepressed))
            {
                PlaySound(button_sound);
                gameopened = false;
            }
        }
        else if (currentscreen == LOADING)
        {
            Loadingtime += GetFrameTime();
            if (level == 1)
            {
                DrawTexture(Loading_1, 0, 0, WHITE);
                background_game = level_1;
            }
            if (level == 2)
            {
                DrawTexture(Loading_2, 0, 0, WHITE);
                background_game = level_2;
            }
            if (level == 3)
            {
                DrawTexture(Loading_3, 0, 0, WHITE);
                background_game = level_3;
            }
            if (level == 4)
            {
                DrawTexture(Loading_4, 0, 0, WHITE);
                background_game = level_4;
            }
            if (level == 5)
            {
                DrawTexture(Loading_5, 0, 0, WHITE);
                background_game = level_5;
            }
            if (Loadingtime >= maxLoadingtime)
            {
                currentscreen = GAME;
            }
        }
        else if (currentscreen == SHOP)

        {
            DrawTexture(shop_background, 0, 0, WHITE);
            DrawTextureEx(hooded_monster.skinimage, hooded_monster.skinposition, 0, hooded_monster.skin_scale, WHITE);
            DrawTextureEx(default_monster.skinimage, default_monster.skinposition, 0, default_monster.skin_scale, WHITE);
            DrawTextureEx(pink_monster.skinimage, pink_monster.skinposition, 0, pink_monster.skin_scale, WHITE);
            DrawTextureEx(white_monster.skinimage, white_monster.skinposition, 0, white_monster.skin_scale, WHITE);
            DrawTextureEx(blue_monster.skinimage, blue_monster.skinposition, 0, blue_monster.skin_scale, WHITE);
            select_default.draw();
            unlock_blue.draw();
            unlock_white.draw();
            unlock_pink.draw();
            unlock_hooded.draw();
            right_button.draw();
            left_button.draw();
            // choosing the skin logic
            // for default monster
            if (select_default.ispressed(GetMousePosition(), IsMouseButtonPressed(MOUSE_BUTTON_LEFT)))
            {
                PlaySound(button_sound);
                selected_skin = SKIN_DEFAULT;
            }
            // for hooded monster
            set_skin_button(unlock_hooded, select_hooded, hooded_bought, 15, 2, SKIN_HOODED, button_sound);
            // for blue monster
            set_skin_button(unlock_blue, select_blue, blue_bought, 30, 3, SKIN_BLUEMONSTER, button_sound);
            // for white monster
            set_skin_button(unlock_white, select_white, white_bought, 50, 4, SKIN_WHITEMONSTER, button_sound);
            // for pink monster
            set_skin_button(unlock_pink, select_pink, pink_bought, 90, 5, SKIN_PINKMONSTER, button_sound);
            // collision logic for the button pressing
            if (right_button.ispressed(GetMousePosition(), IsMouseButtonPressed(MOUSE_BUTTON_LEFT)))
            {
                PlaySound(button_sound);
                currentscreen = SHOP_2;
            }
            if (left_button.ispressed(GetMousePosition(), IsMouseButtonPressed(MOUSE_BUTTON_LEFT)))
            {
                PlaySound(button_sound);
                currentscreen = MENU;
            }
            if (selected_skin == SKIN_DEFAULT)
            {

                DrawTextureEx(default_monster.skinimage, {180.7f, 368.8f}, 0, default_monster.skin_scale, WHITE);
            }
            if (selected_skin == SKIN_HOODED)
            {
                DrawTextureEx(hooded_monster.skinimage, {186.2f, 357.7f}, 0, hooded_monster.skin_scale, WHITE);
            }
            if (selected_skin == SKIN_BLUEMONSTER)
            {
                DrawTextureEx(blue_monster.skinimage, {179.7f, 348.2f}, 0, blue_monster.skin_scale, WHITE);
            }
            if (selected_skin == SKIN_WHITEMONSTER)
            {
                DrawTextureEx(white_monster.skinimage, {185.5f, 350.1f}, 0, white_monster.skin_scale, WHITE);
            }
            if (selected_skin == SKIN_PINKMONSTER)
            {
                DrawTextureEx(pink_monster.skinimage, {183.6f, 353.1f}, 0, pink_monster.skin_scale, WHITE);
            }
        }
        else if (currentscreen == SHOP_2)
        {
            DrawTexture(shop_2_background, 0, 0, WHITE);
            left_button.draw();
            if (left_button.ispressed(GetMousePosition(), IsMouseButtonPressed(MOUSE_BUTTON_LEFT)))
            {
                PlaySound(button_sound);
                currentscreen = SHOP;
            }
        }
        // REAL GAME
        else if (currentscreen == GAME)
        {
            if (IsKeyPressed(KEY_ESCAPE))
            {
                pause = !pause;
            }
            if (currentscreen == pause) // PAUSE MENU
            {
                DrawTexture(pause_menu, 0, 0, WHITE);
                resume.draw();
                exit_pause.draw();
                if (resume.ispressed(GetMousePosition(), IsMouseButtonPressed(MOUSE_BUTTON_LEFT)))
                {
                    pause = false;
                    PlaySound(button_sound);
                }
                if (exit_pause.ispressed(GetMousePosition(), IsMouseButtonPressed(MOUSE_BUTTON_LEFT)))
                {
                    currentscreen = MENU;
                    PlaySound(button_sound);
                }
            }
            if (!pause) // REAL GAME STARTS FROM HERE IF UNPAUSED
            {
                // your main game (CLASSY CLASH HERE)
                map_pos = Vector2Add(Vector2Scale(Knight.getworldpos(), -1.f), shakeOffset);
                // Draw Background
                DrawTextureEx(background_game, map_pos, 0, map_scale, WHITE);
                // Draw every health potion we have made inside of the array
                for (int i = 0; i < number_potions; i++)
                {
                    if (potions_health[i]->isactive())
                    {
                        potions_health[i]->render(Knight.getworldpos());
                        if (CheckCollisionRecs(potions_health[i]->get_collision_potion(Knight.getworldpos()), Knight.get_collision_knight()))
                        {
                            Knight.regeneration();
                            PlaySound(health_sound);
                            potions_health[i]->deactivate();
                        }
                    }
                }
                // Draw Character
                Knight.trick_game_logic(GetFrameTime());
                // Checking map bounds if the Knight touches any of the map bounds undomovement
                if (Knight.getworldpos().x < 0.f ||
                    Knight.getworldpos().y < 0.f ||
                    Knight.getworldpos().x + window_width > background_game.width * map_scale ||
                    Knight.getworldpos().y + window_height > background_game.height * map_scale)
                {
                    Knight.undomovement();
                }
                // for every prop we have drawn check if the Knight touching the prop or no,if he touches it undomovement
                // rocks
                for (int i = 0; i < number_rocks; i++)
                {
                    rocks[i]->render(Knight.getworldpos());
                    if (CheckCollisionRecs(rocks[i]->get_collision_prop(Knight.getworldpos()), Knight.get_collision_knight()))
                    {
                        Knight.undomovement();
                    }
                }
                // logs
                for (int i = 0; i < number_logs; i++)
                {
                    logs[i]->render(Knight.getworldpos());
                    if (CheckCollisionRecs(logs[i]->get_collision_prop(Knight.getworldpos()), Knight.get_collision_knight()))
                    {
                        Knight.undomovement();
                    }
                }
                // Trees345
                if (level == 3 || level == 4 || level == 5)
                {
                    for (int i = 0; i < number_trees345; i++)
                    {
                        trees345[i]->render(Knight.getworldpos());
                        if (CheckCollisionRecs(trees345[i]->get_collision_prop(Knight.getworldpos()), Knight.get_collision_knight()))
                        {
                            Knight.undomovement();
                        }
                    }
                }
                // Trees12
                if (level == 1 || level == 2)
                {
                    for (int i = 0; i < number_trees12; i++)
                    {
                        trees12[i]->render(Knight.getworldpos());
                        if (CheckCollisionRecs(trees12[i]->get_collision_prop(Knight.getworldpos()), Knight.get_collision_knight()))
                        {
                            Knight.undomovement();
                        }
                    }
                }
                // RESPAWN THE ENEMIES
                //  respawn the goblins respawning at level 1
                if (level == 1 || level == 2 || level == 3 || level == 4 || level == 5)
                {
                    for (int i = 0; i < number_goblin; i++)
                    {
                        if (goblins[i]->getAlive())
                        {
                            goblins[i]->tick(GetFrameTime(), Knight.getworldpos(), 0.5f, Knight, goblins, number_goblin, 1.f);
                        }
                    }
                }
                // respawn the slimes respawning at level 2
                for (int i = 0; i < number_slimes; i++)
                {
                    if (level >= 2)
                    {
                        slimes[i]->tick(GetFrameTime(), Knight.getworldpos(), 0.2f, Knight, slimes, number_slimes, 2.5f);
                    }
                    else
                    {
                        slimes[i]->setAlive(false);
                    }
                }
                // respawn the skeletons respawing at level 3
                for (int i = 0; i < number_skeletons; i++)
                {
                    if (level >= 3)
                    {
                        skeletones[i]->tick(GetFrameTime(), Knight.getworldpos(), 0.7f, Knight, skeletones, number_skeletons, 0.5f);
                    }
                    else
                    {
                        skeletones[i]->setAlive(false);
                    }
                }
                // respawn the Bats respawing at level 5 and 4
                for (int i = 0; i < number_bats; i++)
                {
                    if (level >= 4)
                    {
                        bats[i]->tick(GetFrameTime(), Knight.getworldpos(), 1.5f, Knight, bats, number_bats, 0.5f);
                    }
                    else
                    {
                        bats[i]->setAlive(false);
                    }
                }
                // Enemies will hit the Knight (hero) if they collide with each other
                // For GOBLINS
                for (int i = 0; i < number_goblin; i++)
                {
                    handleattackenemy(*goblins[i], Knight, 15.f, goblin_damage_sound, 2.f, 0.3f);
                }
                // For Slimes
                for (int i = 0; i < number_slimes; i++)
                {
                    handleattackenemy(*slimes[i], Knight, 28.f, slime_damage_sound, 4.f, 0.5f);
                }
                // For SKELETONES
                for (int i = 0; i < number_skeletons; i++)
                {
                    handleattackenemy(*skeletones[i], Knight, 17.f, skeleton_damage_sound, 2.f, 0.2f);
                }
                // For BATS
                for (int i = 0; i < number_bats; i++)
                {
                    handleattackenemy(*bats[i], Knight, 5.f, goblin_damage_sound, 1.f, 0.1f);
                }
                // screen shake after being attacked
                if (shakeDuration > 0)
                {
                    shakeOffset.x = GetRandomValue(-100, 100) / 100.0f * shakeIntensity;
                    shakeOffset.y = GetRandomValue(-100, 100) / 100.0f * shakeIntensity;
                    shakeDuration -= GetFrameTime();
                }
                else
                {
                    shakeOffset = {0, 0};
                }
                // Knight will hit the enemies to kill them and give them damage (Logic)
                // Knight's damage to goblins
                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
                {
                    for (int i = 0; i < number_goblin; i++)
                    {
                        handleattackhero(*goblins[i], Knight, set_damage_Knight, deathofgoblin, damge_sound); // or vary damage if needed
                    }
                }
                // Knight's damage to slimes
                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
                {
                    for (int i = 0; i < number_slimes; i++)
                    {
                        handleattackhero(*slimes[i], Knight, set_damage_Knight * 2, deathofgoblin, damge_sound); // or vary damage if needed
                    }
                }
                // Knight's damage to skeletons
                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
                {
                    for (int i = 0; i < number_skeletons; i++)
                    {
                        handleattackhero(*skeletones[i], Knight, set_damage_Knight * 2, deathofgoblin, damge_sound); // or vary damage if needed
                    }
                }
                // Knight's damage to bats
                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
                {
                    for (int i = 0; i < number_bats; i++)
                    {
                        handleattackhero(*bats[i], Knight, set_damage_Knight * 4, deathofbat, damge_sound);
                    }
                }
                // Coin Logic
                for (int i = 0; i < number_gold_coin; i++)
                {
                    if (gold_coin[i]->getAlive())
                    {
                        gold_coin[i]->render(Knight.getworldpos());
                        if (CheckCollisionRecs(gold_coin[i]->get_collision_coin(Knight.getworldpos()), Knight.get_collision_knight()))
                        {
                            gold += 5;
                            PlaySound(coin_collect);
                            gold_coin[i]->setAlive(false);
                        }
                    }
                }
                DrawText(TextFormat("HEALTH: %d", Knight.gethealth()), 50, 50, 30, RED);
                DrawText(TextFormat("GOLD: %d", gold), 50, 80, 30, YELLOW);
                DrawText(TextFormat("KILLS: %d", enemies_killed), 50, 110, 30, RED);
                bool allgoblinsdead = true;
                for (int i = 0; i < number_goblin; i++)
                {
                    if (goblins[i]->getAlive())
                    {
                        allgoblinsdead = false;
                        break;
                    }
                }
                bool allslimesdead = true;
                for (int i = 0; i < number_slimes; i++)
                {
                    if (slimes[i]->getAlive())
                    {
                        allslimesdead = false;
                        break;
                    }
                }
                bool allskeletonesdead = true;
                for (int i = 0; i < number_skeletons; i++)
                {
                    if (skeletones[i]->getAlive())
                    {
                        allskeletonesdead = false;
                        break;
                    }
                }
                bool allbatesdead = true;
                for (int i = 0; i < number_bats; i++)
                {
                    if (bats[i]->getAlive())
                    {
                        allbatesdead = false;
                        break;
                    }
                }
                if (allgoblinsdead && allslimesdead && allskeletonesdead && allbatesdead)
                {
                    if (currentmusic != NULL)
                        StopMusicStream(*currentmusic);
                    PlaySound(win_sound);
                    if (level < MAX_LEVEL)
                        level++;
                    currentscreen = WIN_THEME;
                }
                if (!Knight.getAlive())
                {
                    if (currentmusic != NULL)
                    {
                        StopMusicStream(*currentmusic);
                    }
                    PlaySound(lose_sound);
                    if (level <= MAX_LEVEL && level < 0)
                        level--;
                    currentscreen = LOSE_THEME;
                }
            }
        }
        else if (currentscreen == WIN_THEME)
        {
            Loadingtime_win += GetFrameTime();
            DrawTexture(win_background, 0, 0, WHITE);
            if (Loadingtime_win >= maxLoadingtime_win)
            {
                currentscreen = MENU;
            }
        }
        else if (currentscreen == LOSE_THEME)
        {
            Loadingtime_lose += GetFrameTime();
            DrawTexture(lose_background, 0, 0, WHITE);
            if (Loadingtime_lose >= maxLoadingtime_lose)
            {
                currentscreen = MENU;
            }
        }
        if (IsKeyPressed(KEY_X))
        {
            currentscreen = MENU;
        }

        DrawFPS(10, 10);
        EndDrawing();
    };
    UnloadTexture(hooded_monster.skinimage);
    UnloadTexture(shop_background);
    UnloadTexture(blue_monster.skinimage);
    UnloadTexture(white_monster.skinimage);
    UnloadTexture(pink_monster.skinimage);
    UnloadTexture(default_monster.skinimage);
    UnloadTexture(background_main_menu);
    UnloadTexture(background_game);
    UnloadTexture(classy_clash_logo);
    UnloadTexture(lose_background);
    UnloadTexture(win_background);
    UnloadTexture(potion_health_image);
    UnloadTexture(sword_default);
    UnloadTexture(sword_pink);
    UnloadTexture(sword_hooded);
    UnloadTexture(sword_blue);
    UnloadTexture(sword_white);
    UnloadTexture(Loading_1);
    UnloadTexture(Loading_2);
    UnloadTexture(Loading_3);
    UnloadTexture(Loading_4);
    UnloadTexture(Loading_5);
    UnloadSound(goblin_damage_sound);
    UnloadSound(slime_damage_sound);
    UnloadSound(Knight_hit);
    UnloadSound(deathofbat);
    UnloadSound(deathofgoblin);
    UnloadSound(coin_collect);
    UnloadSound(button_sound);
    UnloadSound(win_sound);
    UnloadSound(lose_sound);
    UnloadSound(buy_sound);
    UnloadSound(damge_sound);
    CloseWindow();
    CloseAudioDevice();
}
void handleattackhero(Enemy &enemy, character &hero, float damage, Sound &death_sound, Sound damge_sound)
{
    if (!enemy.getAlive())
    {
        return;
    }
    if (CheckCollisionRecs(enemy.getCollisionRec(), hero.get_weapon_collision()))
    {
        if (hero.getAlive())
        {
            enemy.takedamage(damage);
            PlaySound(damge_sound);
            // Vector2 direction = Vector2Normalize(Vector2Subtract(enemy.getWorldPos(), hero.getworldpos()));
            // enemy.knockbackVelocity = Vector2Scale(direction, 50.f); // adjust knockback speed
            // enemy.knockbackTimer = 0.09f;
            if (enemy.isdead())
            {
                PlaySound(death_sound);
                enemies_killed ++;
                enemy.setAlive(false);
            }
        }
    }
}

void handleattackenemy(Enemy &enemy, character &hero, float damage, Sound &enemy_damage_sound, float intensity_damage_shake, float duration_damage_shake)
{
    if (!enemy.getAlive())
        return;

    if (CheckCollisionRecs(hero.get_collision_knight(), enemy.getCollisionRec()))
    {
        if (hero.getAlive() && enemy.damageCooldownTimer <= 0.f)
        {
            hero.takedamage(damage);
            shakeIntensity = intensity_damage_shake;
            shakeDuration = duration_damage_shake;
            enemy.damageCooldownTimer = enemy.damageCooldown;
            PlaySound(enemy_damage_sound);
        }

        if (hero.isdead())
        {
            hero.setAlive(false);
        }
    }
}
void set_skin_button(button &unlock_button, button &select_button, bool &is_bought, int gold_needed, int level_needed, SkinType choose_skin, Sound select_sound)
{
    if (unlock_button.ispressed(GetMousePosition(), IsMouseButtonPressed(MOUSE_BUTTON_LEFT)))
    {
        if (!is_bought && gold >= gold_needed && level >= level_needed)
        {
            gold -= gold_needed;
            unlock_button = select_button;
            is_bought = true;
        }
        if (is_bought)
        {
            PlaySound(select_sound);
            selected_skin = choose_skin;
        }
    }
}
Skin LoadSkin(const char *imagepathidle, const char *imagepathrun, const char *imagepathdisplay, Vector2 imageposition, float imagescale)
{
    Skin skin;
    skin.skinidle = LoadTexture(imagepathidle);
    skin.skinrun = LoadTexture(imagepathrun);
    skin.skinimage = LoadTexture(imagepathdisplay);
    skin.skinposition = imageposition;
    skin.skin_scale = imagescale;
    skin.skinrectangle = {imageposition.x,
                          imageposition.y,
                          static_cast<int>(skin.skinimage.width) * skin.skin_scale,
                          static_cast<int>(skin.skinimage.height) * skin.skin_scale};
    return skin;
}