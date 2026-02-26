#include "MapReader.h"
#include <fstream>
#include <nlohmann/json.hpp>
#include <iostream>
#include "Cache.h"
#include "TileEntity.h"

using json = nlohmann::json;

TileMap* MapReader:: LoadMap(const std::string& filename, TextureCache* textureCache, FileLoader* fileLoader)
{
    std::ifstream file = fileLoader->LoadFile(filename);
    if (!file.is_open())
        throw std::runtime_error("Cannot open file: " + filename);

    json mapJson;
    file >> mapJson;

    int width = mapJson["width"];
    int height = mapJson["height"];
    int tileWidth = mapJson["tilewidth"];
    int tileHeight = mapJson["tileheight"];

    TileMap* tileMap = new TileMap(width, height, tileWidth, tileHeight);

    for (const auto& tilesetJson : mapJson["tilesets"])
    {
        int firstGid = tilesetJson["firstgid"];
        json tilesetData;
        std::string tilesetFilename;

        if (tilesetJson.contains("source"))
        {
            std::string tilesetSource = tilesetJson["source"];
            size_t lastSlash = tilesetSource.find_last_of("/\\");
            tilesetFilename = (lastSlash != std::string::npos) ?
                tilesetSource.substr(lastSlash + 1) : tilesetSource;

            if (!LoadExternalTileset(tilesetFilename, fileLoader, tilesetData))
                continue;
        }
        else
        {
            tilesetData = tilesetJson;
        }

        int tilesetTileWidth = tilesetData.value("tilewidth", tileWidth);
        int tilesetTileHeight = tilesetData.value("tileheight", tileHeight);

        if (tilesetData.contains("image"))
        {
            std::string imagePath = tilesetData["image"];
            size_t lastSlash = imagePath.find_last_of("/\\");
            std::string imageName = (lastSlash != std::string::npos) ?
                imagePath.substr(lastSlash + 1) : imagePath;

            sf::Texture* texture = &textureCache->GetTexture(imageName);
            tileMap->AddTileset(firstGid, texture, tilesetTileWidth, tilesetTileHeight);
        }

        if (tilesetData.contains("tiles"))
        {
            const auto& tiles = tilesetData["tiles"];
            if (tiles.is_array())
            {
                for (const auto& tileInfo : tiles)
                {
                    ProcessTileCollision(tileInfo, firstGid, tileMap);
                }
            }
            else if (tiles.is_object())
            {
                for (auto it = tiles.begin(); it != tiles.end(); ++it)
                {
                    int tileId = std::stoi(it.key());
                    ProcessTileCollision(it.value(), firstGid, tileMap, tileId);
                }
            }
        }
    }

    ProcessLayers(mapJson["layers"], tileMap);
    return tileMap;
}

bool MapReader::LoadExternalTileset(const std::string& tilesetSource, FileLoader* fileLoader, nlohmann::json& tilesetData)
{
    std::ifstream tilesetFile = fileLoader->LoadFile(tilesetSource);
    if (tilesetFile.is_open())
    {
        try 
        {
            tilesetFile >> tilesetData;
            std::cout << "Loaded external tileset: " << tilesetSource << std::endl;

            if (tilesetData.contains("tiles") && tilesetData["tiles"].is_array())
                std::cout << "Found " << tilesetData["tiles"].size() << " tiles with properties" << std::endl;

            return true;
        }
        catch (const std::exception& e) 
        {
            std::cerr << "Error parsing tileset JSON: " << e.what() << std::endl;
            return false;
        }
    }
    else
    {
        std::cerr << "Failed to load external tileset: " << tilesetSource << std::endl;
        return false;
    }
}

