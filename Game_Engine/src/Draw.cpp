#include "Draw.h"
#include "Collision.h"
#include "QuadTree.h"
void AABBDraw(const AABB& box,sf::RenderWindow* window, const sf::Color& color, const float& linesize)
{
	Vec2f center = Vec2f(box.Amin.x + (box.Amax.x - box.Amin.x) / 2, box.Amin.y + (box.Amax.y - box.Amin.y) / 2);
	Vec2f size = Vec2f(box.Amax.x - box.Amin.x, box. Amax.y - box.Amin.y);
	sf::RectangleShape rectangle;
	rectangle.setSize(ConvertSfml(size));
	rectangle.setOrigin({ rectangle.getSize().x / 2,rectangle.getSize().y / 2 });
	rectangle.setPosition(ConvertSfml(center));
	rectangle.setFillColor(sf::Color::Transparent);
	rectangle.setOutlineThickness(linesize);
	rectangle.setOutlineColor(color);
	window->draw(rectangle);
}

void CBBDraw(const CBB& box, sf::RenderWindow* window, const sf::Color& color, const float& linesize)
{
	sf::CircleShape circle(box.radius);
	circle.setPosition(ConvertSfml(box.center));
	circle.setOrigin({ box.radius,box.radius });
	circle.setOutlineColor(color);
	circle.setOutlineThickness(linesize);
	circle.setFillColor(sf::Color::Transparent);
	window->draw(circle);
}

void OOBBDraw(const OOBB& box, sf::RenderWindow* window, const sf::Color& color, const float& linesize)
{
	Vec2f center = GetCenterPoint(box.GetPoints());
	Angle angle = box.GetAngle();
	Vec2f size = box.GetSize();
	sf::RectangleShape rectangle;
	rectangle.setSize({ size.x,size.y });
	rectangle.setOrigin({ rectangle.getSize().x / 2,rectangle.getSize().y / 2 });
	rectangle.setPosition({ center.x,center.y });
	rectangle.setRotation(ConvertAngleSfml(angle));
	rectangle.setFillColor(sf::Color::Transparent);
	rectangle.setOutlineThickness(linesize);
	rectangle.setOutlineColor(color);
	window->draw(rectangle);
}

void DrawQuadTree(sf::RenderWindow* window, Node2* node)
{
		if (node == nullptr)
			return;
		AABBDraw(*node,window);
		DrawQuadTree(window, node->NorthEast);
		DrawQuadTree(window, node->NorthWest);
		DrawQuadTree(window, node->SouthWest);
		DrawQuadTree(window, node->SouthEast);
}

void DrawLines(sf::RenderWindow* window, const std::vector<Vec2f>& points, const sf::Color& color )
{

	sf::VertexArray line(sf::PrimitiveType::Lines, 8);


	line[0].position = ConvertSfml(points[0]);
	line[1].position = ConvertSfml(points[1]);

	line[2].position = ConvertSfml(points[1]);
	line[3].position = ConvertSfml(points[2]);

	line[4].position = ConvertSfml(points[2]);
	line[5].position = ConvertSfml(points[3]);

	line[6].position = ConvertSfml(points[3]);
	line[7].position = ConvertSfml(points[0]);

	for (int i = 0; i < 8; ++i) {
		line[i].color = color;
	}
	window->draw(line);
}
