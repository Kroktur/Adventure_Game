#pragma once
#include "Entity.h"
#include "Shape.h"
#include "StateMachine.h"
#include "State.h"
class FrictionPhysics;
#include "Composite.h"

enum DirectionPos
{
	Left = 0
	, Right =1 
	, Up = 2
	, Down = 3
};

class Player : public IComposite<Entity>
{
public:
	DECLARE_ENTITY()
	Player(IComposite* owner);
	void Update(const float& deltatime) override;
	void ProcessInput(const sf::Event& event) override;
	void Render() override;

	SpriteManager<sf::Texture>* GetSpriteManager() const;
	SpriteManager<sf::Texture>* GetSpriteManager() ;
private:
	std::unique_ptr<StateMachine<Player>> m_stateMachine;
};

class IdlePlayer : public IState<Player>
{
public:
	IdlePlayer(Player* player,const unsigned int& start, const unsigned int& end);
	void Update(const float& deltatime) override;
	void ProcessInput(const sf::Event& event) override;
	void Physics(const float& deltatime) override;
	private:
		bool m_isKeyPressed;
		std::array<bool, 4> m_isDirection;
		Vec2f m_direction;
		std::unique_ptr<AnimSprite<sf::Texture>> m_animate;
};

class MovingLeftState : public  IState<Player>
{
public:
	MovingLeftState(Player* player);
	void Update(const float& deltatime) override;
	void ProcessInput(const sf::Event& event) override;
	void Physics(const float& deltatime) override;
private:
	Vec2f m_direction;
	bool m_isStillMoving;
	std::unique_ptr<AnimSprite<sf::Texture>> m_animate;
};

class MovingRightState : public  IState<Player>
{
public:
	MovingRightState(Player* player);
	void Update(const float& deltatime) override;
	void ProcessInput(const sf::Event& event) override;
	void Physics(const float& deltatime) override;
private:
	Vec2f m_direction;
	bool m_isStillMoving;
	std::unique_ptr<AnimSprite<sf::Texture>> m_animate;
};




class MovingUpState : public  IState<Player>
{
public:
	MovingUpState(Player* player);
	void Update(const float& deltatime) override;
	void ProcessInput(const sf::Event& event) override;
	void Physics(const float& deltatime) override;
private:
	Vec2f m_direction;
	bool m_isStillMoving;
	std::unique_ptr<AnimSprite<sf::Texture>> m_animate;
};


class MovingDawnState : public  IState<Player>
{
public:
	MovingDawnState(Player* player);
	void Update(const float& deltatime) override;
	void ProcessInput(const sf::Event& event) override;
	void Physics(const float& deltatime) override;
private:
	Vec2f m_direction;
	bool m_isStillMoving;
	std::unique_ptr<AnimSprite<sf::Texture>> m_animate;	
};


