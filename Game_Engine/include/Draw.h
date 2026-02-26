#pragma once
#include "MyMath.h"
#include "SFML/Graphics.hpp"
class Node2;

struct OOBB;
struct CBB;
struct AABB;
void AABBDraw(const AABB& box,sf::RenderWindow* window, const sf::Color& color = sf::Color::Green, const float& linesize = 1);
void CBBDraw(const CBB& box,sf::RenderWindow* window, const sf::Color& color = sf::Color::Green, const float& linesize = 1);
void OOBBDraw(const OOBB& box, sf::RenderWindow* window, const sf::Color& color = sf::Color::Green, const float& linesize = 1);
void DrawQuadTree(sf::RenderWindow* window, Node2* node);
void DrawLines(sf::RenderWindow* window, const std::vector<Vec2f>& points,const sf::Color& color = sf::Color::Green);