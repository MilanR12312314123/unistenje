#include "raylib.h"
#include "loadingmap.h"
#include <cmath>
#include <iostream>


static float ClampFloat(float value, float min, float max) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

int main() {
    InitWindow(1000, 700, " ");
    SetTargetFPS(60);

    Texture2D Player = LoadTexture("assets/Player/Player.png");
    Texture2D PlayerMirror = LoadTexture("assets/Player/PlayerMirror.png");
    GameMap map = LoadMap("assets/map.tmx", "assets/");

    float scale = 3.0f;

    Rectangle PlayerF = {0,   0,  32, 32};
    Rectangle PlayerB = {0,   64, 32, 32};
    Rectangle PlayerR = {0,   32, 32, 32};
    Rectangle PlayerL = {160, 32, 32, 32};
    Rectangle currentrec = PlayerF;

    Texture2D currentTex = Player;

    Camera2D cam = { 0 };
    cam.offset = { 500, 350 };
    cam.zoom = 3.0f;

    Vector2 player = { 200, 200 };

    while (!WindowShouldClose()) {
        float speed = 2.0f;
//ovaj deo koda znaci da sam apsolutno uzasan u programiranju i da nisam mogao da se setim
//nikakve bolje alternative nego samo da napisem ovako hard kodano, dakle uzasan sam unisti me.
        if (IsKeyDown(KEY_W) && IsKeyDown(KEY_A)) {
            speed = 2/sqrt(2);
        }
        if (IsKeyDown(KEY_W) && IsKeyDown(KEY_D)) {
            speed = 2/sqrt(2);
        }
        if (IsKeyDown(KEY_S) && IsKeyDown(KEY_A)) {
            speed = 2/sqrt(2);
        }
        if (IsKeyDown(KEY_S) && IsKeyDown(KEY_D)) {
            speed = 2/sqrt(2);
        }


        Vector2 newPos = player;

        if (IsKeyDown(KEY_W)) {

            currentrec = PlayerB;
            currentTex = Player;
            newPos.y -= speed;
        }
        if (IsKeyDown(KEY_S)) {

            currentrec = PlayerF;
            currentTex = Player;
            newPos.y += speed;
        }
        if (IsKeyDown(KEY_A)) {

            currentrec = PlayerL;
            currentTex = PlayerMirror;
            newPos.x -= speed;
        }
        if (IsKeyDown(KEY_D)) {

            currentrec = PlayerR;
            currentTex = Player;
            newPos.x += speed;
        }

        int padding = 2;
        int x1 = (int)(newPos.x + padding)      / map.tileW;
        int x2 = (int)(newPos.x + 32 - padding) / map.tileW;
        int y1 = (int)(newPos.y + 16)           / map.tileH;
        int y2 = (int)(newPos.y + 32 - padding) / map.tileH;

        bool solid = MapIsSolid(map, x1, y1) || MapIsSolid(map, x2, y1) ||
                     MapIsSolid(map, x1, y2) || MapIsSolid(map, x2, y2);

        if (!solid) player = newPos;

        float mapWidth  = map.mapW * map.tileW;
        float mapHeight = map.mapH * map.tileH;

        player.x = ClampFloat(player.x, 0, mapWidth  - 32);
        player.y = ClampFloat(player.y, 0, mapHeight - 32);

        float halfW = (GetScreenWidth()  / 2.0f) / cam.zoom;
        float halfH = (GetScreenHeight() / 2.0f) / cam.zoom;

        cam.target.x = ClampFloat(player.x + 16, halfW, mapWidth  - halfW);
        cam.target.y = ClampFloat(player.y + 16, halfH, mapHeight - halfH);

        BeginDrawing();
        ClearBackground(BLACK);

        BeginMode2D(cam);

        DrawMapBackground(map, cam);
        Rectangle destRect = { player.x, player.y, 32, 32 };
        DrawTexturePro(currentTex, currentrec, destRect, {0, 0}, 0.0f, WHITE);

        DrawMapForeground(map, cam);

        EndMode2D();
        EndDrawing();
    }

    UnloadMap(map);
    CloseWindow();
    return 0;
}