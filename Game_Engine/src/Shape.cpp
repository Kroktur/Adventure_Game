#include "Shape.h"

#include <iostream>

#include "SFML/Graphics.hpp"
IShape::IShape(const unsigned int& pointCount):m_angle(Degrees(0)),m_position(Vec2f{}),m_origin(0,0),m_pointCount(pointCount)
{
	m_points.resize(pointCount);
}

void IShape::SetPosition(const Vec2f& position)
{
	Vec2f diff = position - m_position - m_origin;
	for (auto& point : m_points)
		point += diff;


	m_position = position - m_origin;
}

void IShape::Move(const Vec2f& positiondiff)
{
	SetPosition(m_position+ positiondiff + m_origin);
}

AABB IShape::GetAABBBox()
{
	Vec2f Amin{ std::numeric_limits<float>::max(),std::numeric_limits<float>::max() };
	Vec2f Amax{ std::numeric_limits<float>::lowest(),std::numeric_limits<float>::lowest() };
	for (auto point : m_points)
	{
		Amin.x = std::min(point.x, Amin.x);
		Amin.y = std::min(point.y, Amin.y);
		Amax.x = std::max(point.x, Amax.x);
		Amax.y = std::max(point.y, Amax.y);
	}
	return AABB(Amin, Amax);
}

AABB IShape::GetAABBBox() const
{
	Vec2f Amin{ std::numeric_limits<float>::max(),std::numeric_limits<float>::max() };
	Vec2f Amax{ std::numeric_limits<float>::lowest(),std::numeric_limits<float>::lowest() };
	for (auto point : m_points)
	{
		Amin.x = std::min(point.x, Amin.x);
		Amin.y = std::min(point.y, Amin.y);
		Amax.x = std::max(point.x, Amax.x);
		Amax.y = std::max(point.y, Amax.y);
	}
	return AABB(Amin, Amax);
}

Vec2f IShape::GetPosition()
{
	return m_position + m_origin;
}

const Vec2f IShape::GetPosition() const
{
	return m_position + m_origin;
}

Vec2f IShape::GetOrigin()
{
	return m_origin;
}

const Vec2f IShape::GetOrigin() const
{
	return m_origin;
}

void IShape::SetOrigin(const Vec2f& origin)
{
	m_origin = origin;
	SetPosition(m_position);
}

void IShape::SetRotation(const Angle& angle)
{
	Angle diff = angle - m_angle;
	if (diff != Degrees(0))
	{
		for (auto& point : m_points)
			point = RotatePointAroundCenter(point, GetPosition(), diff);
	}
	m_angle = angle;
}

void IShape::Rotate(const Angle& angle)
{
	SetRotation(m_angle + angle);
}

Angle IShape::GetRotation()
{
	return m_angle;
}

const Angle IShape::GetRotation() const
{
	return m_angle;
}

unsigned int IShape::GetPointsCount()
{
	return m_pointCount;
}

const unsigned int IShape::GetPointsCount() const
{
	return m_pointCount;
}

Vec2f IShape::GetGeometricCenter()
{
	return GetCenterPoint(m_points);
}

Vec2f IShape::GetGeometricCenter() const
{
	return GetCenterPoint(m_points);
}


std::vector<Vec2f> IShape::GetPoints()
{
	return m_points;
}

const std::vector<Vec2f> IShape::GetPoints() const
{
	return m_points;
}


void IShape::Update()
{

	Vec2f absolutePosition = m_position + m_origin;
	Angle currentRotation = m_angle;
	m_angle = Degrees(0);
	m_position = Vec2f(0, 0);
	SetPosition(absolutePosition);
	SetRotation(currentRotation);
}

Rectangle::Rectangle(const Vec2f& size) :m_size({0,0}), IShape(4)
{
	SetSize(size);
	
}

void Rectangle::SetSize(const Vec2f& size)
{

	m_size = size;
	CreatePoints();
	Update();


}

Vec2f Rectangle::GetSize()
{
	return m_size;
}

const Vec2f Rectangle::GetSize() const
{
	return m_size;
}


void Rectangle::CreatePoints()
{

	m_points.clear();

	m_points.push_back(Vec2f(0, 0));
	m_points.push_back(Vec2f(m_size.x, 0));
	m_points.push_back(Vec2f(m_size.x, m_size.y));
	m_points.push_back(Vec2f(0, m_size.y));

}





Circle::Circle(const float& radius) :m_radius(0),IShape(1)
{
	SetRadius(radius);
}

void Circle::SetRadius(const float& size)
{
	m_radius = size;
	CreatePoint();
}

float Circle::GetRadius()
{
	return m_radius;
}

const float Circle::GetRadius() const
{
	return m_radius;
}

Vec2f Circle::GetGeometricCenter()
{
	return m_points[0];

}

Vec2f Circle::GetGeometricCenter() const
{
	return m_points[0];
}

AABB Circle::GetAABBBox()
{
	Vec2f center = m_points[0];
	Vec2f Amin = { center.x - m_radius, center.y - m_radius };
	Vec2f Amax = { center.x + m_radius, center.y + m_radius };

	return AABB(Amin , Amax);
}

AABB Circle::GetAABBBox() const
{
	Vec2f center = m_points[0];

	Vec2f Amin = { center.x - m_radius, center.y - m_radius };
	Vec2f Amax = { center.x + m_radius, center.y + m_radius };

	return AABB(Amin, Amax);
}

void Circle::CreatePoint()
{
	m_points[0] = Vec2f(m_radius, m_radius);
	Update();
}








