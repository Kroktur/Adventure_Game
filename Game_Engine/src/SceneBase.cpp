#include "SceneBase.h"
#include "Camera.h"
SceneBase::SceneBase(sf::RenderWindow* window, const float& framerate, TextureCache* texture, FontCache* font, AudioCache* audio, FileLoader* fileloader)
	:m_camera(std::make_unique<Camera>(window))
	, m_framerate(sf::seconds(1 / framerate))
	, m_texture(texture)
	, m_font(font)
	, m_audio(audio)
	,m_fileLoader(fileloader)
,m_changeNeeded(false)
,m_nextScene("")
{
}

SceneBase::~SceneBase()
{
}

void SceneBase::RequestChangeScene(const std::string& name)
{
	m_changeNeeded = true;
	m_nextScene = name;
}

bool SceneBase::ChangeRequest() const
{
	return m_changeNeeded;
}

std::string SceneBase::GetNextScene() 
{
	if (!m_changeNeeded)
		throw std::runtime_error("No change nessecary");
	auto result = m_nextScene;
	m_changeNeeded = false;
	m_nextScene = "";
	return result;
}

Camera* SceneBase::GetCamera()
{
	return m_camera.get();
}

Camera* SceneBase::GetCamera() const
{
	return m_camera.get();
}

sf::Time SceneBase::GetRefreshTime() const
{ return m_framerate; }

TextureCache* SceneBase::GeTextureCash()
{
	return m_texture;
}

const TextureCache* SceneBase::GeTextureCash() const
{
	return m_texture;
}

FontCache* SceneBase::GeFontCash()
{
	return m_font;
}

const FontCache* SceneBase::GeFontCash() const
{
	return m_font;
}

AudioCache* SceneBase::GeSoundCash()
{
	return m_audio;
}

const AudioCache* SceneBase::GeSoundCash() const
{
	return m_audio;
}

FileLoader* SceneBase::GetFileLoader()
{
	return m_fileLoader;
}

const FileLoader* SceneBase::GetFileLoader() const
{
	return m_fileLoader;
}
