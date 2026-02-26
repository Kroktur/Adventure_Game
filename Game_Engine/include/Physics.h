
#pragma once
#include "MyMath.h"
struct AABB;

class FrictionPhysics {
public:
    FrictionPhysics();
    void UpdatePhysics(const Vec2f& direction, const float& deltaTime);
    void StraightUpdatePhysics(const Angle& viewangle,const float& deltaTime);
	Vec2f ApplyPhysics(const Vec2f& actualPos,const float& deltaTime);

    void SetAcceleration(const float& acceleration);
    void SetDeceleration(const float& deceleration);
    void SetMaxVelocity(const float& maxVelocity);
    void SetVelocity(const Vec2f& velocity);

    float GetAcceleration();
    const float GetAcceleration() const;
    float GetDeceleration();
    const float GetDeceleration() const;
    float GetMaxVelocity();
    const float GetMaxVelocity() const;
    Vec2f GetVelocity();
   const Vec2f GetVelocity() const;
private:
    float m_maxVelocity;
    float m_acceleration;
    float m_deceleration;
    Vec2f m_velocity;
};


