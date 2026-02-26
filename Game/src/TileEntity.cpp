#include "TileEntity.h"

#include "Cache.h"
#include "Camera.h"
#include "Draw.h"
#include "Game.h"
DEFINE_ENTITY(Tile)

Tile::Tile(IComposite<Entity>* owner, const Vec2f& pos, const Vec2f& size, sf::Texture& texture,
	const Rect<int>& textrect,const Vec2f& scale) :ILeaf(owner),m_scale(scale)
{
	m_shape = std::make_unique<Rectangle>(Vec2f(size.x, size.y));
	m_realPosition = { pos.x,pos.y - size.y };
	SetEntityPosition(m_realPosition);
	m_sprite = std::make_unique<sf::Sprite>(texture,ConvertSfmlRect(textrect));
}
void Tile::Update(const float& deltatime)
{
	UpdateSFMLSprite(m_scale);
}

void Tile::ProcessInput(const sf::Event& event)
{
}

void Tile::Render()
{
	/*DrawLines(GetRoot<Game>()->GetScene()->GetCamera()->GetWindow(), m_shape->GetPoints());*/
	GetRoot<Game>()->GetScene()->GetCamera()->GetWindow()->draw(*m_sprite);

}


DEFINE_ENTITY(TileCollide)

TileCollide::TileCollide(IComposite<Entity>* owner, const Vec2f& pos, const Vec2f& size,const AABB& box, sf::Texture& texture,
	const Rect<int>& textrect, const Vec2f& scale) :ILeaf(owner), m_scale(scale),m_box(box)
{
	m_shape = std::make_unique<Rectangle>(Vec2f(size.x, size.y));
	m_shapeCollide = std::make_unique<Rectangle>(Vec2f(box.GetSize().x, box.GetSize().y));
	m_realPosition = { pos.x,pos.y - size.y };
	SetEntityPosition(m_realPosition);
	m_sprite = std::make_unique<sf::Sprite>(texture, ConvertSfmlRect(textrect));
}
void TileCollide::Update(const float& deltatime)
{
	UpdateSFMLSprite(m_scale);
	m_shapeCollide->SetPosition(m_box.Amin);
}

void TileCollide::ProcessInput(const sf::Event& event)
{
}

void TileCollide::Render()
{
	/*DrawLines(GetRoot<Game>()->GetScene()->GetCamera()->GetWindow(), m_shape->GetPoints());*/
	GetRoot<Game>()->GetScene()->GetCamera()->GetWindow()->draw(*m_sprite);

}

IShape* TileCollide::GetBoundingBox()
{
	return m_shapeCollide.get();
}

IShape* TileCollide::GetBoundingBox() const
{
	return m_shapeCollide.get();
}
