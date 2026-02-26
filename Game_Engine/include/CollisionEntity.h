#pragma once
#include "Entity.h"
#include "Shape.h"
#include "Composite.h"

class WallEntity : public IComposite<Entity>
{
public:
    DECLARE_ENTITY()

    WallEntity(IComposite* owner, const Vec2f& position, const Vec2f& size);
    void Update(const float& deltatime) override;
    void ProcessInput(const sf::Event& event) override;
    void Render() override;
};