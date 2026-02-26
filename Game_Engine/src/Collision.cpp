#include "Collision.h"
#include "Shape.h"
#include "Counter.h"
#include "Random.h"
#include "SFML/Graphics.hpp"


AABB::AABB(const Vec2f& Amin_, const Vec2f& Amax_) : Amin(Amin_), Amax(Amax_)
{
}


AABB::AABB(const AABB& other) :Amin(other.Amin), Amax(other.Amax)
{

}

AABB& AABB::operator=(const AABB& other)
{
	Amin = other.Amin;
	Amax = other.Amax;
	return *this;
}

bool AABB::operator==(const AABB& other) const
{
	if (Amin == other.Amin && Amax == other.Amax)
		return true;
	return false;
}

bool AABB::operator!=(const AABB& other) const
{
	if (Amin == other.Amin && Amax == other.Amax)
		return false;
	return true;
}
std::vector<Vec2f> AABB::GetPoints()
{
	std::vector<Vec2f>m_point;
	m_point.push_back(Amin);
	m_point.push_back(Vec2f(Amax.x, Amin.y));
	m_point.push_back(Amax);
	m_point.push_back(Vec2f(Amin.x, Amax.y));
	return m_point;
}

std::vector<Vec2f> AABB::GetPoints() const
{
	std::vector<Vec2f>m_point;
	m_point.push_back(Amin);
	m_point.push_back(Vec2f(Amax.x, Amin.y));
	m_point.push_back(Amax);
	m_point.push_back(Vec2f(Amin.x, Amax.y));
	return m_point;
}

Vec2f AABB::GetCenter()
{
	return GetMidlePoint(Amin, Amax);
}

Vec2f AABB::GetCenter() const
{
	return GetMidlePoint(Amin, Amax);
}

Vec2f AABB::GetSize()
{
	return Vec2f(Amax.x - Amin.x, Amax.y - Amin.y);
}

Vec2f AABB::GetSize() const
{
	return Vec2f(Amax.x - Amin.x, Amax.y - Amin.y);
}


AABB AABB::Transform(const Vec2f& position, const Vec2f& Size)
{

	AABB zone;
	zone.Amin = Vec2f(position.x - Size.x / 2, position.y - Size.y / 2);
	zone.Amax = Vec2f(position.x + Size.x / 2, position.y + Size.y / 2);
	return zone;
}

AABB AABB::Transform(const CBB& box)
{
	return AABB(Vec2f(box.center.x - box.radius, box.center.y - box.radius), Vec2f(box.center.x + box.radius, box.center.y + box.radius));
}

AABB AABB::Transform(const OOBB& box, const Angle& angle)
{
	Vec2f min = Vec2f(std::numeric_limits<float>::max(), std::numeric_limits<float>::max());
	Vec2f max = Vec2f(std::numeric_limits<float>::lowest(), std::numeric_limits<float>::lowest());
	for (int i = 0; i < 4; ++i) {
		min.x = std::min(min.x, box.points[i].x);
		min.y = std::min(min.y, box.points[i].y);
		max.x = std::max(max.x, box.points[i].x);
		max.y = std::max(max.y, box.points[i].y);
	}
	return AABB(min, max);
}


bool AABB::IsIntersect(const AABB& aabb) const
{
	if (Amax.x < aabb.Amin.x || Amin.x > aabb.Amax.x || Amax.y < aabb.Amin.y || Amin.y > aabb.Amax.y)
		return false;

	return true;
}

bool AABB::IsIntersect(const Vec2f& point) const
{
	if (Amax.x < point.x || Amin.x > point.x || Amax.y < point.y || Amin.y > point.y)
		return false;

	return true;
}

CBB::CBB(const Vec2f& center_, const float& radius_) : center(center_), radius(radius_)
{
}

CBB::CBB(const CBB& other) :center(other.center), radius(other.radius)
{
}

