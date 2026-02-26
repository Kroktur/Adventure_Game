#include "CollisionEntity.h"
#include "Draw.h"
#include "Game.h"

DEFINE_ENTITY(WallEntity)

WallEntity::WallEntity(IComposite* owner, const Vec2f& position, const Vec2f& size)
    : IComposite(owner)
{
    m_shape = std::make_unique<Rectangle>(size);
    SetEntityPosition(position);
}

void WallEntity::Update(const float& deltatime)
{
}

void WallEntity::ProcessInput(const sf::Event& event)
{
}

void WallEntity::Render()
{
    DrawLines(GetRoot<Game>()->GetScene()->GetCamera()->GetWindow(), m_shape->GetPoints(), sf::Color::Red);
}