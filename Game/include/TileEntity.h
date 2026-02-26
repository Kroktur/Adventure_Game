#pragma once
#include "Entity.h"
#include "Composite.h"
class Tile : public ILeaf<Entity>
{
public:
	DECLARE_ENTITY()
	Tile(IComposite<Entity>* owner,const Vec2f& pos,const Vec2f& size, sf::Texture& texture, const Rect<int>& textrect,const Vec2f& scale);
	void Update(const float& deltatime) override;
	void ProcessInput(const sf::Event& event) override;
	void Render() override;
private:
	Vec2f m_realPosition;
	Vec2f m_scale;
};

class TileCollide : public ILeaf<Entity>
{
public:
	DECLARE_ENTITY()
	TileCollide(IComposite<Entity>* owner, const Vec2f& pos, const Vec2f& size,const AABB& collision,sf::Texture& texture, const Rect<int>& textrect, const Vec2f& scale);
	void Update(const float& deltatime) override;
	void ProcessInput(const sf::Event& event) override;
	void Render() override;
	IShape* GetBoundingBox() override;
	IShape* GetBoundingBox() const override;
private:
	Vec2f m_realPosition;
	Vec2f m_scale;
	AABB m_box;
	std::unique_ptr<Rectangle> m_shapeCollide;
};