std::pair<Vec2f, float> CBB::GetCircleInfos()
{
	return std::pair<Vec2f, float>{center, radius};
}

std::pair<Vec2f, float> CBB::GetCircleInfos() const
{
	return std::pair<Vec2f, float>{center, radius};
}

bool CBB::IsIntersect(const CBB& cbb) const
{
	auto totalR = radius + cbb.radius;
	if (GetEuclidianNorm(cbb.center, center) <= totalR)
		return true;
	return false;
}

CBB& CBB::operator=(const CBB& other)
{
	center = other.center;
	radius = other.radius;
	return *this;
}

bool CBB::operator==(const CBB& other) const
{
	if (center == other.center && radius == other.radius)
		return true;
	return false;
}

bool CBB::operator!=(const CBB& other) const
{
	if (center == other.center && radius == other.radius)
		return false;
	return true;
}

CBB CBB::Trasform(const AABB& box)
{
	auto midle = Vec2f(box.Amin.x + (box.Amax.x - box.Amin.x) / 2, box.Amin.y + (box.Amax.y - box.Amin.y) / 2);
	float size = GetEuclidianNorm(box.Amin, midle);
	return CBB(midle, size);
}

CBB CBB::Transform(const OOBB& box)
{
	auto point = box.points;
	auto center = Vec2f(point[0].x + (point[1].x - point[0].x) / 2, point[1].y + (point[2].y - point[1].y) / 2);
	auto radius = GetEuclidianNorm(point[0], center);
	return CBB(center, radius);
}

std::vector<Vec2f> CBB::GetPoints(unsigned int resolutionFactor)
{
	ClampValue< unsigned int>(1, 8, resolutionFactor);
	float nbofpoit = resolutionFactor * 16;
	std::vector<Vec2f> points;
	Vec2f start = center + Vec2f(radius, 0);


	for (int i = 0; i < nbofpoit; ++i) {
		float anglecalc = 360.f * i / nbofpoit;
		Angle angle = Degrees(anglecalc);
		Vec2f rotated = RotatePointAroundCenter(start, center, angle);
		points.push_back(rotated);
	}

	return points;
}

std::vector<Vec2f> CBB::GetPoints(unsigned int resolutionFactor) const
{
	ClampValue< unsigned int>(1, 8, resolutionFactor);
	float nbofpoit = resolutionFactor * 16;
	std::vector<Vec2f> points;
	Vec2f start = center + Vec2f(radius, 0);


	for (int i = 0; i < nbofpoit; ++i) {
		float anglecalc = 360.f * i / nbofpoit;
		Angle angle = Degrees(anglecalc);
		Vec2f rotated = RotatePointAroundCenter(start, center, angle);
		points.push_back(rotated);
	}

	return points;
}

bool CBB::IsIntersect(const Vec2f& point) const
{
	if (GetEuclidianNorm(point, center) <= radius)
		return true;
	return false;
}



OOBB::OOBB() : points({ Vec2f{}, Vec2f{}, Vec2f{}, Vec2f{} })
{

}
OOBB::OOBB(const OOBB& other) :points(other.points)
{
}

OOBB::OOBB(const Vec2f& Center, const Vec2f& size, const Angle& angle) : points({})
{
	float cosA = cos(angle.AsRadians());
	float sinA = sin(angle.AsRadians());

	float halfWidth = size.x / 2.0f;
	float halfHeight = size.y / 2.0f;

	points[0] = Vec2f(-halfWidth, -halfHeight);
	points[1] = Vec2f(halfWidth, -halfHeight);
	points[2] = Vec2f(halfWidth, halfHeight);
	points[3] = Vec2f(-halfWidth, halfHeight);

	for (int i = 0; i < 4; ++i) {
		Vec2f rotated;
		rotated.x = points[i].x * cosA - points[i].y * sinA;
		rotated.y = points[i].x * sinA + points[i].y * cosA;
		rotated += Center;
		points[i] = rotated;
	}

}

