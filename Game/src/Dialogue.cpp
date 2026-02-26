#include "Dialogue.h"

Dialogue::~Dialogue()
{
	if (m_toWrite)
	{
		delete m_toWrite;
		m_toWrite = nullptr;
	}
	for (std::make_signed_t < size_t> i = m_info.size() - 1 ; i >= 0 ; --i)
	{
		delete m_info[i];
	}
}

void Dialogue::AddText(TextInfo* info)
{
	m_info.push_back(info);
}

void Dialogue::Update(const float& deltatime)
{
	
	if (!m_toWrite && m_info.size() == 0)
	{
		return;
	}
	SetSize(m_size);
	m_rect.setPosition(ConvertSfml(m_camera->GetPostion()) + ConvertSfml(m_offsetPosition));
	m_buble.setPosition({ m_rect.getPosition().x - m_rect.getSize().x / 2,m_rect.getPosition().y - m_rect.getSize().y / 2 });

	if (!m_toWrite)
	{
		m_toWrite = m_info[0];
		m_info.erase(m_info.begin());
		m_index.SetMaxCounter(m_toWrite->m_text.size());
		m_index.ResetBegin();
	}
	if (m_index.IsEnd())
	{
		if (m_toWrite->m_stayTime.AutoIsTimeMinToMax(deltatime))
		{
			delete m_toWrite;
			m_toWrite = nullptr;
			return;
		}
	}
	if (m_toWrite->m_cooldownSpawn.AutoIsTimeMinToMax(deltatime))
	{
		m_index.Next();
		m_toWrite->m_cooldownSpawn.ResetBegin();
	}
	std::string str;
	for (auto i = 0 ; i < m_index.GetCurrentCounter(); ++i)
	{
		str += m_toWrite->m_text[i];
	}
	m_buble.setString(str);
	m_buble.setCharacterSize(m_toWrite->m_size);
}

 void Dialogue::SetColor(const sf::Color& color, const sf::Color& outlinecolor)
{
	 m_rect.setFillColor(color);
	 m_rect.setOutlineColor(outlinecolor);
}

void Dialogue::SetOutlineChikness(const float& size)
{
	m_rect.setOutlineThickness(size);
}

void Dialogue::Render()
{
	if (!m_toWrite && m_info.size() == 0)
		return;
	m_camera->GetWindow()->draw(m_rect);
	m_camera->GetWindow()->draw(m_buble);
}

void Dialogue::SetSize(const Vec2f& size)
{
	m_size = size;
	m_rect.setSize(ConvertSfml(size));
	m_rect.setOrigin(ConvertSfml(size/2));
}

void Dialogue::SetOFFSetPosition(const Vec2f& position)
{
	m_offsetPosition = position;
}

TextInfo::TextInfo():m_size(0),m_text(""),m_color(sf::Color::White),m_cooldownSpawn(1),m_stayTime(1)
{
}

void TextInfo::SetText(const std::string& text)
{
	m_text = text;
}

void TextInfo::addText(const std::string& texttoadd)
{
	m_text += texttoadd;
}

void TextInfo::SetColor(const sf::Color& color)
{
	m_color = color;
}

void TextInfo::SetTextSize(const float& size)
{
	m_size = size;
}

void TextInfo::SetTimer(const float& cooldown, const float& timetoStay)
{
	m_cooldownSpawn.SetMaxTimer(cooldown);
	m_stayTime.SetMaxTimer(timetoStay);
}
