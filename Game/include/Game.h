#pragma once

#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include "Dialogue.h"
#include "Composite.h"
#include "Entity.h"
#include "GameCollision.h"
#include "MapReader.h"
#include "Player.h"
#include "QuadTree.h"
#include "TileMap.h"
#include "SceneBase.h"
#include "Shape.h"



class Game : public  SceneBase
{
public:
	Game(sf::RenderWindow* window, const float& framerate, TextureCache* texture, FontCache* font, AudioCache* audio, FileLoader* fileloader);
	void ProcessInput(const sf::Event& event) override;
	void Render() override;
	void Update(const float& deltatime) override;
	std::vector<Entity*> GetAllObject();

	DECLARE_SCENE()
	
private:
	Root<Entity, Game> m_root;
	Dialogue m_testtext;
	std::unique_ptr<GameColision> m_collider;
	FnDispacher<Entity, Entity, std::pair<bool, Entity*>> m_dispacher;

	std::unique_ptr<Player> m_player;

	void initDispacher();

	TileMap* m_tilemap;

	QuadTree2 m_quadtree;
};

