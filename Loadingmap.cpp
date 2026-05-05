#include "loadingmap.h"
#include "tinyxml2.h"
#include <sstream>
#include <algorithm>

using namespace tinyxml2;

static std::vector<int> parseCSV(const char* text, int count) {
    std::vector<int> result;
    std::stringstream ss(text);
    std::string token;

    while (std::getline(ss, token, ',')) {
        token.erase(std::remove(token.begin(), token.end(), '\n'), token.end());
        token.erase(std::remove(token.begin(), token.end(), '\r'), token.end());
        if (!token.empty()) result.push_back(std::stoi(token));
    }

    return result;
}

static std::string getFile(const std::string& path) {
    size_t p = path.find_last_of("/\\");
    return (p == std::string::npos) ? path : path.substr(p + 1);
}

GameMap LoadMap(const std::string& tmxPath, const std::string& assetsFolder) {
    GameMap map;

    XMLDocument doc;
    doc.LoadFile(tmxPath.c_str());

    XMLElement* root = doc.FirstChildElement("map");

    map.mapW = root->IntAttribute("width");
    map.mapH = root->IntAttribute("height");
    map.tileW = root->IntAttribute("tilewidth");
    map.tileH = root->IntAttribute("tileheight");

    // ================= TILESETS =================
    for (XMLElement* ts = root->FirstChildElement("tileset"); ts; ts = ts->NextSiblingElement("tileset")) {
        Tileset t;
        t.firstGid = ts->IntAttribute("firstgid");

        const char* src = ts->Attribute("source");

        if (src) {
            XMLDocument tsx;
            std::string path = assetsFolder + src;
            tsx.LoadFile(path.c_str());

            XMLElement* r = tsx.FirstChildElement("tileset");

            t.tileW = r->IntAttribute("tilewidth");
            t.tileH = r->IntAttribute("tileheight");
            t.columns = r->IntAttribute("columns");

            XMLElement* img = r->FirstChildElement("image");
            std::string imgPath = assetsFolder + getFile(img->Attribute("source"));

            t.texture = LoadTexture(imgPath.c_str());
        }

        map.tilesets.push_back(t);
    }

    for (size_t i = 0; i < map.tilesets.size(); i++) {
        if (i + 1 < map.tilesets.size())
            map.tilesets[i].lastGid = map.tilesets[i + 1].firstGid - 1;
        else
            map.tilesets[i].lastGid = 999999;
    }

    // ================= LAYERS =================
    for (XMLElement* l = root->FirstChildElement("layer"); l; l = l->NextSiblingElement("layer")) {
        TileLayer layer;

        layer.name = l->Attribute("name");
        layer.width = l->IntAttribute("width");
        layer.height = l->IntAttribute("height");

        const char* data = l->FirstChildElement("data")->GetText();

        layer.data = parseCSV(data, layer.width * layer.height);

        map.layers.push_back(layer);
    }

    return map;
}

// ================= DRAW TILE =================
static void drawTile(const GameMap& map, int gid, int x, int y) {
    if (gid <= 0) return;

    const Tileset* ts = nullptr;

    for (auto& t : map.tilesets) {
        if (gid >= t.firstGid && gid <= t.lastGid) {
            ts = &t;
            break;
        }
    }

    if (!ts) return;

    int id = gid - ts->firstGid;

    Rectangle src = {
        (float)((id % ts->columns) * ts->tileW),
        (float)((id / ts->columns) * ts->tileH),
        (float)ts->tileW,
        (float)ts->tileH
    };

    Rectangle dst = {
        (float)(x * map.tileW),
        (float)(y * map.tileH),
        (float)map.tileW,
        (float)map.tileH
    };

    DrawTexturePro(ts->texture, src, dst, {0,0}, 0, WHITE);
}

// ================= DRAW LAYER =================
static void drawLayer(const GameMap& map, const TileLayer& layer) {
    for (int y = 0; y < layer.height; y++) {
        for (int x = 0; x < layer.width; x++) {
            drawTile(map, layer.data[y * layer.width + x], x, y);
        }
    }
}

// ================= PUBLIC =================
void DrawMapBackground(const GameMap& map, Camera2D cam) {
    for (auto& l : map.layers) {
        if (l.name == "LAYER THAT DRAWS AFTER CHARACTER") continue;
        drawLayer(map, l);
    }
}

void DrawMapForeground(const GameMap& map, Camera2D cam) {
    for (auto& l : map.layers) {
        if (l.name == "LAYER THAT DRAWS AFTER CHARACTER")
            drawLayer(map, l);
    }
}

bool MapIsSolid(const GameMap& map, int col, int row) {
    for (auto& l : map.layers) {
        if (l.name != "COLLISION") continue;

        if (l.data[row * l.width + col] != 0)
            return true;
    }
    return false;
}

void UnloadMap(GameMap& map) {
    for (auto& t : map.tilesets) UnloadTexture(t.texture);
}