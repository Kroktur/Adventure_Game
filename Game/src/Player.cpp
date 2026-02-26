#include "Player.h"

#include <iostream>

#include "Cache.h"
#include "Camera.h"
#include "Draw.h"
#include "Game.h"
#include "Physics.h"
#include "Shape.h"
DEFINE_ENTITY(Player)
#include "State.h"
#include "StateMachine.h"
#include "Composite.h"



Player::Player(IComposite<Entity>* owner) :IComposite(owner)
{
	m_physics->SetAcceleration(5000);
	m_physics->SetDeceleration(5000);
	m_physics->SetMaxVelocity(200);
	m_shape = std::make_unique<Rectangle>(Vec2f(48,48));
	SetEntityPosition(Vec2f(1000, 800));
	m_sprite = std::make_unique<sf::Sprite>(GetRoot<Game>()->GetScene()->GeTextureCash()->GetTexture(""));
	m_spriteSheet->Reset(GetRoot<Game>()->GetScene()->GeTextureCash()->GetTexture("SpriteSheet_Nova.png"), Vec2u(528, 624), Vec2u(0, 0), Vec2u(11, 13));
	m_stateMachine = std::make_unique<StateMachine<Player>>(new IdlePlayer{ this,1,10 }, 5);
}

void Player::Update(const float& deltatime)
{
	m_stateMachine->GetCurrentState()->Physics(deltatime);
	m_stateMachine->GetCurrentState()->Update(deltatime);
	m_stateMachine->handle();
	Vec2f Vec2 = { static_cast<Rectangle*>(m_shape.get())->GetSize().x / 48,static_cast<Rectangle*>(m_shape.get())->GetSize().y / 48 };
	UpdateSFMLSprite(Vec2);
}

void Player::ProcessInput(const sf::Event& event)
{
	m_stateMachine->GetCurrentState()->ProcessInput(event);
}

void Player::Render()
{
	DrawLines(GetRoot<Game>()->GetScene()->GetCamera()->GetWindow(), m_shape->GetPoints());
	GetRoot<Game>()->GetScene()->GetCamera()->GetWindow()->draw(*m_sprite);
}

SpriteManager<sf::Texture>* Player::GetSpriteManager() const
{
	return m_spriteSheet.get();
}

SpriteManager<sf::Texture>* Player::GetSpriteManager()
{
	return m_spriteSheet.get();
}

IdlePlayer::IdlePlayer(Player* player, const unsigned int& start, const unsigned int& end):IState<Player>(player),m_isKeyPressed(false),m_direction({0,0}), m_isDirection{false,false,false,false }
{
	m_animate = std::make_unique< AnimSprite<sf::Texture>>(m_owner->GetSpriteSheet(), Timer(0.1), start, end);
	m_animate->InitSprite<Player>(m_owner, [&](Player* p, sf::Texture& text, const Rect<int>& rect)
		{
			p->GetSprite()->setTexture(text);
			p->GetSprite()->setTextureRect(ConvertSfmlRect(rect));
		});
}

void IdlePlayer::Update(const float& deltatime)
{
	m_owner->SetEntityPosition(m_owner->GetPhysics()->ApplyPhysics(m_owner->GetShape()->GetPosition(), deltatime));
	m_animate->UpdateSprite <Player>(m_owner, deltatime, [&](Player* p, const Rect<int>& rect)
		{
			p->GetSprite()->setTextureRect(ConvertSfmlRect(rect));
		});
}

void IdlePlayer::ProcessInput(const sf::Event& event)
{
	m_direction = Vec2f{ 0,0 };
	if (IsKeyPressed(sf::Keyboard::Key::Z))
	{
		SetState(new MovingUpState(m_owner));
	}
	if (IsKeyPressed(sf::Keyboard::Key::S))
	{
		SetState(new MovingDawnState(m_owner));
	}
	if (IsKeyPressed(sf::Keyboard::Key::Q))
	{
		SetState(new MovingLeftState(m_owner));
	}
	if (IsKeyPressed(sf::Keyboard::Key::D))
	{
		SetState(new MovingRightState(m_owner));
	}
}

void IdlePlayer::Physics(const float& deltatime)
{
	m_owner->GetPhysics()->UpdatePhysics(m_direction, deltatime);
}

MovingLeftState::MovingLeftState(Player* player) :IState(player), m_direction({-1,0})
{
	m_animate = std::make_unique< AnimSprite<sf::Texture>>(m_owner->GetSpriteSheet(), Timer(0.1), 23, 31);
	m_animate->InitSprite<Player>(m_owner, [&](Player* p, sf::Texture& text, const Rect<int>& rect)
	{
			p->GetSprite()->setTexture(text);
			p->GetSprite()->setTextureRect(ConvertSfmlRect(rect));
	});
}

