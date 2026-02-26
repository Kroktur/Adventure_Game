#pragma once
#include "Camera.h"
#include "Timer.h"
#include "SFML/Graphics.hpp"

class TextInfo;

class Dialogue
{
public:
	Dialogue(Camera* camera, sf::Font& font) :m_camera(camera), m_index(0, 0), m_toWrite(nullptr), m_buble(font), m_offsetPosition(Vec2f{}),m_size(Vec2f{}) { m_rect.setFillColor(sf::Color::Black); }
	~Dialogue();
	void AddText(TextInfo* info);
	void Update(const float& deltatime);
	void Render();
	void SetSize(const Vec2f& m_size);
	void SetOFFSetPosition(const Vec2f& position);
	void SetColor(const sf::Color& color,const sf::Color& outlinecolor = sf::Color::White);
	void SetOutlineChikness(const float& size);
private:
	Camera* m_camera;
	std::vector<TextInfo*> m_info;
	Counter<int> m_index;
	TextInfo* m_toWrite;
private:
	sf::Text m_buble;
	Vec2f m_offsetPosition;
	Vec2f m_size;
	sf::RectangleShape m_rect;
};



class TextInfo
{
public:
	friend Dialogue;
	TextInfo();
	void SetText(const std::string& text);
	void addText(const std::string& texttoadd);
	void SetColor(const sf::Color& color);
	void SetTextSize(const float& size);
	void SetTimer(const float& cooldown, const float& timetoStay);
private:
	std::string m_text;
	sf::Color m_color;
	float m_size;
	Timer m_cooldownSpawn;
	Timer m_stayTime;
};
