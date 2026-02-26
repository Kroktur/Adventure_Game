//#include "SuperQuatTreeScene.h"
//#include <QuadTree.h>
//#include <iostream>
//#include <SFML/Graphics.hpp>
//
//#include "Cache.h"
//#include "Camera.h"
//#include "Draw.h"
//#include "Game.h"
//
//Point::Point(const sf::Vector2f& position, const float& rayon, const sf::Color& color) :m_point(rayon)
//{
//	m_point.setPosition(position);
//	m_point.setFillColor(color);
//	m_lastPosition = m_point.getPosition();
//}
//
//void Point::ProcessInput(const sf::Event& event)
//{
//}
//
//void Point::Render(sf::RenderWindow& window)
//{
//	window.draw(m_point);
//}
//
//void Point::Update(const float& deltatime)
//{
//	m_lastPosition = m_point.getPosition();
//	m_point.move({ 1, 0 });
//	
//}
//
//sf::CircleShape Point::GetShape()
//{
//	return m_point;
//}
//
//AABB Point::GetBoundingBox() const
//{
//	return AABB(Vec2f(m_point.getPosition().x - m_point.getRadius(), m_point.getPosition().y - m_point.getRadius()), Vec2f(m_point.getPosition().x + m_point.getRadius(), m_point.getPosition().y + m_point.getRadius()));
//}
//
//AABB Point::GetOldBOundingBox() const
//{
//	return AABB(Vec2f(m_lastPosition.x - m_point.getRadius(), m_lastPosition.y - m_point.getRadius()), Vec2f(m_lastPosition.x + m_point.getRadius(), m_lastPosition.y + m_point.getRadius()));
//}
//
//SuperQuatTreeScene::SuperQuatTreeScene(sf::RenderWindow* window, const float& framerate, TextureCache* texture, FontCache* font, AudioCache* audio, FileLoader* fileloader) :SceneBase(window, framerate, texture, font, audio, fileloader)
//{
//	m_quadtree = new QuadTree2{ Node2(GetCamera()->GetViewZone(),3)};
//	for (auto i = 0; i < 1000; ++i)
//	{
//		auto spawn = UseRandomSpawn().GetPosition(AABB(m_camera->GetViewZone().Amin,m_camera->GetViewZone().Amax), Vec2i(5,5));
//		Point* point =new  Point(ConvertSfml<float>(spawn.convert<float>()), UseRandomNumber().GetRandomNumber(1, 5), sf::Color{ static_cast<unsigned char>(UseRandomNumber().GetRandomNumber(1,255)) ,static_cast<unsigned char>(UseRandomNumber().GetRandomNumber(1,255)),static_cast<unsigned char>(UseRandomNumber().GetRandomNumber(1,255)) ,255 });
//		m_data.push_back(point);
//		m_quadtree->Insert(point,&m_quadtree->m_rootNode);
//	}
//	auto fn = [&](const Node2& node)
//		{
//			sf::RectangleShape rectangle;
//			rectangle.setSize(sf::Vector2f(node.Amax.x - node.Amin.x, node.Amax.y - node.Amin.y));
//			rectangle.setPosition({ node.Amin.x,node.Amin.y });
//			rectangle.setOutlineColor(sf::Color(0, 122, 0));
//			rectangle.setOutlineThickness(1.0f);
//			rectangle.setFillColor(sf::Color::Transparent);
//			m_quadTreeRender.push_back(rectangle);
//		};
//	m_quadtree->iterateLeaves(fn,m_quadtree->m_rootNode);
//}
//
//SuperQuatTreeScene::~SuperQuatTreeScene()
//{
//	for (auto i = m_data.size(); i >= 0; --i)
//	{
//		delete m_data[i];
//		m_data[i] = nullptr;
//	}
//
//}
//
//void SuperQuatTreeScene::ProcessInput(const sf::Event& event)
//{
//	for (auto& poit : m_data)
//		poit->ProcessInput(event);
//}
//
//void SuperQuatTreeScene::Render()
//{
//	for (auto& poit : m_data)
//		poit->Render(*GetCamera()->GetWindow());
//	//for (auto& rect : m_quadTreeRender)
//	//	GetCamera()->GetWindow()->draw(rect);
//
//	/*auto fn = [&](const Node2& node)
//		{
//			sf::RectangleShape rectangle;
//			rectangle.setSize(sf::Vector2f(node.Amax.x - node.Amin.x, node.Amax.y - node.Amin.y));
//			rectangle.setPosition({ node.Amin.x,node.Amin.y });
//			rectangle.setOutlineColor(sf::Color(0, 122, 0));
//			rectangle.setOutlineThickness(1.0f);
//			rectangle.setFillColor(sf::Color::Transparent);
//			m_quadTreeRender.push_back(rectangle);
//		};
//	m_quadtree->iterateLeaves(fn, m_quadtree->m_rootNode);*/
//	DrawQuadTree(GetCamera()->GetWindow(), &m_quadtree->m_rootNode);
//	for (auto& rectangle : m_rec)
//		GetCamera()->GetWindow()->draw(rectangle);
//
//
//}
//
//void SuperQuatTreeScene::Update(const float& deltatime)
//{
//	for (auto& poit : m_data)
//	{
//		poit->Update(deltatime);
//		m_quadtree->Update(poit, poit->GetOldBOundingBox());
//	}
//	m_camera->update(deltatime);
//	sf::Vector2i MousePosWindow = sf::Mouse::getPosition(*GetCamera()->GetWindow());
//	sf::Vector2f MousePosScene = GetCamera()->GetWindow()->mapPixelToCoords(MousePosWindow);
//	auto mouse = Point(MousePosScene, 1);
//
//	auto aabb = m_quadtree->Queryrange(&mouse,&m_quadtree->m_rootNode);
//
//	m_rec.clear();
//
//	for (auto& node : aabb)
//	{
//		sf::RectangleShape rectangleShape;
//		const auto width = node.get().Amax.x - node.get().Amin.x;
//		const auto height = node.get().Amax.y - node.get().Amin.y;
//		rectangleShape.setSize(sf::Vector2f{ width, height });
//		rectangleShape.setPosition(ConvertSfml(node.get().Amin));
//		rectangleShape.setOutlineColor(sf::Color::Red);
//		rectangleShape.setOutlineThickness(1.f);
//
//		// Disable the fill color
//		rectangleShape.setFillColor(sf::Color::Transparent);
//		m_rec.push_back(rectangleShape);
//	}
//
//}
//
//DEFINE_SCENE(SuperQuatTreeScene)
//
