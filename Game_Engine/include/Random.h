#pragma once
#include <random>

#include "Collision.h"
#include "MyMath.h"


enum class Direction;
class RandomNumber {
public:
    RandomNumber();
    ~RandomNumber() = default;
    template<typename type = int>
    type GetRandomNumber(const type& min, const type& max);

private:
    std::random_device m_rd; 
    std::mt19937 m_gen;       
};

RandomNumber& UseRandomNumber();

class RandomSpawn {
public:
    Vec2i GetPosition(const AABB& zone, const  Vec2i& size);
    Vec2i GetPosition(const AABB& zone, const AABB& restrictedArea, const  Vec2i& size);
    Vec2i GetPosition(const AABB& zone, const Direction& position, const  Vec2i& size);
};

RandomSpawn& UseRandomSpawn();

template <typename type>
type RandomNumber::GetRandomNumber(const type& min, const type& max)
{
    std::uniform_int_distribution<type> dis(min, max);
    return dis(m_gen);
}
