#include "Game.h"

#include <iostream>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>

#include "Cache.h"
#include "Camera.h"
#include "CollisionEntity.h"
#include "Composite.h"
#include "Draw.h"
#include "Entity.h"
#include "Menu.h"
#include "Physics.h"
#include "Player.h"
#include "Shape.h"
#include "Player.h"
#include "GameCollision.h"
#include "Component.h"
#include "TileEntity.h"
#include "MapReader.h"
#include "TileMap.h"
std::pair < bool, Entity* > applyCollision(Player& p, Player& t)
{
	return { false,nullptr };
}
std::pair < bool, Entity* > applyCollision(TileCollide& p, TileCollide& t)
{
	return { false,nullptr };
}
std::pair < bool, Entity* > applyCollision(Tile& p, Tile& t)
{
	return { false,nullptr };
}

std::pair < bool, Entity* > applyCollision(Player& p, TileCollide& t)
{
	return { true,&p };
}
std::pair < bool, Entity* > applyCollision(Player& p, Tile& t)
{
	return { false,nullptr };
}

std::pair < bool, Entity* > applyCollision(TileCollide& p, Tile& t)
{
	return { false,nullptr };
}

Game::Game(sf::RenderWindow* window, const float& framerate, TextureCache* texture, FontCache* font, AudioCache* audio, FileLoader* fileloader) :SceneBase(window, framerate, texture, font, audio, fileloader)
                                                                                                                                                 ,m_root(this)
                                                                                                                                                 , m_testtext(m_camera.get(),font->GetFont("DungeonFont.ttf"))
	, m_quadtree(Node2{ AABB{Vec2f{-100,-100},Vec2f{1629,1000}},5 })
{
	m_collider = std::make_unique<GameColision>(this, m_dispacher);
	m_testtext.SetSize(Vec2f(800, 100));
	m_testtext.SetOutlineChikness(5);
	m_testtext.SetOFFSetPosition({ 0,200 });


	
	initDispacher();
	auto text = new TextInfo();
	text->SetTextSize(30);
	text->SetColor(sf::Color::White);
	text->SetText("Hello Nova, welcome to the 'Working Without Noa' realm.\nYour task is to find Noah and bring him back to reality.\nYour first task is to escape this room. Good luck!");
	text->SetTimer(0.05, 6);
	m_testtext.AddText(text);
	MapReader reader;
	auto map = reader.LoadMap("first_room.json", GeTextureCash(), GetFileLoader());
	m_tilemap = map;
	TileInfoReader tileReader(m_tilemap);
	tileReader.Load(m_root);
	m_player = std::make_unique<Player>(&m_root);
	m_camera->SetTarget(m_player.get()->GetShape());
	m_camera->SetZoom(0.5);
auto allobj = GetAllObject();
	for (auto& obj : allobj)
	{
		m_quadtree.Insert(obj, &m_quadtree.m_rootNode);
	}
}

 
std::vector < Entity*> Game::GetAllObject()
{
	std::vector<Entity*> result;
	auto vec = m_root.GetChildren();
	for (auto& data : vec)
		result.push_back(static_cast<Entity*>(data));
	return result;
}


void Game::ProcessInput(const sf::Event& event)
{
	m_root.ExecuteAction([&](IComponent<Entity>* c)->void {c->ProcessInput(event); });
}

void Game::Render()
{
	m_root.ExecuteAction([&](IComponent<Entity>* c)->void {c->Render(); });


	
	m_testtext.Render();
}

void Game::Update(const float& deltatime)
{
	auto bbox = AABB::Transform(m_player->GetEntityLastPosition(), static_cast<Rectangle*>(m_player->GetShape())->GetSize());
	m_quadtree.Update(m_player.get(), bbox);
	m_root.ExecuteAction([&](IComponent<Entity>* c)->void {c->Update(deltatime); });
	m_camera->update(deltatime);
	m_testtext.Update(deltatime);
	m_collider->UpdateCollision(m_quadtree,m_player.get());
	/*m_collider->DestroyEntity();*/
}

DEFINE_SCENE(Game)

void Game::initDispacher()
{
	m_dispacher.add < Tile, Tile,applyCollision, false>();
	m_dispacher.add < Player, Player, applyCollision, false>();
	m_dispacher.add < TileCollide, TileCollide, applyCollision, false>();

	m_dispacher.add < Player, Tile, applyCollision, true>();
	m_dispacher.add < Player, TileCollide, applyCollision, true>();
	m_dispacher.add < TileCollide, Tile, applyCollision, true>();
}
