#include "Collision.h"
#include "Physics.h"

FrictionPhysics::FrictionPhysics() :m_maxVelocity(0), m_acceleration(0),m_deceleration(0),m_velocity({0,0})
{
    
}

void FrictionPhysics::UpdatePhysics(const Vec2f& direction, const float& deltaTime)
{
	if (!IsValueClamp(-1.f, 1.f, direction.x) || !IsValueClamp(-1.f, 1.f, direction.y))
		throw std::runtime_error("direction must be betwen -1 and 1 ");
	bool m_isMoving;
	Vec2f normalizedDirection;
	float length = GetEuclidianNorm(direction);
	if (length > 0.001f) {
		normalizedDirection = direction / length;
		m_isMoving = true;
	}
	else {
		normalizedDirection = Vec2f(0.f, 0.f);
		m_isMoving = false;
	}
	float speed = GetEuclidianNorm(m_velocity);
	if (m_isMoving) {
		m_velocity += normalizedDirection * m_acceleration * deltaTime;
	}
	else {
		if (speed > 0) {
			Vec2f velocityDirection = m_velocity / speed;
			float decelAmount = m_deceleration * deltaTime;

			if (speed <= decelAmount) {
				m_velocity = Vec2f(0.f, 0.f);
			}
			else {
				m_velocity -= velocityDirection * decelAmount;
			}
		}
	}
	if (speed > m_maxVelocity) {
		m_velocity = (m_velocity / speed) * m_maxVelocity;
	}

}

void FrictionPhysics::StraightUpdatePhysics(const Angle& viewangle, const float& deltaTime)
{
	float angleRad = viewangle.AsRadians();
	Vec2f direction = Vec2f(std::cos(angleRad), std::sin(angleRad));
	UpdatePhysics(direction, deltaTime);
}

Vec2f FrictionPhysics::ApplyPhysics(const Vec2f& actualPos, const float& deltaTime)
{
	return actualPos + m_velocity* deltaTime;
}


void FrictionPhysics::SetAcceleration(const float& acceleration)
{
    m_acceleration = acceleration;
}

void FrictionPhysics::SetDeceleration(const float& deceleration)
{
    m_deceleration = deceleration;
}

void FrictionPhysics::SetMaxVelocity(const float& maxVelocity)
{
    m_maxVelocity = maxVelocity;
}

void FrictionPhysics::SetVelocity(const Vec2f& velocity)
{
    m_velocity = velocity;
}

float FrictionPhysics::GetAcceleration()
{
    return m_acceleration;
}

const float FrictionPhysics::GetAcceleration() const
{
    return m_acceleration;
}

float FrictionPhysics::GetDeceleration()
{
    return m_deceleration;
}

const float FrictionPhysics::GetDeceleration() const
{
    return m_deceleration;
}

float FrictionPhysics::GetMaxVelocity()
{
    return m_maxVelocity;
}

const float FrictionPhysics::GetMaxVelocity() const
{
    return m_maxVelocity;
}

Vec2f FrictionPhysics::GetVelocity()
{
    return m_velocity;
}

const Vec2f FrictionPhysics::GetVelocity() const
{
    return  m_velocity;
}

