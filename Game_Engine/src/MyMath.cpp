#include "MyMath.h"

Angle::Angle():m_radiants(0)
{

}

float Angle::AsRadians()
{
	VerifyLimit();
	return m_radiants;
}

float Angle::AsRadians() const
{
	const_cast<Angle*>(this)->VerifyLimit();
	return m_radiants;
}

float Angle::AsDegrees()
{
	VerifyLimit();
	return m_radiants * 180 / PI;
}

float Angle::AsDegrees() const
{
	const_cast<Angle*>(this)->VerifyLimit();
	return m_radiants * 180 / PI;
}

Angle& Angle::operator=(const Angle& angle)
{
	m_radiants = angle.AsRadians();
	return *this;
}

Angle Angle::operator+(const Angle& angle) const
{
	return Angle(m_radiants + angle.AsRadians());
}

Angle Angle::operator-(const Angle& angle) const
{
	return Angle(m_radiants - angle.AsRadians());
}

Angle& Angle::operator+=(const Angle& other)
{
	m_radiants += other.AsRadians();
	VerifyLimit();
	return *this;
}

Angle& Angle::operator-=(const Angle& other)
{
	m_radiants -= other.AsRadians();
	VerifyLimit();
	return *this;
}

bool Angle::operator==(const Angle& other) const
{
	return m_radiants == other.AsRadians();
}

bool Angle::operator!=(const Angle& other) const
{
	return !(m_radiants == other.AsRadians());
}

Angle::Angle(const float radiants) : m_radiants(radiants)
{
}

void Angle::VerifyLimit()
{
	while (m_radiants >= 2 * PI)
	{
		m_radiants -= 2 * PI;
	}
	while (m_radiants < 0)
	{
		m_radiants += 2 * PI;
	}
}


Angle Degrees(float degree)
{
	return Angle(degree * (PI / 180.f));
}

Angle Radiants(float radiants)
{
	
	return Angle(radiants);
}

sf::Angle ConvertAngleSfml(const Angle& angle)
{
	return sf::radians(angle.AsRadians());
}

Angle ConvertAngleEngine(const sf::Angle& angle)
{
	return Radiants(angle.asRadians());
}