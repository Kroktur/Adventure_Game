#pragma once
#include <SFML/Graphics.hpp>
#include <stdexcept>
#include <cmath>
#include <vector>

#include "Counter.h"

static constexpr float PI = 3.141592f;


template<typename type>
struct Vec2
{
	Vec2(const type& _x, const type& _y);
	Vec2();
	Vec2(const Vec2& copy);
	Vec2<type>& operator =(const Vec2<type>& other);
	Vec2<type> operator +(const Vec2<type>& other) const;
	Vec2<type> operator -(const Vec2<type>& other) const;
	Vec2<type>& operator +=(const Vec2<type>& other);
	Vec2<type>& operator -=(const Vec2<type>& other);
	Vec2<type> operator *(const type& factor) const;
	Vec2<type> operator /(const type& factor) const;
	Vec2<type>& operator *=(const type& factor);
	Vec2<type>& operator /=(const type& factor);
	bool operator==(const Vec2<type>& other) const;
	bool operator!=(const Vec2<type>& other) const;
	type x;
	type y;
	template<typename newType>
	Vec2<newType> convert();
};

template<typename type>
struct Rect
{
	Rect(const Vec2<type>& position = Vec2<type>{}, const Vec2<type>& size = Vec2<type>{});
	Vec2<type> topLeftPosition;
	Vec2<type> size;
	Vec2<type> GetCenter();
	Vec2<type> GetCenter() const;
	bool operator==(const Rect&) const;
	bool operator!=(const Rect&) const;
	bool Contains(const Vec2<type>& point)const;
};

class Angle
{
public:

	Angle();
	float AsRadians();
	float AsRadians() const;
	float AsDegrees();
	float AsDegrees() const;
	friend  Angle Degrees(float degree);
	friend  Angle Radiants(float radiants);
	Angle& operator=(const Angle& angle);
	Angle operator+(const Angle& angle) const;
	Angle operator-(const Angle& angle) const;
	Angle& operator +=(const Angle& other);
	Angle& operator -=(const Angle& other);
	bool operator==(const Angle& other) const;
	bool operator!=(const Angle& other) const;
private:
	Angle(const float radiants);
	void VerifyLimit();
	float m_radiants;
};

Angle Degrees(float angle);
Angle Radiants(float radiants);


template <typename type>
Vec2<type>::Vec2(const type& _x, const type& _y) :x(_x), y(_y)
{
}

template <typename type>
Vec2<type>::Vec2() : x(type()), y(type())
{
}

template <typename type>
Vec2<type>::Vec2(const Vec2& copy) : x(copy.x), y(copy.y)
{
}

template <typename type>
Vec2<type>& Vec2<type>::operator=(const Vec2<type>& other)
{
	x = other.x;
	y = other.y;
	return *this;
}

template <typename type>
Vec2<type> Vec2<type>::operator+(const Vec2<type>& other) const
{
	return Vec2<type>(x + other.x, y + other.y);
}

template <typename type>
Vec2<type> Vec2<type>::operator-(const Vec2<type>& other)const
{
	return Vec2<type>(x - other.x, y - other.y);
}

template <typename type>
Vec2<type>& Vec2<type>::operator+=(const Vec2<type>& other)
{
	x += other.x;
	y += other.y;
	return *this;
}

template <typename type>
Vec2<type>& Vec2<type>::operator-=(const Vec2<type>& other)
{
	x -= other.x;
	y -= other.y;
	return *this;
}

template <typename type>
Vec2<type> Vec2<type>::operator*(const type& factor)const
{
	return Vec2<type>(x * factor, y * factor);
}

template <typename type>
Vec2<type> Vec2<type>::operator/(const type& factor)const
{
	if (factor == 0)
		throw std::runtime_error("can't divide by 0");
	return Vec2<type>(x / factor, y / factor);
}

template <typename type>
Vec2<type>& Vec2<type>::operator*=(const type& factor)
{
	x *= factor;
	y *= factor;
	return *this;
}

template <typename type>
Vec2<type>& Vec2<type>::operator/=(const type& factor)
{
	if (factor == 0)
		throw std::runtime_error("can't divide by 0");
	x /= factor;
	y /= factor;
	return *this;
}

template <typename type>
bool Vec2<type>::operator==(const Vec2<type>& other) const
{
	if (x == other.x && y == other.y)
		return true;
	return false;
}

template <typename type>
bool Vec2<type>::operator!=(const Vec2<type>& other) const
{
	if (x == other.x && y == other.y)
		return false;
	return true;
}

template <typename type>
template <typename newType>
Vec2<newType> Vec2<type>::convert()
{
	return Vec2<newType>(static_cast<newType>(x), static_cast<newType>(y));
}

template <typename type>
Rect<type>::Rect(const Vec2<type>& position, const Vec2<type>& size) :topLeftPosition(position), size(size)
{
}

template <typename type>
Vec2<type> Rect<type>::GetCenter()
{
	return Vec2<type>{topLeftPosition.x + size.x / 2, topLeftPosition.y + size.y / 2};
}

template <typename type>
Vec2<type> Rect<type>::GetCenter() const
{
	return Vec2<type>{topLeftPosition.x + size.x / 2, topLeftPosition.y + size.y / 2};
}

template <typename type>
bool Rect<type>::operator==(const Rect& other) const
{
	if (topLeftPosition == other.topLeftPosition && size == other.size)
		return true;
	return false;
}

