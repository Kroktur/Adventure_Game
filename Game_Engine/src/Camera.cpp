#include "Camera.h"
#include "SFML/Graphics/RenderWindow.hpp"
#include <SFML/Graphics/Shape.hpp>
#include "Shape.h"
#include "Counter.h"

Camera::Camera(sf::RenderWindow* window) : m_window(window),m_view(std::make_unique<sf::View>(m_window->getView()))
                                           ,m_offsetPosition(0,0)
                                           ,m_limitedarea(false)
                                           ,m_target(false)
                                           ,m_zoom(1)
                                           , m_drawLines(false)
											, m_targetShape(nullptr)
{
	m_defaultsize.x = window->getSize().x;
	m_defaultsize.y = window->getSize().y;
}

Camera::~Camera()
{
}


void Camera::SetTarget(IShape* shape,const bool& action)
{
	m_target = action;
	m_targetShape = shape;

}

void Camera::SetTarget(const bool& action)
{
	m_target = action;
}

void Camera::SetOffset(const Vec2f& offset)
{
	m_offsetPosition = offset;
}

void Camera::SetLimitedArea(const Vec2f& Amin, const Vec2f& Amax, const bool& action)
{
	m_area.Amin = Amin;
	m_area.Amax = Amax;
	SetLimitedArea(action);
}

void Camera::SetLimitedArea(const bool& action)
{
	m_limitedarea = action;
}

Vec2f Camera::GetPostion()
{
	return ConvertEngine(m_view->getCenter());
}

const Vec2f Camera::GetPostion() const
{
	return ConvertEngine(m_view->getCenter());
}

void Camera::SetZoom(const float& zoom)
{
	m_zoom = zoom;
}

void Camera::Zoom(const float& zoom)
{
	m_zoom += zoom;
}

Vec2f Camera::GetSize()
{
	return ConvertEngine(m_view->getSize());
}

const Vec2f Camera::GetSize() const
{
	return ConvertEngine(m_view->getSize());
}

AABB Camera::GetViewZone()
{
	auto box = AABB::Transform(GetPostion(), GetSize());
	return box;
}

void Camera::update(const float& deltatime)
{
	auto position = ConvertEngine(m_view->getCenter());
	ScaleCamera();
	m_view->zoom(m_zoom);
	if (m_target)
		position = updateTarget();
	if (m_limitedarea)
		position = updateLimitedArea(position);
	if (m_drawLines)
		updateLines(position);
	m_view->setCenter(ConvertSfml(position));
	m_window->setView(*m_view);
}

void Camera::ActiveLines(const bool& action)
{
	m_drawLines = action;
}

void Camera::draw()
{
	if (m_drawLines)
		m_window->draw(m_lines.data(), m_lines.size(), sf::PrimitiveType::Lines);
}

sf::RenderWindow* Camera::GetWindow()
{
	return m_window;
}

const sf::RenderWindow* Camera::GetWindow() const
{
	return m_window;
}


void Camera::updateLines(const Vec2f& position)
{
	m_lines.clear();
	auto box = AABB::Transform(position, GetSize());
	Counter<int> Currentx = { (static_cast<int>(box.Amin.x) / 32) * 32 ,static_cast<int>(box.Amax.x) };

	Counter<int> Currenty = { (static_cast<int>(box.Amin.y) / 32) * 32 ,static_cast<int>(box.Amax.y) };
	while (Currentx.GetCurrentCounter() < box.Amax.x)
	{
		auto val = Currentx.GetCurrentCounter();
		m_lines.push_back(sf::Vertex(sf::Vector2f(val, box.Amin.y)));
		m_lines.push_back(sf::Vertex(sf::Vector2f(val, box.Amax.y)));
		Currentx.Increment(32);
	}
	while (Currenty.GetCurrentCounter() < box.Amax.y)
	{
		auto val = Currenty.GetCurrentCounter();
		m_lines.push_back(sf::Vertex(sf::Vector2f(box.Amin.x, val)));
		m_lines.push_back(sf::Vertex(sf::Vector2f(box.Amax.x, val)));
		Currenty.Increment(32);
	}
}

void Camera::ScaleCamera()
{
	sf::Vector2u windowSize = m_window->getSize();
	float windowAspectRatio = static_cast<float>(windowSize.x) / static_cast<float>(windowSize.y);
	float gameAspectRatio = m_defaultsize.x / m_defaultsize.y;
	if (windowAspectRatio > gameAspectRatio) {
		float newWidth = windowSize.y * gameAspectRatio;
		float offsetX = (windowSize.x - newWidth) / 2.0f;
		m_view->setViewport(sf::FloatRect(sf::Vector2f(offsetX / windowSize.x, 0.0f), sf::Vector2f(newWidth / windowSize.x, 1.0f)));
	}
	else {
		float newHeight = windowSize.x / gameAspectRatio;
		float offsetY = (windowSize.y - newHeight) / 2.0f;

		m_view->setViewport(sf::FloatRect(sf::Vector2f(0.0f, offsetY / windowSize.y), sf::Vector2f(1.0f, newHeight / windowSize.y)));
	}
	m_view->setSize({ m_defaultsize.x, m_defaultsize.y });
}

Vec2f Camera::updateTarget()
{
 return m_targetShape->GetPosition() + m_offsetPosition;
}

Vec2f Camera::updateLimitedArea(const Vec2f& position)
{
	AABB view = AABB::Transform(position, GetSize());
	auto result = position;
	//Left
	if (view.Amin.x < m_area.Amin.x)
	{
		result.x = m_area.Amin.x + m_view->getSize().x / 2;
	}

	//Right
	if (view.Amax.x > m_area.Amax.x)
	{
		result.x = m_area.Amax.x - m_view->getSize().x / 2;
	}


	//Up
	if (view.Amin.y < m_area.Amin.y)
	{
		result.y = m_area.Amin.y + m_view->getSize().y / 2;
	}

	//Down
	if (view.Amax.y > m_area.Amax.y)
	{
		result.y = m_area.Amax.y - m_view->getSize().y / 2;
	}
	return result;
}