std::vector<Vec2f> OOBB::GetPoints()
{
	std::vector<Vec2f> m_point;
	for (auto p : points)
		m_point.push_back(p);
	return m_point;
}

std::vector<Vec2f> OOBB::GetPoints() const
{
	std::vector<Vec2f> m_point;
	for (auto p : points)
		m_point.push_back(p);
	return m_point;
}

Vec2f OOBB::GetCenter()
{
	return GetCenterPoint(GetPoints());
}

Vec2f OOBB::GetCenter() const
{
	return GetCenterPoint(GetPoints());
}

Vec2f OOBB::GetSize()
{
	auto width = GetEuclidianNorm(points[0], points[1]);
	auto height = GetEuclidianNorm(points[0], points[1]);

	return Vec2f(height, width);
}

Vec2f OOBB::GetSize() const
{
	auto width = GetEuclidianNorm(points[0], points[1]);
	auto height = GetEuclidianNorm(points[0], points[1]);

	return Vec2f(height, width);
}

Angle OOBB::GetAngle()
{
	return GetRelativeAngleToPoint(points[0], points[1]);
}

Angle OOBB::GetAngle() const
{
	return GetRelativeAngleToPoint(points[0], points[1]);
}

OOBB& OOBB::operator=(const OOBB& other)
{
	points = other.points;
	return *this;
}

bool OOBB::operator==(const OOBB& other) const
{
	return points == other.points;
}

bool OOBB::operator!=(const OOBB& other) const
{
	return points != other.points;
}




bool OOBB::IsIntersect(const OOBB& oobb) const
{
	return Sat::IsColliding(GetPoints(), oobb.GetPoints()).colide;
}

bool OOBB::IsIntersect(const Vec2f& point) const
{
	float halfSize = 0.1f;
	std::vector<Vec2f> m_points = {
		{point.x - halfSize,point.y - halfSize}
		,{point.x + halfSize,point.y - halfSize }
		,{point.x + halfSize, point.y + halfSize}
		,{point.x - halfSize , point.y + halfSize} };
	auto info = Sat::IsColliding(GetPoints(), m_points);
	if (!info.colide)
		return false;
	if (GetEuclidianNorm(info.MTV) < halfSize)
		return false;
	return true;

}


OOBB OOBB::Transform(const AABB& box, const Angle& angle)
{
	auto center = Vec2f(box.Amin.x + (box.Amax.x - box.Amin.x) / 2, box.Amin.y + (box.Amax.y - box.Amin.y) / 2);
	auto size = Vec2f(box.Amax.x - box.Amin.x, box.Amax.y - box.Amin.y);
	return OOBB(center, size, angle);
}

OOBB OOBB::Transform(const CBB& Circlebox, const Angle& angle)
{
	auto center = Circlebox.center;
	auto size = Vec2f(Circlebox.radius * 2, Circlebox.radius * 2);
	return OOBB(center, size, angle);
}

Sat::SatInfo Sat::IsColliding( IShape* leftShapePoints,  IShape* rightShapePoints)
{
	
	if (leftShapePoints->GetPointsCount() == 1 && rightShapePoints->GetPointsCount() == 1)
		return IsCircleCircleColliding(static_cast< Circle*>(rightShapePoints), static_cast< Circle*>(leftShapePoints));
	if (leftShapePoints->GetPointsCount() == 1)
		return IsShapeCircleColliding(rightShapePoints, static_cast< Circle*>(leftShapePoints));
	if (rightShapePoints->GetPointsCount() == 1)
		return IsShapeCircleColliding(leftShapePoints, static_cast< Circle*>(rightShapePoints));
	return IsShapeShapeColliding(leftShapePoints, rightShapePoints);

}

