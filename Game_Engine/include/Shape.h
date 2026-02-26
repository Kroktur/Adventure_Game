#pragma once
#include <SFML/Graphics/RenderWindow.hpp>

#include "MyMath.h"
#include "Random.h"




class IShape
{
public:
	IShape(const unsigned int& pointCount);
	virtual ~IShape() = default;

	 Vec2f GetPosition();
	 const Vec2f GetPosition()const;
	 Vec2f GetOrigin();
	 const Vec2f GetOrigin() const;
	 Angle GetRotation();
	 const Angle GetRotation() const;
	 unsigned int GetPointsCount();
	 const unsigned int GetPointsCount()const ;
	 std::vector<Vec2f> GetPoints();
	 const std::vector<Vec2f> GetPoints()const;
	virtual Vec2f GetGeometricCenter();
	virtual Vec2f GetGeometricCenter() const;

	void SetOrigin(const Vec2f& origin);
	 void SetPosition(const Vec2f& position);
	 void SetRotation(const Angle& angle);
	 void Rotate(const Angle& angle);
	 void Move(const Vec2f& positiondiff);

	virtual AABB GetAABBBox();
	virtual AABB GetAABBBox()const;
protected:
	void Update();
	Vec2f m_position;
	Vec2f m_origin;
	Angle m_angle;
	unsigned int m_pointCount;
	std::vector<Vec2f> m_points;
};


class Rectangle : public IShape
{
public:
	Rectangle(const Vec2f& size = Vec2f{});

	void SetSize(const Vec2f& size);
	Vec2f GetSize();
	const Vec2f GetSize()const;

	
private:
	Vec2f m_size;
	void CreatePoints();
};

class Circle : public IShape
{
public:
	Circle(const float& r = 0);

	void SetRadius(const float& size);
	float GetRadius();
	const float GetRadius()const;

	Vec2f GetGeometricCenter() override;
	Vec2f GetGeometricCenter() const override;

	AABB GetAABBBox() override;
	AABB GetAABBBox() const override;
private:
	float m_radius;
	void CreatePoint();
};

