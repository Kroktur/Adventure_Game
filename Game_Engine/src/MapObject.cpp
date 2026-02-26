#include "MapObject.h"
#include "Entity.h"

MapObjectEntity::MapObjectEntity(const Vec2f& position, const Vec2f& size, sf::Texture* texture)
{
    m_shape = std::make_unique<Rectangle>(size);
    m_shape->SetPosition(position);

    m_sprite = std::make_unique<sf::Sprite>(*texture);
    if (texture)
        m_sprite->setTexture(*texture);

    m_flipX = false;
    m_flipY = false;
    m_flipDiagonal = false;

    UpdateSFMLSprite();
}

void MapObjectEntity::ProcessInput(const sf::Event& event)
{
}

void MapObjectEntity::Update(const float& deltatime)
{
    if (m_animation && m_spriteSheet && m_sprite) 
    {
        m_animation->UpdateSprite<sf::Sprite>(m_sprite.get(), deltatime,
            [this](sf::Sprite* sprite, const Rect<int>& frame) 
            {
                sprite->setTextureRect(ConvertSfmlRect(frame));
            });
    }

    UpdateSFMLSprite();
}

void MapObjectEntity::Render()
{
}

void MapObjectEntity::SetTexture(sf::Texture* texture, const sf::IntRect& textureRect)
{
    if (texture && m_sprite) 
    {
        m_sprite->setTexture(*texture);
        m_sprite->setTextureRect(textureRect);
    }
}

void MapObjectEntity::SetFlipped(bool flipX, bool flipY, bool flipDiagonal)
{
    m_flipX = flipX;
    m_flipY = flipY;
    m_flipDiagonal = flipDiagonal;

    Vec2f scale(1.0f, 1.0f);
    if (m_flipX) scale.x = -1.0f;
    if (m_flipY) scale.y = -1.0f;

    if (m_sprite) 
    {
        m_sprite->setScale(ConvertSfml(scale));

        if (m_flipX || m_flipY) {
            Vec2f size = static_cast<Rectangle*>(m_shape.get())->GetSize();
            Vec2f offset(0, 0);
            if (m_flipX) offset.x = size.x;
            if (m_flipY) offset.y = size.y;

            m_sprite->setPosition(ConvertSfml(m_shape->GetPosition() + offset));
        }
    }
}

void MapObjectEntity::UpdateSpriteFromAnimation()
{
    if (m_animation && m_sprite) 
    {
        m_animation->InitSprite<sf::Sprite>(m_sprite.get(),
            [](sf::Sprite* sprite, sf::Texture& texture, const Rect<int>& frame) 
            {
                sprite->setTexture(texture);
                sprite->setTextureRect(ConvertSfmlRect(frame));
            });
    }
}

DEFINE_ENTITY(MapObjectEntity)