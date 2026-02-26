#pragma once

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Sprite.hpp>

#include "Collision.h"
#include "SceneBase.h"

Vec2f GetMousePosition(sf::RenderWindow* windown);


class GameColision;

class Menu : public  SceneBase
{
public:
	Menu(sf::RenderWindow* window, const float& framerate, TextureCache* texture, FontCache* font, AudioCache* audio, FileLoader* fileloader);
	void ProcessInput(const sf::Event& event) override;
	void Render() override;
	void Update(const float& deltatime) override;
	std::vector<Entity*> GetAllObject();
	DECLARE_SCENE();
private:
	
	sf::Sprite* m_backgroud;
	Root<Entity, Menu> m_root;
	std::unique_ptr<GameColision> m_collider;
	FnDispacher<Entity, Entity, bool> m_dispacher;
};
