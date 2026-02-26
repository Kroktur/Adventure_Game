#include "TileMap.h"
#include <iostream>

#include "Collision.h"
#include "Draw.h"

TileMap::TileMap(int width, int height, int tileWidth, int tileHeight)
    : m_width(width), m_height(height), m_tileWidth(tileWidth), m_tileHeight(tileHeight)
{
    m_collisionMap.resize(width * height, false);
}

TileMap::~TileMap()
{
    for (auto& obj : m_objects) 
    {
        delete obj.animationSprite;
    }

    for (auto& animObj : m_animatedObjects) 
    {
        delete animObj.animation;
        delete animObj.spriteManager;
    }
}

void TileMap::AddLayer(const std::vector<int>& tileIds, const std::string& name, bool visible)
{
    Layer layer;
    layer.name = name;
    layer.tileIds = tileIds;
    layer.visible = visible;

    m_layers.push_back(layer);

    if (name.find("collision") != std::string::npos ||
        name == "main_walls" ||
        name == "corner_walls" ||
        name == "ground_barrier")
    {
        for (size_t i = 0; i < tileIds.size() && i < m_collisionMap.size(); ++i)
        {
            if (tileIds[i] != 0)
            {
                int x = i % m_width;
                int y = i / m_width;
                SetTileCollision(x, y, true);
            }
        }
    }
}

void TileMap::AddTileset(int firstGid, sf::Texture* texture, int tileWidth, int tileHeight)
{
    Tileset tileset;
    tileset.firstGid = firstGid;
    tileset.texture = texture;
    tileset.tileWidth = tileWidth;
    tileset.tileHeight = tileHeight;

    m_tilesets.push_back(tileset);
}

void TileMap::AddObject(int gid, float x, float y, float width, float height, const std::string& layerName, bool behind)
{
    MapObject obj;

    obj.flipDiagonal = (gid & FLIPPED_DIAGONALLY_FLAG) != 0;
    obj.flipY = (gid & FLIPPED_VERTICALLY_FLAG) != 0;
    obj.flipX = (gid & FLIPPED_HORIZONTALLY_FLAG) != 0;

    obj.gid = GetTrueGID(gid);
    obj.position = Vec2f(x, y - height);
    obj.size = Vec2f(width, height);
    obj.layerName = layerName;
    obj.behind = behind;

    m_objects.push_back(obj);

    auto it = m_tileCollisionData.find(obj.gid);
    if (it != m_tileCollisionData.end()) 
    {
        CollisionRect customRect = it->second;

        float adjustX = 0;
        float adjustY = 0;
        float collisionX = x + customRect.x + adjustX;
        float collisionY = y - height + customRect.y + adjustY;

        SetCollisionArea(collisionX, collisionY, customRect.width, customRect.height);
    }
}

void TileMap::SetTileCollision(int x, int y, bool collidable)
{
    if (x >= 0 && x < m_width && y >= 0 && y < m_height)
    {
        int index = y * m_width + x;
        m_collisionMap[index] = collidable;
    }
}

sf::Sprite* TileMap::CreateSpriteFromGid(int gid)
{
    const Tileset* tileset = nullptr;

    int trueGid = GetTrueGID(gid);

    for (auto it = m_tilesets.rbegin(); it != m_tilesets.rend(); ++it)
    {
        if (trueGid >= it->firstGid)
        {
            tileset = &(*it);
            break;
        }
    }

    if (!tileset || !tileset->texture ||
        tileset->texture->getSize().x == 0 || tileset->texture->getSize().y == 0)
        return nullptr;

    int tilesPerRow = (tileset->tileWidth > 0) ?
        (tileset->texture->getSize().x / tileset->tileWidth) : 1;

    if (tilesPerRow <= 0)
        tilesPerRow = 1;

    int localId = trueGid - tileset->firstGid;

    int tileX = localId % tilesPerRow;
    int tileY = localId / tilesPerRow;

    sf::Sprite* sprite = new sf::Sprite(*tileset->texture);
    Rect rect(Vec2i(tileX * tileset->tileWidth, tileY * tileset->tileHeight),
        Vec2i(tileset->tileWidth, tileset->tileHeight));

    sf::IntRect newRect(ConvertSfml(rect.topLeftPosition), ConvertSfml(rect.size));

    sprite->setTextureRect(newRect);

    return sprite;
}

int TileMap::GetTrueGID(int gid) const
{
    return gid & ~(FLIPPED_HORIZONTALLY_FLAG | FLIPPED_VERTICALLY_FLAG | FLIPPED_DIAGONALLY_FLAG);
}

