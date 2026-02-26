#pragma once
#include <memory>
#include <SFML/System/Time.hpp>
#include <string>

#include "Composite.h"
#include "Entity.h"
class AudioCache;
class FontCache;
class TextureCache;
class Camera;
class FileLoader;
namespace sf
{
	class Event;
	class RenderWindow;
}

class SceneBase
{
public:
	SceneBase(sf::RenderWindow* window, const float& framerate, TextureCache* texture, FontCache* font, AudioCache* audio, FileLoader* fileloader);
	~SceneBase();
	virtual void ProcessInput(const sf::Event& event) = 0;
	virtual void Update(const float& deltatime) = 0;
	virtual void Render() = 0;
	virtual std::string GetSceneType() const = 0;
	void RequestChangeScene(const std::string& name);
	bool ChangeRequest()const;
	std::string GetNextScene();

	Camera* GetCamera();
	Camera* GetCamera()const;

	sf::Time GetRefreshTime() const;
	TextureCache* GeTextureCash();
	const TextureCache* GeTextureCash() const;
	FontCache* GeFontCash();
	const FontCache* GeFontCash() const;
	AudioCache* GeSoundCash();
	const AudioCache* GeSoundCash() const;
	FileLoader* GetFileLoader();
	const FileLoader* GetFileLoader() const;


protected:
	sf::Time m_framerate;
	std::unique_ptr<Camera> m_camera;
	TextureCache* m_texture;
	FontCache* m_font;
	AudioCache* m_audio;
	FileLoader* m_fileLoader;
private:
	bool m_changeNeeded;
	std::string m_nextScene;
};
#define DECLARE_SCENE()\
std::string GetSceneType() const override;\
static std::string className();

#define DEFINE_SCENE(ClassName)\
std::string ClassName::GetSceneType() const{ return className();}\
std::string ClassName::className(){return #ClassName;}
