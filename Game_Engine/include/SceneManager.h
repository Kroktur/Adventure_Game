#pragma once
#include <map>
#include<string>
#include <vector>
#include "SFML/Graphics/RenderWindow.hpp"
class TextureCache;
class FontCache;
class AudioCache;
class ISceneBase;
class TextureCache;
class FontCache;
class AudioCache;
class FileLoader;
class SceneBase;

class SceneManager {
public:
    SceneManager(const std::string& execFilePath, const size_t& width, const size_t& height, const std::string& title, const sf::State& style = sf::State::Windowed);
    ~SceneManager();
    void Exe();
    void AddScene(std::unique_ptr<SceneBase> scene, const bool& first = false);
    void ChangeScene();
    sf::RenderWindow* GetWindow();
    const sf::RenderWindow* GetWindow() const;

    TextureCache* GeTextureCash();
    const TextureCache* GeTextureCash() const;

    FontCache* GeFontCash();
    const FontCache* GeFontCash() const;

    AudioCache* GeSoundCash();
    const AudioCache* GeSoundCash() const;

    FileLoader* GetFileLoader();
    const FileLoader* GetFileLoader() const;
private:
    std::unique_ptr<sf::RenderWindow> m_window;
    std::map<std::string ,std::unique_ptr<SceneBase>> m_scene;
    SceneBase* m_currentScene;
    std::unique_ptr < TextureCache> m_texture;
    std::unique_ptr < FontCache> m_font;
    std::unique_ptr < AudioCache> m_audio;
    std::unique_ptr<FileLoader> m_file;
};