bool TileMap::GetTileCollisionData(int tileId, CollisionRect& outRect) const
{
    auto it = m_tileCollisionData.find(tileId);
    if (it != m_tileCollisionData.end()) 
    {
        outRect = it->second;
        return true;
    }

    return false;
}

sf::Texture* TileMap::GetTextureForGid(int gid)
{
    const Tileset* tileset = nullptr;
    int trueGid = GetTrueGID(gid);

    for (auto it = m_tilesets.rbegin(); it != m_tilesets.rend(); ++it) 
    {
        if (trueGid >= it->firstGid) 
        {
            tileset = &(*it);
            break;
        }
    }

    return tileset ? tileset->texture : nullptr;
}

bool TileMap::IsCollidable(int x, int y) const
{
    if (x < 0 || x >= m_width || y < 0 || y >= m_height)
        return true;

    int index = y * m_width + x;
    return m_collisionMap[index];
}

void TileMap::AddTileCollision(int gid, float x, float y, float width, float height)
{
    CollisionRect rect;
    rect.x = x;
    rect.y = y;
    rect.width = width;
    rect.height = height;

    m_tileCollisionData[gid] = rect;
}

void TileMap::SetCollisionArea(float x, float y, float width, float height)
{
    CollisionRect rect;
    rect.x = x;
    rect.y = y;
    rect.width = width;
    rect.height = height;

    m_collisionAreas.push_back(rect);

    int startTileX = static_cast<int>(x) / m_tileWidth;
    int startTileY = static_cast<int>(y) / m_tileHeight;
    int endTileX = static_cast<int>(x + width) / m_tileWidth;
    int endTileY = static_cast<int>(y + height) / m_tileHeight;

    for (int ty = startTileY; ty <= endTileY; ty++)
    {
        for (int tx = startTileX; tx <= endTileX; tx++)
        {
            if (tx >= 0 && tx < m_width && ty >= 0 && ty < m_height)
                SetTileCollision(tx, ty, true);
        }
    }
}

bool TileMap::CheckCollision(const AABB& boundingBox) const
{
    for (const auto& rect : m_collisionAreas)
    {
        AABB rectBox(
            Vec2f(rect.x, rect.y),
            Vec2f(rect.x + rect.width, rect.y + rect.height)
        );

        if (rectBox.IsIntersect(boundingBox))
            return true;
    }

    int startX = static_cast<int>(boundingBox.Amin.x) / m_tileWidth;
    int startY = static_cast<int>(boundingBox.Amin.y) / m_tileHeight;
    int endX = static_cast<int>(boundingBox.Amax.x) / m_tileWidth;
    int endY = static_cast<int>(boundingBox.Amax.y) / m_tileHeight;

    for (int y = startY; y <= endY; ++y)
    {
        for (int x = startX; x <= endX; ++x)
        {
            if (x < 0 || x >= m_width || y < 0 || y >= m_height)
                continue;

            if (IsCollidable(x, y))
            {
                for (const auto& layer : m_layers)
                {
                    int index = y * m_width + x;
                    if (index >= static_cast<int>(layer.tileIds.size()))
                        continue;

                    int tileId = layer.tileIds[index];
                    if (tileId == 0)
                        continue;

                    int trueGid = GetTrueGID(tileId);
                    auto it = m_tileCollisionData.find(trueGid);

                    if (it != m_tileCollisionData.end())
                    {
                        const CollisionRect& rect = it->second;
                        AABB tileBox(
                            Vec2f(x * m_tileWidth + rect.x, y * m_tileHeight + rect.y),
                            Vec2f(x * m_tileWidth + rect.x + rect.width, y * m_tileHeight + rect.y + rect.height)
                        );

                        if (tileBox.IsIntersect(boundingBox))
                            return true;
                    }
                }
            }
        }
    }

    return false;
}

