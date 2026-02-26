#pragma once


#include <SFML/Graphics/Vertex.hpp>

#include "Random.h"
class IShape;
namespace sf
{
	class View;
	class RenderWindow;
	class Shape;
}

class Camera
{
public:
	Camera(sf::RenderWindow* window);
	~Camera();
	void SetTarget(IShape* shape,const bool& action = true);
	void SetTarget( const bool& action);
	void SetOffset(const Vec2f& offset);
	void SetLimitedArea(const Vec2f&, const Vec2f&, const bool& action = true);
	void SetLimitedArea(const bool&);
	void update(const float& deltatime);
	void ActiveLines(const bool& action);
	void draw();
	sf::RenderWindow* GetWindow();
	const sf::RenderWindow* GetWindow() const;

	Vec2f GetPostion();
	const Vec2f GetPostion() const;

	void SetZoom(const float& zoom);
	void Zoom(const float& zone);

	Vec2f GetSize();
	const Vec2f GetSize() const;

	AABB GetViewZone();
	const AABB GetViewZone() const;
private:
	void updateLines(const Vec2f& position);
	void ScaleCamera();
	Vec2f updateTarget();
	Vec2f updateLimitedArea(const Vec2f& position);
	sf::RenderWindow* m_window;
	std::unique_ptr <sf::View> m_view;
	bool m_limitedarea;
	AABB m_area;
	bool m_target;
	IShape* m_targetShape;
	float m_zoom;
	Vec2f m_defaultsize;
	Vec2f m_offsetPosition;

	//TODO Maybe to move
	std::vector<sf::Vertex> m_lines;
	bool m_drawLines;
};
