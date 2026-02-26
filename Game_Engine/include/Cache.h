#pragma once
#include <vector>
#include <string>
#include <fstream>

namespace sf { class Font; }
namespace sf { class SoundBuffer; }
namespace sf { class Texture; }
namespace sf { class Sound; }

class TextureCache
{
public:
    TextureCache(const std::string& execFilePath);
    sf::Texture& GetTexture(const std::string& filename);
    void RealoadTexture();
    ~TextureCache();

private:
    struct TextureInfo
    {
        sf::Texture* texture;
        std::string path;
    };
    std::string GetAbsoluteFilepath(const std::string& filename);
    std::vector<TextureInfo> m_allTextureInfos;
    std::string m_execFilePath;
};
class AudioCache {
public:
    AudioCache(const std::string& execFilePath);
    sf::Sound& GetSound(const std::string& filename);
    ~AudioCache();

private:
    struct AudioInfo
    {
        sf::Sound* sound;
        std::string path;
        sf::SoundBuffer* buffer;
    };
    std::string GetAbsoluteFilepath(const std::string& filename);
    std::vector<AudioInfo> m_allAudioInfos;
    std::string m_execFilePath;
};
class FontCache {
public:
    FontCache(const std::string& execFilePath);
    sf::Font& GetFont(const std::string& filename);
    ~FontCache();

private:
    struct FontInfo
    {
        sf::Font* font;
        std::string path;
    };
    std::string GetAbsoluteFilepath(const std::string& filename);
    std::vector<FontInfo> m_allFontInfos;
    std::string m_execFilePath;
};
class FileLoader
{
public:
    FileLoader(const std::string& execFilePath);
    std::ifstream LoadFile(const std::string& filename);
    std::string GetAbsoluteFilepathFile(const std::string& filename);
    ~FileLoader();

private:
    std::string GetAbsoluteFilepath(const std::string& filename);
    std::string m_execFilePath;
};