void MapReader::ProcessTileCollision(const nlohmann::json& tileInfo, int firstGid, TileMap* tileMap, int overrideTileId)
{
    int tileId = overrideTileId;

    if (tileId == -1 && tileInfo.contains("id"))
        tileId = tileInfo["id"];

    if (tileId == -1)
        return;

    int globalId = firstGid + tileId;

    if (tileInfo.contains("objectgroup") &&
        tileInfo["objectgroup"].contains("objects") &&
        tileInfo["objectgroup"]["objects"].is_array())
    {
        const auto& objects = tileInfo["objectgroup"]["objects"];

        if (!objects.empty())
        {
            const auto& obj = objects[0];

            if (obj.contains("x") && obj.contains("y") &&
                obj.contains("width") && obj.contains("height"))
            {
                float x = obj["x"];
                float y = obj["y"];
                float width = obj["width"];
                float height = obj["height"];

                tileMap->AddTileCollision(globalId, x, y, width, height);
                std::cout << "Added collision for tile ID " << globalId
                    << " at (" << x << "," << y << ") size: "
                    << width << "x" << height << std::endl;
            }
        }
    }
}

void MapReader::ProcessLayers(const nlohmann::json& layers, TileMap* tileMap)
{
    for (const auto& layerJson : layers)
    {
        if (!layerJson.contains("name"))
            continue;

        std::string name = layerJson["name"];
        bool visible = layerJson.value("visible", true);

        if (layerJson.contains("layers") && layerJson["layers"].is_array())
        {
            ProcessLayers(layerJson["layers"], tileMap);
        }
        else if (layerJson.contains("type") && layerJson["type"] == "tilelayer" && layerJson.contains("data"))
        {
            std::vector<int> tileIds = layerJson["data"].get<std::vector<int>>();
            tileMap->AddLayer(tileIds, name, visible);
        }
        else if (layerJson.contains("type") && layerJson["type"] == "objectgroup" && layerJson.contains("objects"))
        {
            for (const auto& objJson : layerJson["objects"])
            {
                if (objJson.contains("gid"))
                {
                    int gid = objJson["gid"];
                    float x = objJson.value("x", 0.0f);
                    float y = objJson.value("y", 0.0f);
                    float width = objJson.value("width", static_cast<float>(tileMap->GetTileWidth()));
                    float height = objJson.value("height", static_cast<float>(tileMap->GetTileHeight()));

                    bool behind = false;
                    if (objJson.contains("properties"))
                    {
                        for (const auto& prop : objJson["properties"])
                        {
                            if (prop["name"] == "behind" && prop["value"].get<bool>())
                            {
                                behind = true;
                                break;
                            }
                        }
                    }

                    tileMap->AddObject(gid, x, y, width, height, layerJson["name"], behind);
                }
                else if (objJson.contains("x") && objJson.contains("y"))
                {
                    float x = objJson["x"];
                    float y = objJson["y"];
                    float width = objJson.value("width", 0.0f);
                    float height = objJson.value("height", 0.0f);

                    bool isCollidable = (name.find("collision") != std::string::npos ||
                        name == "floor_trap" ||
                        name == "statue" ||
                        name == "tomb" ||
                        name == "wall_trap" ||
                        name == "small_object" ||
                        name == "lootchest" ||
                        objJson.value("type", "") == "collision");

                    if (objJson.contains("properties"))
                    {
                        for (const auto& prop : objJson["properties"])
                        {
                            if (prop["name"] == "collidable" && prop["value"].get<bool>())
                            {
                                isCollidable = true;
                                break;
                            }
                        }
                    }

                    if (isCollidable)
                        tileMap->SetCollisionArea(x, y, width, height);
                }
            }
        }
    }
}









TileInfoReader::TileInfoReader(TileMap* tileMap) : m_tileMap(tileMap)
{
	
}

TileInfoReader::TileInfo TileInfoReader::GetTileInfo(int x, int y, int layerIndex)
{
    if (!m_tileMap || x < 0 || x >= m_tileMap->GetWidth() || y < 0 || y >= m_tileMap->GetHeight()) 
        return TileInfo();

    int tileId = 0;
    if (layerIndex >= 0 && layerIndex < m_tileMap->m_layers.size()) 
    {
        int index = y * m_tileMap->GetWidth() + x;
        if (index < m_tileMap->m_layers[layerIndex].tileIds.size()) 
            tileId = m_tileMap->m_layers[layerIndex].tileIds[index];
    }

    if (tileId == 0) 
        return TileInfo();

    sf::Sprite* sprite = m_tileMap->CreateSpriteFromGid(tileId);
    if (!sprite) 
        return TileInfo();

    sf::IntRect sfRect = sprite->getTextureRect();

    Rect<int> textureRect(
        Vec2i(sfRect.position.x, sfRect.position.y),
        Vec2i(sfRect.size.x, sfRect.size.y));

    Vec2f scale(1.0f, 1.0f);
    if (tileId & TileMap::FLIPPED_HORIZONTALLY_FLAG)
        scale.x = -1.0f;
    if (tileId & TileMap::FLIPPED_VERTICALLY_FLAG) 
        scale.y = -1.0f;

    Vec2f position(x * m_tileMap->GetTileWidth(), y * m_tileMap->GetTileHeight());

    TileInfo info(
        position,
        Vec2f(m_tileMap->GetTileWidth(), m_tileMap->GetTileHeight()),
        textureRect,
        scale,
        m_tileMap->GetTrueGID(tileId));

    delete sprite;
    return info;
}

