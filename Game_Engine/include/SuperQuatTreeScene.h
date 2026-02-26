//#pragma once
//
//#include <functional>
//#include <SFML/Graphics/CircleShape.hpp>
//#include <SFML/Graphics/RectangleShape.hpp>
//#include <SFML/Window/Keyboard.hpp>
//
//#include "Random.h"
//#include "SceneBase.h"
//class QuadTree2;
//template<typename type>
//class QuadTree;
//class Point
//{
//public:
//    Point(const sf::Vector2f& position, const float& rayon, const sf::Color& color = sf::Color::White);
//    void ProcessInput(const sf::Event& event);
//    void Render(sf::RenderWindow& window);
//    void Update(const float& deltatime);
//    sf::CircleShape GetShape();
//    AABB GetBoundingBox() const;
//    AABB GetOldBOundingBox() const;
//private:
//    sf::CircleShape m_point;
//    sf::Vector2f m_lastPosition;
//    
//};
//
//
//class SuperQuatTreeScene : public  SceneBase
//{
//public:
//    SuperQuatTreeScene(sf::RenderWindow* window, const float& framerate, TextureCache* texture, FontCache* font, AudioCache* audio, FileLoader* fileloader);
//    ~SuperQuatTreeScene();
//    void ProcessInput(const sf::Event& event) override;
//    void Render() override;
//    void Update(const float& deltatime) override;
//    DECLARE_SCENE();
//private:
//    std::vector<Point*> m_data;
//    QuadTree2* m_quadtree;
//    std::vector<sf::RectangleShape> m_quadTreeRender;
//    std::vector<sf::RectangleShape> m_rec;
//};
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
