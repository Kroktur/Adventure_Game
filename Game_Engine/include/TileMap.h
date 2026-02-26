#pragma once
#include <vector>
#include <string>
#include <map>
#include <SFML/Graphics.hpp>
#include "Animation.h"
#include "MapObject.h"

struct AABB;

struct CollisionRect
{
    float x;
    float y;
    float width;
    float height;
};

struct MapObject
{
    int gid;
    Vec2f position;
    Vec2f size;
    std::string layerName;
    std::string name;
    bool flipX;
    bool flipY;
    bool flipDiagonal;
    bool behind = false;
    sf::Sprite* animationSprite = nullptr;
};

class TileInfoReader;

class TileMap
{
public:
    friend class TileInfoReader;

    static constexpr int FLIPPED_HORIZONTALLY_FLAG = 0x80000000;
    static constexpr int FLIPPED_VERTICALLY_FLAG = 0x40000000;
    static constexpr int FLIPPED_DIAGONALLY_FLAG = 0x20000000;

    TileMap(int width, int height, int tileWidth, int tileHeight);
    ~TileMap();

    void AddLayer(const std::vector<int>& tileIds, const std::string& name, bool visible);
    void AddTileset(int firstGid, sf::Texture* texture, int tileWidth, int tileHeight);
    void AddObject(int gid, float x, float y, float width, float height, const std::string& layerName, bool behind);

    void AddTileCollision(int gid, float x, float y, float width, float height);
    void SetTileCollision(int x, int y, bool collidable);
    void SetCollisionArea(float x, float y, float width, float height);

    bool IsCollidable(int x, int y) const;
    bool CheckCollision(const AABB& boundingBox) const;

    void DrawCollisionMap(sf::RenderWindow* window);
    void DrawBehindObjects(sf::RenderWindow* window);
    void DrawFrontObjects(sf::RenderWindow* window);
    void DrawLayers(sf::RenderWindow* window);

    int GetWidth() const { return m_width; }
    int GetHeight() const { return m_height; }
    int GetTileWidth() const { return m_tileWidth; }
    int GetTileHeight() const { return m_tileHeight; }

    sf::Texture* GetTextureForGid(int gid);
    int GetTrueGID(int gid) const;

    bool GetTileCollisionData(int tileId, CollisionRect& outRect) const;

private:
    struct Layer
    {
        std::string name;
        std::vector<int> tileIds;
        bool visible;
    };

    struct Tileset
    {
        int firstGid;
        sf::Texture* texture;
        int tileWidth;
        int tileHeight;
    };

    struct AnimatedMapObject
    {
        int objectId;
        MapObject* baseObject;
        SpriteManager<sf::Texture>* spriteManager;
        AnimSprite<sf::Texture>* animation;
        bool isActive;
    };

    struct TileAnimation
    {
        std::vector<int> tileIds;
        std::vector<int> durations;
        int currentFrame;
        float elapsedTime;
    };

    struct AnimatedTile
    {
        int globalId;
        TileAnimation animation;
    };

    int m_width;
    int m_height;
    int m_tileWidth;
    int m_tileHeight;

    std::vector<Layer> m_layers;
    std::vector<Tileset> m_tilesets;
    std::vector<MapObject> m_objects;
    std::vector<bool> m_collisionMap;
    std::vector<CollisionRect> m_collisionAreas;
    std::vector<std::unique_ptr<MapObjectEntity>> m_entities;
    std::vector<AnimatedMapObject> m_animatedObjects;

    std::map<int, CollisionRect> m_tileCollisionData;
    std::map<int, TileAnimation> m_tileAnimations;
    std::unordered_map<std::string, std::function<MapObjectEntity* (const Vec2f&, const Vec2f&, sf::Texture*)>> m_entityFactories;

    sf::Sprite* CreateSpriteFromGid(int gid);
    void DrawObject(sf::RenderWindow* window, const MapObject& obj);
};