void MovingLeftState::Update(const float& deltatime)
{
	m_owner->SetEntityPosition(m_owner->GetPhysics()->ApplyPhysics(m_owner->GetShape()->GetPosition(), deltatime));
	m_animate->UpdateSprite <Player>(m_owner, deltatime,[&](Player* p,const Rect<int>& rect)
	{
			p->GetSprite()->setTextureRect(ConvertSfmlRect(rect));
	});
}

void MovingLeftState::ProcessInput(const sf::Event& event)
{
	m_direction = {-1, 0};
	if (!IsOneKeyPressed({ sf::Keyboard::Key::Z ,sf::Keyboard::Key::Q ,sf::Keyboard::Key::S ,sf::Keyboard::Key::D }))
	{
			SetState(new IdlePlayer(m_owner,23,31));
	}
	if (IsKeyPressed(sf::Keyboard::Key::Z) && !IsKeyPressed(sf::Keyboard::Key::Q))
	{
		SetState(new MovingUpState(m_owner));
	}
	if (IsKeyPressed(sf::Keyboard::Key::S) && !IsKeyPressed(sf::Keyboard::Key::Q))
	{
		SetState(new MovingDawnState(m_owner));
	}
	if (IsKeyPressed(sf::Keyboard::Key::S) && !IsKeyPressed(sf::Keyboard::Key::Q))
	{
		SetState(new MovingRightState(m_owner));
	}

	if (IsAllKeyPressed({ sf::Keyboard::Key::Q,sf::Keyboard::Key::Z }))
	{
		m_direction.y = -1;
	}

	if (IsAllKeyPressed({ sf::Keyboard::Key::Q,sf::Keyboard::Key::S }))
	{
		m_direction.y = 1;
	}
}

