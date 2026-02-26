#include "MenuObject.h"
#include "Cache.h"
#include "Camera.h"
#include "Draw.h"
#include "Menu.h"

DEFINE_ENTITY(Cursor)

Cursor::Cursor(IComposite<Entity>* owner):ILeaf(owner),m_isClicking(false)
{
	auto x = 337.f / 10.f;
	auto y = 575.f / 10.f;
	m_shape = std::make_unique<Rectangle>(Vec2f(x, y));
	SetEntityPosition(Vec2f(0, 0));
	m_sprite = std::make_unique<sf::Sprite>(GetRoot<Menu>()->GetScene()->GeTextureCash()->GetTexture("Cursor.png"));

}

void Cursor::Update(const float& deltatime)
{
	SetEntityPosition(GetMousePosition(GetRoot<Menu>()->GetScene()->GetCamera()->GetWindow()));
	auto x = static_cast<Rectangle*>(m_shape.get())->GetSize().x/ 337.f;
	auto y = static_cast<Rectangle*>(m_shape.get())->GetSize().y/ 575.f;
	Vec2f Vec2 = {x,y};
	UpdateSFMLSprite(Vec2);
}

void Cursor::ProcessInput(const sf::Event& event)
{
	m_isClicking = false;
	if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
	{
		m_isClicking = true;
	}
}

void Cursor::Render()
{
	DrawLines(GetRoot<Menu>()->GetScene()->GetCamera()->GetWindow(), m_shape->GetPoints());
	GetRoot<Menu>()->GetScene()->GetCamera()->GetWindow()->draw(*m_sprite);

}

bool Cursor::IsClicking()
{
	return m_isClicking;
}
