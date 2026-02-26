#pragma once
#include <vector>
#include "MyMath.h"
#include <array>
class Circle;
class IShape;


struct OOBB;
struct CBB;

struct AABB
{
	AABB(const Vec2f& Amin_ = Vec2f(0, 0), const Vec2f& Amax_ = Vec2f(0, 0));
	AABB(const AABB& other);

	static AABB Transform(const Vec2f& position, const Vec2f& size);
	static AABB Transform(const CBB& box);
	static AABB Transform(const OOBB& box, const Angle& angle);

	std::vector<Vec2f> GetPoints();
	std::vector<Vec2f> GetPoints() const;

	Vec2f GetCenter();
	Vec2f GetCenter() const;
	Vec2f GetSize();
	Vec2f GetSize() const;

	bool IsIntersect(const AABB& aabb) const;
	bool IsIntersect(const Vec2f& point)const;



	AABB& operator=(const AABB& other);
	bool operator==(const AABB& other) const;
	bool operator!=(const AABB& other) const;

	Vec2f Amin;
	Vec2f Amax;
};

struct CBB
{
	CBB(const Vec2f& center_ = Vec2f{}, const float& radius_ = 0.f);
	CBB(const CBB& other);

	static CBB Trasform(const AABB& box);
	static CBB Transform(const OOBB& box);

	std::vector<Vec2f> GetPoints(unsigned int resolutionFactor);
	std::vector<Vec2f> GetPoints(unsigned int resolutionFactor) const;
	std::pair<Vec2f, float> GetCircleInfos();
	std::pair<Vec2f, float> GetCircleInfos()const;

	bool IsIntersect(const CBB& cbb) const;
	bool IsIntersect(const Vec2f& point)const;



	CBB& operator=(const CBB& other);
	bool operator==(const CBB& other) const;
	bool operator!=(const CBB& other) const;

	Vec2f center;
	float radius;
};

struct OOBB
{
	OOBB();
	OOBB(const OOBB& other);
	OOBB(const Vec2f& Center, const Vec2f& size, const Angle& angle);

	static OOBB Transform(const AABB& box, const Angle& angle);
	static OOBB Transform(const CBB& box, const Angle& angle);

	std::vector<Vec2f> GetPoints();
	std::vector<Vec2f> GetPoints() const;

	Vec2f GetCenter();
	Vec2f GetCenter() const;
	Vec2f GetSize();
	Vec2f GetSize() const;
	Angle GetAngle();
	Angle GetAngle() const;



	bool IsIntersect(const OOBB& oobb) const;
	bool IsIntersect(const Vec2f& point)const;

	OOBB& operator=(const OOBB& other);
	bool operator==(const OOBB& other) const;
	bool operator!=(const OOBB& other) const;

	std::array<Vec2f, 4> points;
};



class Sat
{
public:
	struct SatInfo
	{
		bool colide = false;
		Vec2f MTV = { 0,0 };
	};
	static SatInfo IsColliding( IShape* leftShapePoints,   IShape* rightShapePoints);
	static SatInfo IsColliding(const std::vector<Vec2f>& leftShapePoints, const std::vector<Vec2f>& rightShapePoints);
private:
	static SatInfo IsShapeShapeColliding( IShape* leftShapePoints,   IShape* rightShapePoints);
	static SatInfo IsShapeCircleColliding( IShape* leftShapePoints,   Circle* Circle);
	static SatInfo IsCircleCircleColliding( Circle* leftCircle,   Circle* rightCircle);
private:
	static std::vector<Vec2f> GetAllNorm(const std::vector<Vec2f>& ShapePoints);
	static Vec2f GetNormalizedVector(const Vec2f& lhs, const Vec2f& rhs);
	static bool Overlaps(const float& lmin, const float& lmax, const float& rmin, const float& rmax);
	static void SetLimits(float& min, float& max, const float& data);
	static void CalculLimits(float& min, float& max, const Vec2f& norm, const std::vector<Vec2f>& ShapePoints);
};
