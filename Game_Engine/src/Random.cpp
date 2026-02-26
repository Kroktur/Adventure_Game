#include "Random.h"
#include "Collision.h"
enum class Direction
{
	Left
	, Right
	, Up
	, Down
};

RandomNumber::RandomNumber() :m_gen(m_rd())
{
}

RandomNumber& UseRandomNumber()
{
	static RandomNumber rd;
	return rd;
}

Vec2i RandomSpawn::GetPosition(const AABB& zone, const Vec2i& size)
{
	auto x = UseRandomNumber().GetRandomNumber<int>(static_cast<int>(zone.Amin.x) + size.x, static_cast<int>(zone.Amax.x) - size.x);
	auto y = UseRandomNumber().GetRandomNumber<int>(static_cast<int>(zone.Amin.y) + size.y, static_cast<int>(zone.Amax.y) - size.y);
	Vec2i result = Vec2i(x, y);
	return result;

}

Vec2i RandomSpawn::GetPosition(const AABB& zone, const AABB& RestrictedArea, const Vec2i& size)
{
	auto x = UseRandomNumber().GetRandomNumber<int>(static_cast<int>(zone.Amin.x) + size.x, static_cast<int>(zone.Amax.x) - size.x);
	auto y = UseRandomNumber().GetRandomNumber<int>(static_cast<int>(zone.Amin.y) + size.y, static_cast<int>(zone.Amax.y) - size.y);
	Vec2i result = Vec2i(x, y);
	while (result.x > RestrictedArea.Amin.x - size.x && result.x < RestrictedArea.Amax.x + size.x && result.y > RestrictedArea.Amin.y - size.y && result.y < RestrictedArea.Amax.y + size.y)
	{
		result.x = UseRandomNumber().GetRandomNumber<int>(static_cast<int>(zone.Amin.x) + size.x, static_cast<int>(zone.Amax.x) - size.x);
		result.y = UseRandomNumber().GetRandomNumber<int>(static_cast<int>(zone.Amin.y) + size.y, static_cast<int>(zone.Amax.y) - size.y);
	}
	return result;

}

Vec2i RandomSpawn::GetPosition(const AABB& zone, const Direction& position, const Vec2i& size)
{
	auto x = 0;
	auto y = 0;
	Vec2i result = Vec2i(x, y);

	switch (position)
	{
	case Direction::Left:
	{
		result.x = zone.Amin.x + size.x;
		result.y = UseRandomNumber().GetRandomNumber<int>(static_cast<int>(zone.Amin.y) + size.y, static_cast<int>(zone.Amax.y) - size.y);
	}
	break;
	case Direction::Right:
	{
		result.x = zone.Amax.x - size.x;
		result.y = UseRandomNumber().GetRandomNumber<int>(static_cast<int>(zone.Amin.y) + size.y, static_cast<int>(zone.Amax.y) - size.y);
	}
	break;
	case Direction::Up:
	{

		result.y = zone.Amin.y + size.y;
		result.x = UseRandomNumber().GetRandomNumber<int>(static_cast<int>(zone.Amin.x) + size.x, static_cast<int>(zone.Amax.x) - size.x);
	}
	break;
	case Direction::Down:
	{
		result.x = UseRandomNumber().GetRandomNumber<int>(static_cast<int>(zone.Amin.x) + size.x, static_cast<int>(zone.Amax.x) - size.x);
		result.y = zone.Amax.y - size.y;
	}
	break;
	}
	return  result;
}

RandomSpawn& UseRandomSpawn()
{
	static RandomSpawn rds;
	return rds;
}
