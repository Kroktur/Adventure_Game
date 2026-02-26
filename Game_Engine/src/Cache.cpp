
#include "Cache.h"
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Audio/SoundBuffer.hpp>
#include <SFML/Audio/Sound.hpp>
#include <SFML/Graphics/Font.hpp>
#include <filesystem>
#include <SFML/Graphics/Image.hpp>
TextureCache::TextureCache(const std::string& execFilePath) : m_execFilePath(execFilePath)
{
}

TextureCache::~TextureCache()
{
    for (auto& textureInfo : m_allTextureInfos)
        delete textureInfo.texture;
    m_allTextureInfos.clear();
}

std::string TextureCache::GetAbsoluteFilepath(const std::string& filename)
{
    std::filesystem::path execFilePath(m_execFilePath);
    auto filepath = execFilePath.parent_path().parent_path().parent_path().parent_path().parent_path() / "Ressources" / "Sprite" / std::filesystem::path(filename);
    return filepath.string();
}

sf::Texture& TextureCache::GetTexture(const std::string& filename)
{
    std::string path = GetAbsoluteFilepath(filename);
    for (auto& texture : m_allTextureInfos)
    {
        if (texture.path == path)
            return *texture.texture;
    }
    TextureInfo ti;
    ti.path = path;
    ti.texture = new sf::Texture;
    ti.texture->loadFromFile(path);
    m_allTextureInfos.push_back(ti);
    return *ti.texture;
}

void TextureCache::RealoadTexture()
{
    sf::Image defaultImage;
    defaultImage.resize({ 64, 64 },sf::Color::White);

    for (auto& texture : m_allTextureInfos)
    {
        if (!texture.texture->loadFromFile(texture.path))
            texture.texture->loadFromImage(defaultImage);
    }
}

AudioCache::AudioCache(const std::string& execFilePath) : m_execFilePath(execFilePath)
{
}

AudioCache::~AudioCache()
{
    for (auto& audioinfo : m_allAudioInfos)
    {
        delete audioinfo.sound;
        delete audioinfo.buffer;
    }
    m_allAudioInfos.clear();
}

std::string AudioCache::GetAbsoluteFilepath(const std::string& filename)
{
    std::filesystem::path execFilePath(m_execFilePath);
    auto filepath = execFilePath.parent_path().parent_path().parent_path().parent_path().parent_path() / "Ressources" / "Sound" / std::filesystem::path(filename);
    return filepath.string();
}

sf::Sound& AudioCache::GetSound(const std::string& filename)
{
    std::string path = GetAbsoluteFilepath(filename);
    for (auto& audio : m_allAudioInfos)
    {
        if (audio.path == path)
            return *audio.sound;
    }
    AudioInfo ti;
    ti.path = path;
    ti.buffer = new sf::SoundBuffer;
    ti.buffer->loadFromFile(path);
    ti.sound = new sf::Sound(*ti.buffer);
    m_allAudioInfos.push_back(ti);
    return *ti.sound;
}

FontCache::FontCache(const std::string& execFilePath) : m_execFilePath(execFilePath)
{
}

FontCache::~FontCache()
{
    for (auto& fontinfo : m_allFontInfos)
    {
        delete fontinfo.font;

    }
    m_allFontInfos.clear();
}

std::string FontCache::GetAbsoluteFilepath(const std::string& filename)
{
    std::filesystem::path execFilePath(m_execFilePath);
    auto filepath = execFilePath.parent_path().parent_path().parent_path().parent_path().parent_path() / "Ressources" / "Font" / std::filesystem::path(filename);
    return filepath.string();
}

sf::Font& FontCache::GetFont(const std::string& filename)
{
    std::string path = GetAbsoluteFilepath(filename);
    for (auto& audio : m_allFontInfos)
    {
        if (audio.path == path)
            return *audio.font;
    }
    FontInfo ti;
    ti.path = path;
    ti.font = new sf::Font;
    ti.font->openFromFile(ti.path);
    m_allFontInfos.push_back(ti);
    return *ti.font;
}

FileLoader::FileLoader(const std::string& execFilePath) : m_execFilePath(execFilePath)
{
}

FileLoader::~FileLoader()
{
}

std::string FileLoader::GetAbsoluteFilepath(const std::string& filename)
{
    std::filesystem::path execFilePath(m_execFilePath);
    auto filepath = execFilePath.parent_path().parent_path().parent_path().parent_path().parent_path() / "Properties" / std::filesystem::path(filename);
    return filepath.string();
}

std::ifstream FileLoader::LoadFile(const std::string& filename)
{
    std::string path = GetAbsoluteFilepath(filename);
    std::ifstream file(path);
    return file;
}

std::string FileLoader::GetAbsoluteFilepathFile(const std::string& filename)
{
    return GetAbsoluteFilepath(filename);
}