TileInfoReader::CollisionTileInfo TileInfoReader::GetCollisionTileInfo(int x, int y)
{
    TileInfo info = GetTileInfo(x, y);

    if (info.tileId == 0 || !m_tileMap->IsCollidable(x, y)) 
        return CollisionTileInfo(info, AABB{});

    AABB box(
        info.position,
        Vec2f(info.position.x + info.size.x, info.position.y + info.size.y));

    for (const auto& layer : m_tileMap->m_layers) 
    {
        int index = y * m_tileMap->GetWidth() + x;
        if (index >= static_cast<int>(layer.tileIds.size())) 
            continue;

        int tileId = layer.tileIds[index];
        int trueGid = m_tileMap->GetTrueGID(tileId);

        auto it = m_tileMap->m_tileCollisionData.find(trueGid);
        if (it != m_tileMap->m_tileCollisionData.end()) 
        {
            const CollisionRect& rect = it->second;
            box = AABB(
                Vec2f(info.position.x + rect.x, info.position.y + rect.y),
                Vec2f(info.position.x + rect.x + rect.width, info.position.y + rect.y + rect.height));
            break;
        }
    }

    return CollisionTileInfo(info, box);
}


void TileInfoReader::Load(Root<Entity, Game>& m_root)
{
    if (!m_tileMap)
        throw std::runtime_error("No TileMap");

    int width = m_tileMap->GetWidth();
    int height = m_tileMap->GetHeight();


   for (size_t layerIndex = 0; layerIndex < m_tileMap->m_layers.size(); ++layerIndex)
    {
        const TileMap::Layer& layer = m_tileMap->m_layers[layerIndex];

        if (!layer.visible)
            continue;

        for (int y = 0; y < height; ++y)
        {
            for (int x = 0; x < width; ++x)
            {
                int index = y * width + x;
                if (index >= static_cast<int>(layer.tileIds.size()))
                    continue;

                int tileId = layer.tileIds[index];
                if (tileId == 0)
                    continue;

                TileInfo tileInfo = GetTileInfo(x, y, layerIndex);

                if (m_tileMap->IsCollidable(x, y))
                {
                    CollisionTileInfo colInfo = GetCollisionTileInfo(x, y);
                    Vec2f position = Vec2f(colInfo.position.x, colInfo.position.y);
                    Vec2f size = Vec2f(colInfo.size.x, colInfo.size.y);
                    sf::Texture* texture = m_tileMap->GetTextureForGid(colInfo.tileId);
                    AABB boundingBox = colInfo.collisionBox;
                    Rect<int> rect = colInfo.textureRect;
                    Vec2f scale = Vec2f(colInfo.scale.x, colInfo.scale.y);
                    new TileCollide(&m_root, position, size, boundingBox, *texture, rect, scale);
                }
                else
                {
                    Vec2f position = Vec2f(tileInfo.position.x, tileInfo.position.y);
                    Vec2f size = Vec2f(tileInfo.size.x, tileInfo.size.y);
                    sf::Texture* tileTexture = m_tileMap->GetTextureForGid(tileInfo.tileId);
                    Rect<int> rect = tileInfo.textureRect;
                    Vec2f scale = Vec2f(tileInfo.scale.x, tileInfo.scale.y);
                    new Tile(&m_root, position, size, *tileTexture, rect, scale);
                }
            }
        }
    }

}