Sat::SatInfo Sat::IsShapeCircleColliding( IShape* leftShapePoints,  Circle* Circle)
{
	CBB box{ Circle->GetGeometricCenter(),Circle->GetRadius() };

	return IsColliding(leftShapePoints->GetPoints(), box.GetPoints(3));
}





Sat::SatInfo Sat::IsColliding(const std::vector<Vec2f>& leftShapePoints, const std::vector<Vec2f>& rightShapePoints)
{
	if (leftShapePoints.size() < 2 || rightShapePoints.size() < 2)
		throw std::runtime_error("must be at least 2 points");

	std::vector<Vec2f> norme = GetAllNorm(leftShapePoints);
	std::vector<Vec2f> normeright = GetAllNorm(rightShapePoints);
	norme.insert(norme.end(), normeright.begin(), normeright.end());

	float lhsmin;
	float lhsmax;
	float rhsmin;
	float rhsmax;
	float minPenetration = std::numeric_limits<float>::max();
	Vec2f minAxis;

	for (auto& norm : norme)
	{
		lhsmin = std::numeric_limits<float>::max();
		lhsmax = std::numeric_limits<float>::lowest();
		rhsmin = std::numeric_limits<float>::max();
		rhsmax = std::numeric_limits<float>::lowest();

		CalculLimits(lhsmin, lhsmax, norm, leftShapePoints);
		CalculLimits(rhsmin, rhsmax, norm, rightShapePoints);

		if (!Overlaps(lhsmin, lhsmax, rhsmin, rhsmax))
			return { false, Vec2f{0, 0} };
		float penetration1 = rhsmax - lhsmin;
		float penetration2 = lhsmax - rhsmin;
		float penetrationDepth = std::min(penetration1, penetration2);
		if (penetrationDepth < minPenetration)
		{
			minPenetration = penetrationDepth;
			minAxis = norm;
			if (penetration2 < penetration1)
			{
				minAxis.x = -minAxis.x;
				minAxis.y = -minAxis.y;
			}
		}
	}
	Vec2f MTV = minAxis * minPenetration;
	return { true, MTV };
}

Sat::SatInfo Sat::IsShapeShapeColliding( IShape* leftShapePoints, IShape* rightShapePoints)
{
	return IsColliding(leftShapePoints->GetPoints(), rightShapePoints->GetPoints());
}


std::vector<Vec2f> Sat::GetAllNorm(const std::vector<Vec2f>& ShapePoints)
{
	std::vector<Vec2f> norm;
	auto size = ShapePoints.size();
	Counter<int> counter(0, size - 1);
	for (auto i = 0; i < size; ++i)
	{
		auto lastindex = counter.GetAutoCounterMinToMax();
		norm.push_back(GetNormalizedVector(ShapePoints[lastindex], ShapePoints[counter.GetCurrentCounter()]));
	}
	return norm;
}

Vec2f Sat::GetNormalizedVector(const Vec2f& lhs, const Vec2f& rhs)
{

	return NormalizeVector(NormalVector(GetVector(lhs, rhs)));
}

bool Sat::Overlaps(const float& lmin, const float& lmax, const float& rmin, const float& rmax)
{
	if (lmin > rmax || lmax < rmin)
		return false;
	return true;
}

void Sat::SetLimits(float& min, float& max, const float& data)
{
	min = std::min(min, data);
	max = std::max(max, data);
}

void Sat::CalculLimits(float& min, float& max, const Vec2f& norm, const std::vector<Vec2f>& ShapePoints)
{
	for (auto point : ShapePoints)
		SetLimits(min, max, GetDotProduct(norm, point));
}


Sat::SatInfo Sat::IsCircleCircleColliding( Circle* leftCircle,  Circle* rightCircle)
{
	CBB box{ leftCircle->GetGeometricCenter(),leftCircle->GetRadius() };
	CBB box2{ rightCircle->GetGeometricCenter(),rightCircle->GetRadius() };
	return IsColliding(box.GetPoints(3), box2.GetPoints(3));
}
