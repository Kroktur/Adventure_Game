#pragma once
#include <map>
#include <string>
#include <Component.h>
#include <stdexcept>
#include <memory>
#include <SFML/Graphics/Sprite.hpp>
#include "Animation.h"
#include "MyMath.h"
#include "Physics.h"
#include "SceneBase.h"
#include "Shape.h"


class SceneBase;
class IShape;

namespace sf
{
	class Shape;
	class Event;
}
#define DECLARE_ENTITY()\
std::string GetEntityType() const override;\
static std::string className();

#define DEFINE_ENTITY(ClassName)\
std::string ClassName::GetEntityType() const{ return className();}\
std::string ClassName::className(){return #ClassName;}

class Entity
{
public:
	Entity() :
	m_shape(nullptr)
	,m_lastPosition(Vec2f(0,0))
	, m_spriteSheet(std::make_unique<SpriteManager<sf::Texture>>())
	,m_sprite(nullptr)
	, m_needDestroy(false)
	,m_physics(std::make_unique<FrictionPhysics>())
	{}

	virtual ~Entity() = default;
	virtual void ProcessInput(const sf::Event& event) {}
	virtual void Update(const float& deltatime){}
	virtual void Render() {}
	virtual std::string GetEntityType() const { return ""; }

	void Move(const Vec2f possitiondiff);
	void SetEntityPosition(const Vec2f& position);
	void DestroyEntity();
	bool NeedDestroy() const;
	bool HasMove() const;

	Vec2f GetEntityLastPosition();
	Vec2f GetEntityLastPosition() const;

	IShape* GetShape();
	IShape* GetShape() const;

	SpriteManager<sf::Texture>* GetSpriteSheet();
	SpriteManager<sf::Texture>* GetSpriteSheet() const;

	FrictionPhysics* GetPhysics();
	FrictionPhysics* GetPhysics() const;

	virtual IShape* GetBoundingBox();
	virtual IShape* GetBoundingBox() const;

	void SetSpriteSheet(sf::Texture& SpriteSheet, const Vec2u& spriteSheetSize, const Vec2u& deadZoneSize, const Vec2u& numberOfFrame);
	void UpdateSFMLSprite(const Vec2f& scale = Vec2f{1,1});

	sf::Sprite* GetSprite();
	sf::Sprite* GetSprite() const;

protected:
	std::unique_ptr<IShape> m_shape;
	Vec2f m_lastPosition;
	std::unique_ptr <SpriteManager<sf::Texture>> m_spriteSheet;
	std::unique_ptr<sf::Sprite> m_sprite;
	std::unique_ptr<FrictionPhysics> m_physics;
private:
	bool m_needDestroy;
};

