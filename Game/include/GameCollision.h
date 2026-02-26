#pragma once
#include "Component.h"
#include "GameCollision.h"
#include "Player.h"
class QuadTree2;
class Menu;
class Entity;
class Game;

class GameColision
{
public:
	GameColision(Game* game, FnDispacher<Entity, Entity, std::pair<bool, Entity*>>& dispacher);
	void UpdateCollision(QuadTree2& quadtree,Player* player);
	void DestroyEntity();
private:
	Game* m_game;
	FnDispacher<Entity, Entity, std::pair<bool, Entity*>>& m_dispacher;
};

class MenuColision
{
public:
	MenuColision(Menu* game, FnDispacher<Entity, Entity, bool>& dispacher);
	void UpdateCollision();
	void DestroyEntity();
private:
	Menu* m_game;
	FnDispacher<Entity, Entity, bool>& m_dispacher;
};