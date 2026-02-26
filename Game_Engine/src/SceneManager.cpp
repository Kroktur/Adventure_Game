
#include "Cache.h"
#include "SceneBase.h"
#include "SceneManager.h"

#include <SFML/Graphics/ConvexShape.hpp>

#include "SFML/Window/Event.hpp"
SceneManager::SceneManager(const std::string& execFilePath, const size_t& width, const size_t& height, const std::string& title, const sf::State& style) :
	m_window(std::make_unique < sf::RenderWindow>(sf::VideoMode(sf::Vector2u(width, height))
		, title, style))
	, m_currentScene(nullptr)
	, m_texture(std::make_unique <TextureCache>(execFilePath))
	, m_audio(std::make_unique <AudioCache>(execFilePath))
	, m_font(std::make_unique<FontCache>(execFilePath))
	, m_file(std::make_unique<FileLoader>(execFilePath))
{
}
SceneManager::~SceneManager()
{
	m_scene.clear();
}
void SceneManager::Exe()
{
	//const sf::Clock clock;
	//const sf::Clock spawnClock;
	//float previous = clock.getElapsedTime().asSeconds();
	//auto lag = 0.0;

	//while (m_window->isOpen())
	//{
	//	const float current = clock.getElapsedTime().asMilliseconds();
	//	const auto elapsed = current - previous;
	//	previous = current;
	//	lag += elapsed;

	//	m_window->clear();

	//	ChangeScene();

	//	//Event
	//	while (std::optional<sf::Event> event = m_window->pollEvent())
	//	{
	//		if (event->is<sf::Event::Closed>())
	//			m_window->close();

	//		m_currentScene->ProcessInput(*event);
	//	}
	//	//update
	//	while (m_currentScene->GetRefreshTime().asMilliseconds() > 0.0
	//		&& lag >= m_currentScene->GetRefreshTime().asMilliseconds())
	//	{
	//		m_currentScene->Update(m_currentScene->GetRefreshTime().asSeconds());
	//		lag -= m_currentScene->GetRefreshTime().asMilliseconds();
	//	}

	//	//Render
	//	m_currentScene->Render();
	//	m_window->display();
	//}




	const sf::Clock clock;
	const sf::Clock spawnClock;
	float startSpawn = spawnClock.getElapsedTime().asMilliseconds();
	float previous = clock.getElapsedTime().asMilliseconds();
	auto lag = 0.0;

	int counter = 0;
	while (m_window->isOpen())
	{
	

		const float current = clock.getElapsedTime().asMilliseconds();
		const auto elapsed = current - previous;
		previous = current;
		lag += elapsed;
		m_window->clear();

		ChangeScene();

		while (std::optional<sf::Event> event = m_window->pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				m_window->close();

			m_currentScene->ProcessInput(*event);
		}

		auto refreshtime = m_currentScene->GetRefreshTime().asSeconds();
		while (m_currentScene->GetRefreshTime().asMilliseconds() > 0.0
			&& lag >= m_currentScene->GetRefreshTime().asMilliseconds())
		{
			m_currentScene->Update(refreshtime);
			lag -= m_currentScene->GetRefreshTime().asMilliseconds();
			++counter;
		}

		m_currentScene->Render();
		m_window->display();
	}
}
void SceneManager::AddScene(std::unique_ptr<SceneBase> scene, const bool& first)
{
	auto name = scene->GetSceneType();
	auto it = m_scene.find(name);
	if (it != m_scene.end())
		throw std::runtime_error("key already register");
	m_scene[name] = std::move(scene);
	if (first)
		m_currentScene = m_scene[name].get();

}

void SceneManager::ChangeScene()
{
	if (!m_currentScene->ChangeRequest())
		return;
	auto it = m_scene.find(m_currentScene->GetNextScene());
	if (it == m_scene.end())
		throw std::runtime_error("key not register");
	m_currentScene = it->second.get();
}

sf::RenderWindow* SceneManager::GetWindow()
{
	return m_window.get();
}
const sf::RenderWindow* SceneManager::GetWindow() const
{
	return m_window.get();
}
TextureCache* SceneManager::GeTextureCash()
{
	return m_texture.get();
}
const TextureCache* SceneManager::GeTextureCash() const
{
	return m_texture.get();
}
FontCache* SceneManager::GeFontCash()
{
	return m_font.get();
}
const FontCache* SceneManager::GeFontCash() const
{
	return m_font.get();
}
AudioCache* SceneManager::GeSoundCash()
{
	return m_audio.get();
}
const AudioCache* SceneManager::GeSoundCash() const
{
	return m_audio.get();
}

FileLoader* SceneManager::GetFileLoader()
{
	return m_file.get();
}

const FileLoader* SceneManager::GetFileLoader() const
{
	return m_file.get();
}