void MovingLeftState::Physics(const float& deltatime)
{
	m_owner->GetPhysics()->UpdatePhysics(m_direction, deltatime);
}

 MovingRightState::MovingRightState(Player* player) :IState(player), m_direction({1,0})
{
	 m_animate = std::make_unique< AnimSprite<sf::Texture>>(m_owner->GetSpriteSheet(), Timer(0.1), 12, 20);
	 m_animate->InitSprite<Player>(m_owner, [&](Player* p, sf::Texture& text, const Rect<int>& rect)
		 {
			 p->GetSprite()->setTexture(text);
			 p->GetSprite()->setTextureRect(ConvertSfmlRect(rect));
		 });
}
 void MovingRightState::ProcessInput(const sf::Event& event)
 {
	
	 m_direction = { 1, 0 };
	 if (!IsOneKeyPressed({ sf::Keyboard::Key::Z ,sf::Keyboard::Key::Q ,sf::Keyboard::Key::S ,sf::Keyboard::Key::D }))
	 {
		 SetState(new IdlePlayer(m_owner,12,20));
	 }
	 if (IsKeyPressed(sf::Keyboard::Key::Z) && !IsKeyPressed(sf::Keyboard::Key::D))
	 {
		 SetState(new MovingUpState(m_owner));
	 }
	 if (IsKeyPressed(sf::Keyboard::Key::S) && !IsKeyPressed(sf::Keyboard::Key::D))
	 {
		 SetState(new MovingDawnState(m_owner));
	 }
	 if (IsKeyPressed(sf::Keyboard::Key::Q) && !IsKeyPressed(sf::Keyboard::Key::D))
	 {
		 SetState(new MovingLeftState(m_owner));
	 }
	 if (IsAllKeyPressed({ sf::Keyboard::Key::D,sf::Keyboard::Key::Z }))
	 {
		 m_direction.y = -1;
	 }

	 if (IsAllKeyPressed({ sf::Keyboard::Key::D,sf::Keyboard::Key::S }))
	 {
		 m_direction.y = 1;
	 }
 }
 void MovingRightState::Update(const float& deltatime)
 {
	 m_owner->SetEntityPosition(m_owner->GetPhysics()->ApplyPhysics(m_owner->GetShape()->GetPosition(), deltatime));
	 m_animate->UpdateSprite <Player>(m_owner, deltatime, [&](Player* p, const Rect<int>& rect)
		 {
			 p->GetSprite()->setTextureRect(ConvertSfmlRect(rect));
		 });
 }

 void MovingRightState::Physics(const float& deltatime)
 {
	 m_owner->GetPhysics()->UpdatePhysics(m_direction, deltatime);
 }
 MovingUpState::MovingUpState(Player* player) :IState(player), m_direction({0,-1})
 {
	 m_animate = std::make_unique< AnimSprite<sf::Texture>>(m_owner->GetSpriteSheet(), Timer(0.1), 34, 41);
	 m_animate->InitSprite<Player>(m_owner, [&](Player* p, sf::Texture& text, const Rect<int>& rect)
		 {
			 p->GetSprite()->setTexture(text);
			 p->GetSprite()->setTextureRect(ConvertSfmlRect(rect));
		 });
 }
 void MovingUpState::ProcessInput(const sf::Event& event)
 {
	 m_direction = { 0, -1 };
	 if (!IsOneKeyPressed({ sf::Keyboard::Key::Z ,sf::Keyboard::Key::Q ,sf::Keyboard::Key::S ,sf::Keyboard::Key::D }))
	 {
		 SetState(new IdlePlayer(m_owner,34,41));
	 }
	 if (IsKeyPressed(sf::Keyboard::Key::Q) && !IsKeyPressed(sf::Keyboard::Key::Z))
	 {
		 SetState(new MovingLeftState(m_owner));
	 }
	 if (IsKeyPressed(sf::Keyboard::Key::S) && !IsKeyPressed(sf::Keyboard::Key::Z))
	 {
		 SetState(new MovingDawnState(m_owner));
	 }
	 if (IsKeyPressed(sf::Keyboard::Key::D) && !IsKeyPressed(sf::Keyboard::Key::Z))
	 {
		 SetState(new MovingRightState(m_owner));
	 }
	 if (IsAllKeyPressed({ sf::Keyboard::Key::Z,sf::Keyboard::Key::Q }))
	 {
		 m_direction.x = -1;
	 }

	 if (IsAllKeyPressed({ sf::Keyboard::Key::Z,sf::Keyboard::Key::D }))
	 {
		 m_direction.x = 1;
	 }
 }
 void MovingUpState::Update(const float& deltatime)
 {
	 m_owner->SetEntityPosition(m_owner->GetPhysics()->ApplyPhysics(m_owner->GetShape()->GetPosition(), deltatime));
	 m_animate->UpdateSprite <Player>(m_owner, deltatime, [&](Player* p, const Rect<int>& rect)
		 {
			 p->GetSprite()->setTextureRect(ConvertSfmlRect(rect));
		 });
 }

 void MovingUpState::Physics(const float& deltatime)
 {
	 m_owner->GetPhysics()->UpdatePhysics(m_direction, deltatime);
 }

 MovingDawnState::MovingDawnState(Player* player) :IState(player), m_direction({0,1})
 {
	 m_animate = std::make_unique< AnimSprite<sf::Texture>>(m_owner->GetSpriteSheet(), Timer(0.1), 1, 10);
	 m_animate->InitSprite<Player>(m_owner, [&](Player* p, sf::Texture& text, const Rect<int>& rect)
		 {
			 p->GetSprite()->setTexture(text);
			 p->GetSprite()->setTextureRect(ConvertSfmlRect(rect));
		 });
 }
 void MovingDawnState::ProcessInput(const sf::Event& event)
 {
	 m_direction = { 0, 1 };
	 if (!IsOneKeyPressed({ sf::Keyboard::Key::Z ,sf::Keyboard::Key::Q ,sf::Keyboard::Key::S ,sf::Keyboard::Key::D }))
	 {
		 SetState(new IdlePlayer(m_owner,1,10));
	 }
	 if (IsKeyPressed(sf::Keyboard::Key::Q) && !IsKeyPressed(sf::Keyboard::Key::S))
	 {
		 SetState(new MovingLeftState(m_owner));
	 }
	 if (IsKeyPressed(sf::Keyboard::Key::Z) && !IsKeyPressed(sf::Keyboard::Key::S))
	 {
		 SetState(new MovingUpState(m_owner));
	 }
	 if (IsKeyPressed(sf::Keyboard::Key::D) && !IsKeyPressed(sf::Keyboard::Key::S))
	 {
		 SetState(new MovingRightState(m_owner));
	 }
	 if (IsAllKeyPressed({ sf::Keyboard::Key::S,sf::Keyboard::Key::Q }))
	 {
		 m_direction.x = -1;
	 }

	 if (IsAllKeyPressed({ sf::Keyboard::Key::S,sf::Keyboard::Key::D }))
	 {
		 m_direction.x = 1;
	 }
 }
 void MovingDawnState::Update(const float& deltatime)
 {
	 m_owner->SetEntityPosition(m_owner->GetPhysics()->ApplyPhysics(m_owner->GetShape()->GetPosition(), deltatime));
	 m_animate->UpdateSprite <Player>(m_owner, deltatime, [&](Player* p, const Rect<int>& rect)
		 {
			 p->GetSprite()->setTextureRect(ConvertSfmlRect(rect));
		 });
 }

 void MovingDawnState::Physics(const float& deltatime)
 {
	 m_owner->GetPhysics()->UpdatePhysics(m_direction, deltatime);
 }