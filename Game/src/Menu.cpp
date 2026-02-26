#include "Menu.h"

#include <SFML/Graphics/RenderWindow.hpp>

#include "Cache.h"
#include "Camera.h"
#include "Game.h"
#include "GameCollision.h"
#include "Composite.h"
#include "MenuObject.h"

Vec2f GetMousePosition(sf::RenderWindow* windown)
{
	sf::Vector2i MousePosWindow = sf::Mouse::getPosition(*windown);
	sf::Vector2f MousePosScene = windown->mapPixelToCoords(MousePosWindow);
	return ConvertEngine(MousePosScene);
}

Menu::Menu(sf::RenderWindow* window, const float& framerate, TextureCache* texture, FontCache* font, AudioCache* audio, FileLoader* fileloader) :SceneBase(window, framerate, texture, font, audio,fileloader)
                                                                                                                                                 , m_root(this)
{
	m_backgroud = new sf::Sprite(GeTextureCash()->GetTexture("movie-how_to_train_your_dragon_the_hidden_world-dragon-night_fury-toothless_how_to_train_your_dragon-464659.jpeg"));
 new Cursor(&m_root);
 GetCamera()->GetWindow()->setMouseCursorVisible(false);
}

void Menu::ProcessInput(const sf::Event& event)
{

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::G))
	{
		RequestChangeScene(Game::className());
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
	{
		GetCamera()->GetWindow()->setSize({ 800,800 });
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Z))
	{
		GetCamera()->GetWindow()->setSize({ 1920,1080 });
	}
	m_root.ExecuteAction([&](IComponent<Entity>* c)->void {c->ProcessInput(event); });
}

void Menu::Render()
{
	GetCamera()->GetWindow()->draw(*m_backgroud);
	m_root.ExecuteAction([&](IComponent<Entity>* c)->void {c->Render(); });
}

void Menu::Update(const float& deltatime)
{
	m_camera->update(deltatime);
	m_root.ExecuteAction([&](IComponent<Entity>* c)->void {c->Update(deltatime); });
}

std::vector<Entity*> Menu::GetAllObject()
{
	std::vector<Entity*> result;
	auto vec = m_root.GetChildren();
	for (auto& data : vec)
		result.push_back(static_cast<Entity*>(data));
	return result;
}

DEFINE_SCENE(Menu)
