#include "Entity.h"

void Entity::Move(const Vec2f possitiondiff)
{
	m_lastPosition = m_shape->GetPosition();
	m_shape->Move(possitiondiff);
}

void Entity::SetEntityPosition(const Vec2f& position)
{
	m_lastPosition = m_shape->GetPosition();
	m_shape->SetPosition(position);
}

void Entity::DestroyEntity()
{
	m_needDestroy = true;
}

bool Entity::NeedDestroy() const
{
	return m_needDestroy;
}

bool Entity::HasMove() const
{
	return m_lastPosition == m_shape->GetPosition();
}

Vec2f Entity::GetEntityLastPosition()
{
	return m_lastPosition;
}

Vec2f Entity::GetEntityLastPosition() const
{
	return m_lastPosition;
}

IShape* Entity::GetShape()
{
	return m_shape.get();
}

IShape* Entity::GetShape() const
{
	return m_shape.get();
}

SpriteManager<sf::Texture>* Entity::GetSpriteSheet()
{
	return m_spriteSheet.get();
}

SpriteManager<sf::Texture>* Entity::GetSpriteSheet() const
{
	return m_spriteSheet.get();
}

FrictionPhysics* Entity::GetPhysics()
{
	return m_physics.get();
}

FrictionPhysics* Entity::GetPhysics() const
{
	return m_physics.get();
}

IShape* Entity::GetBoundingBox()
{
	return m_shape.get();
}

IShape* Entity::GetBoundingBox() const
{
	return m_shape.get();
}

void Entity::SetSpriteSheet(sf::Texture& SpriteSheet, const Vec2u& spriteSheetSize, const Vec2u& deadZoneSize,
                            const Vec2u& numberOfFrame)
{
	m_spriteSheet->Reset(SpriteSheet, spriteSheetSize, deadZoneSize, numberOfFrame);
}

void Entity::UpdateSFMLSprite(const Vec2f& scale)
{
	if (!m_sprite || !m_shape)
		return;

	m_sprite->setOrigin(ConvertSfml(m_shape->GetOrigin()));
	m_sprite->setPosition(ConvertSfml(m_shape->GetPosition()));
	m_sprite->setRotation(ConvertAngleSfml(m_shape->GetRotation()));
	m_sprite->setScale(ConvertSfml(scale));
}

sf::Sprite* Entity::GetSprite()
{
	return m_sprite.get();
}

sf::Sprite* Entity::GetSprite() const
{
	return m_sprite.get();
}
