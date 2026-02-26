#pragma once
#include "Entity.h"
#include "Animation.h"
#include <SFML/Graphics.hpp>

class MapObjectEntity : public Entity
{
public:
    MapObjectEntity(const Vec2f& position, const Vec2f& size, sf::Texture* texture = nullptr);
    virtual ~MapObjectEntity() = default;

    void ProcessInput(const sf::Event& event) override;
    void Update(const float& deltatime) override;
    void Render() override;

    void SetTexture(sf::Texture* texture, const sf::IntRect& textureRect);
    void SetFlipped(bool flipX, bool flipY, bool flipDiagonal);
    void UpdateSpriteFromAnimation();

    virtual std::string GetObjectType() const { return "MapObject"; }

    DECLARE_ENTITY()

protected:
    bool m_flipX;
    bool m_flipY;
    bool m_flipDiagonal;
    std::unique_ptr<AnimSprite<sf::Texture>> m_animation;
};