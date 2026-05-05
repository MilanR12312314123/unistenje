#pragma once
#include "raylib.h"
#include <vector>
#include <string>

struct Tileset {
    int firstGid = 0;
    int lastGid = 0;
    int tileW = 0;
    int tileH = 0;
    int columns = 0;
    Texture2D texture = {};
};

struct TileLayer {
    std::string name;
    int width = 0;
    int height = 0;
    std::vector<int> data;
};

struct GameMap {
    int mapW = 0;
    int mapH = 0;
    int tileW = 0;
    int tileH = 0;

    std::vector<Tileset> tilesets;
    std::vector<TileLayer> layers;
};

GameMap LoadMap(const std::string& tmxPath, const std::string& assetsFolder);

void DrawMapBackground(const GameMap& map, Camera2D cam);
void DrawMapForeground(const GameMap& map, Camera2D cam);

bool MapIsSolid(const GameMap& map, int col, int row);
void UnloadMap(GameMap& map);