void TileMap::DrawCollisionMap(sf::RenderWindow* window)
{
    sf::RectangleShape areaRect;
    areaRect.setFillColor(sf::Color(0, 0, 255, 128));

    for (const auto& area : m_collisionAreas)
    {
        areaRect.setPosition(ConvertSfml(Vec2f(area.x, area.y)));
        areaRect.setSize(ConvertSfml(Vec2f(area.width, area.height)));
        window->draw(areaRect);

         AABB boxArea(Vec2f(area.x, area.y), Vec2f(area.x + area.width, area.y + area.height));
         AABBDraw(boxArea, window, sf::Color(0, 0, 255, 128));
    }

    for (int y = 0; y < m_height; ++y)
    {
        for (int x = 0; x < m_width; ++x)
        {
            if (IsCollidable(x, y))
            {
                for (const auto& layer : m_layers)
                {
                    int index = y * m_width + x;
                    if (index < static_cast<int>(layer.tileIds.size()))
                    {
                        int tileId = layer.tileIds[index];
                        if (tileId != 0)
                        {
                            int trueGid = GetTrueGID(tileId);
                            auto it = m_tileCollisionData.find(trueGid);

                            if (it != m_tileCollisionData.end())
                            {
                                const CollisionRect& rect = it->second;
                                sf::RectangleShape customRect(ConvertSfml(Vec2f(rect.width, rect.height)));
                                customRect.setFillColor(sf::Color(0, 255, 0, 128));
                                customRect.setPosition(ConvertSfml(Vec2f(x * m_tileWidth + rect.x, y * m_tileHeight + rect.y)));
                                window->draw(customRect);

                                 AABB boxRect(
                                     Vec2f(x * m_tileWidth + rect.x, y * m_tileHeight + rect.y),
                                     Vec2f(x * m_tileWidth + rect.x + rect.width, y * m_tileHeight + rect.y + rect.height)
                                 );
                                 AABBDraw(boxRect, window, sf::Color(0, 255, 0, 128));

                                break;
                            }
                        }
                    }
                }
            }
        }
    }
}

void TileMap::DrawObject(sf::RenderWindow* window, const MapObject& obj)
{
    auto animIt = m_tileAnimations.find(obj.gid);
    int tileId = obj.gid;

    if (animIt != m_tileAnimations.end())
        tileId = animIt->second.tileIds[animIt->second.currentFrame];

    sf::Sprite* sprite = CreateSpriteFromGid(tileId);
    if (!sprite)
        return;

    Vec2f position = obj.position;

    if (obj.name == "tomb_top" || obj.layerName.find("tomb_top") != std::string::npos)
    {
        position.x -= 7;
        position.y += 29;
    }
    else if (obj.name == "flame" || obj.layerName.find("flame") != std::string::npos)
    {
        position.x -= 32;
        position.y -= 36;
    }

    sprite->setPosition(ConvertSfml(position));

    if (obj.size.x != m_tileWidth || obj.size.y != m_tileHeight)
    {
        auto scaleX = obj.size.x / static_cast<float>(m_tileWidth);
        auto scaleY = obj.size.y / static_cast<float>(m_tileHeight);
        sprite->setScale(ConvertSfml(Vec2f(scaleX, scaleY)));
    }

    if (obj.flipX)
    {
        sprite->setScale(ConvertSfml(Vec2f(-sprite->getScale().x, sprite->getScale().y)));
        sprite->setPosition(ConvertSfml(Vec2f(position.x + obj.size.x, position.y)));
    }

    if (obj.flipY)
    {
        sprite->setScale(ConvertSfml(Vec2f(sprite->getScale().x, -sprite->getScale().y)));
        sprite->setPosition(ConvertSfml(Vec2f(position.x, position.y + obj.size.y)));
    }

    if (obj.flipDiagonal && !obj.flipX && !obj.flipY)
    {
        sprite->setScale(ConvertSfml(Vec2f(-sprite->getScale().x, -sprite->getScale().y)));
        sprite->setPosition(ConvertSfml(Vec2f(position.x + obj.size.x, position.y + obj.size.y)));
    }

    for (const auto& obj : m_objects) 
    {
        if (obj.animationSprite) 
            window->draw(*obj.animationSprite);
    }

    window->draw(*sprite);
    delete sprite;
}

void TileMap::DrawBehindObjects(sf::RenderWindow* window)
{
    for (const auto& obj : m_objects)
    {
        if (obj.behind)
            DrawObject(window, obj);
    }
}

void TileMap::DrawFrontObjects(sf::RenderWindow* window)
{
    for (const auto& obj : m_objects)
    {
        if (!obj.behind)
            DrawObject(window, obj);
    }
}

void TileMap::DrawLayers(sf::RenderWindow* window)
{
    for (const auto& layer : m_layers)
    {
        if (!layer.visible)
            continue;

        for (int y = 0; y < m_height; ++y)
        {
            for (int x = 0; x < m_width; ++x)
            {
                int index = y * m_width + x;
                if (index >= static_cast<int>(layer.tileIds.size()))
                    continue;

                int tileId = layer.tileIds[index];
                if (tileId == 0)
                    continue;

                auto animIt = m_tileAnimations.find(tileId);
                if (animIt != m_tileAnimations.end())
                {
                    tileId = animIt->second.tileIds[animIt->second.currentFrame];
                }

                sf::Sprite* sprite = CreateSpriteFromGid(tileId);
                if (!sprite) continue;

                sprite->setPosition(ConvertSfml(Vec2f(x * m_tileWidth, y * m_tileHeight)));

                window->draw(*sprite);

                delete sprite;
            }
        }
    }
}