template <typename type>
bool Rect<type>::operator!=(const Rect& other) const
{
	if (topLeftPosition == other.topLeftPosition && size == other.size)
		return false;
	return true;
}

template <typename type>
bool Rect<type>::Contains(const Vec2<type>& point) const
{
	Vec2<type> bottomRightPosition = Vec2<type>{ topLeftPosition.x + size.x, topLeftPosition.y + size.y };
	if (bottomRightPosition.x < point.x || topLeftPosition.x > point.x || bottomRightPosition.y < point.y || topLeftPosition.y > point.y)
		return false;

	return true;
}


template<typename type>
sf::Vector2<type> ConvertSfml(const Vec2<type>& vec)
{
	sf::Vector2<type> result;
	result.x = vec.x;
	result.y = vec.y;
	return result;
}
template<typename type>
Vec2<type> ConvertEngine(const sf::Vector2<type>& vec)
{
	Vec2<type> result;
	result.x = vec.x;
	result.y = vec.y;
	return result;
}

template<typename type>
sf::Rect<type> ConvertSfmlRect(const Rect<type>& rect)
{
	sf::Rect<type> result;
	result.position.x = rect.topLeftPosition.x;
	result.position.y = rect.topLeftPosition.y;
	result.size.x = rect.size.x;
	result.size.y = rect.size.y;
	return result;
}

sf::Angle ConvertAngleSfml(const Angle& angle);

Angle ConvertAngleEngine(const sf::Angle& angle);
using Vec2f = Vec2<float>;
using Vec2i = Vec2<int>;
using Vec2u = Vec2<unsigned int>;
using Vec2d = Vec2<double>;

template<typename type = float>
type GetDotProduct(const Vec2<type>& lhs, const Vec2<type>& rhs)
{
	return lhs.x * rhs.x + lhs.y * rhs.y;
}

template<typename type = float>
type GetDotProduct(const type& lhs, const type& rhs, const Angle& angle)
{
	return lhs * rhs * std::cos(angle.AsRadians());
}

template<typename type>
Vec2<type> GetVector(const Vec2<type>& lhs, const Vec2<type>& rhs)
{
	return Vec2<type>(rhs.x - lhs.x, rhs.y - lhs.y);
}

template<typename type = float>
type GetEuclidianNorm(const Vec2<type>& vec)
{
	return std::sqrt(vec.x * vec.x + vec.y * vec.y);
}
template<typename type = float>
type GetEuclidianNorm(const Vec2<type>& lhs, const Vec2<type>& rhs)
{
	return GetEuclidianNorm(GetVector(lhs, rhs));
}


template<typename type>
Vec2<type>  GetMidlePoint(const Vec2<type>& lhs, const Vec2<type>& rhs)
{
	return Vec2<type>((lhs.x + rhs.x) / 2, (lhs.y + rhs.y) / 2);
}

template<typename type>
Vec2<type> GetCenterPoint(const std::vector<Vec2<type>>& vec)
{
	if (vec.empty())
		throw std::runtime_error("no Points");
	Vec2<type> center(0.0f, 0.0f);
	for (auto& point : vec)
		center += point;

	center /= vec.size();
	return center;
}


template<typename type>
Vec2<type> NormalVector(const Vec2<type>& vec)
{
	return Vec2<type>(-vec.y, vec.x);
}
template<typename type>
Vec2<type> NormalizeVector(const Vec2<type>& vec)
{
	type length = GetEuclidianNorm(vec);

	if (length == static_cast<type>(0))
		throw std::runtime_error("Cannot normalize a zero-length vector");

	return vec / length;
}
template< typename  type>
Angle GetRelativeAngleToPoint(const Vec2<type>& objectPosition, const Vec2<type>& TargetPosition)
{
	type deltaX = TargetPosition.x - objectPosition.x;
	type deltaY = TargetPosition.y - objectPosition.y;
	float angle = std::atan2(static_cast<float>(deltaY), static_cast<float>(deltaX));
	Angle result = Radiants(angle);
	return result;
}

template <typename T>
Vec2<T> RotatePointAroundCenter(const Vec2<T>& point, const Vec2<T>& center, const Angle& angle) {
	float r = angle.AsRadians();

	return Vec2f{ cosf(r) * (point.x - center.x) - sinf(r) * (point.y - center.y) + center.x,sinf(r) * (point.x - center.x) + cosf(r) * (point.y - center.y) + center.y };
}

template<typename type>
Vec2<type> GetAttachedPointWorldPosition(const Vec2<type>& objectPosition, const Vec2<type>& posDiff, const Angle& angle)
{
	float angleRad = angle.AsRadians();
	type dx = posDiff.x * std::cos(angleRad) - posDiff.y * std::sin(angleRad);
	type dy = posDiff.x * std::sin(angleRad) + posDiff.y * std::cos(angleRad);
	Vec2<type> newPos(objectPosition.x + dx, objectPosition.y + dy);
	return newPos;
}

template<typename type>
void swap(type& lhs, type& rhs)
{
	auto tmp = lhs;
	lhs = rhs;
	rhs = tmp;
}

template<typename type>
void ClampValue(const type& min, const type& max, type& value)
{
	if (min > max)
		throw std::runtime_error(" min is higher than maximum");
	value = std::min(max, value);
	value = std::max(min, value);
}

template<typename type>
bool IsValueClamp(const type& min, const type& max, const type& value)
{
	if (min > max)
		throw std::runtime_error(" min is higher than maximum");
	if (value > max)
		return false;
	return min <= value;
}