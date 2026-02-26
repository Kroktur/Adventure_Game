#pragma once
#include "Entity.h"
#include "Composite.h"
class Cursor : public ILeaf<Entity>
{
public:
	DECLARE_ENTITY()
	Cursor(IComposite<Entity>* owner);
	void Update(const float& deltatime) override;
	void ProcessInput(const sf::Event& event) override;
	void Render() override;
	bool IsClicking();
private:
	bool m_isClicking;
};

//template<typename type,typename SceneType>
//class TextWidget : public ILeaf<Entity> {
//public:
//    DECLARE_ENTITY()
//    TextWidget(IComposite<Entity>* parent, const sf::Vector2f& size, const sf::Vector2f& screenPosDiff,
//        const std::string& title, const type& text, sf::Font& font);
//    void AdjustTextPosition(const sf::Vector2f& position);
//    void SetTextSize(const unsigned int& size);
//    void SetTextColor(const sf::Color& color);
//    void SetTextOutlineSize(const unsigned int& size);
//    void SetTextOutlineColor(const sf::Color& color);
//    void Update(const float& deltatime) override;
//    void Render() override;
//
//private:
//    type m_showingText;
//    sf::Font& m_font;
//    Vec2f m_pos;
//    sf::Vector2f m_textPosition;
//    sf::Text m_text;
//    std::string m_title;
//};
//
//template <typename type, typename SceneType>
//TextWidget<type, SceneType>::TextWidget(IComposite<Entity>* parent, const sf::Vector2f& size,
//	const sf::Vector2f& screenPosDiff, const std::string& title, const type& text, sf::Font& font) : ILeaf(parent), m_showingText(text), m_font(font), m_textPosition(sf::Vector2f(0, 0)),
//    m_text(font), m_title(title)
//{
//    m_pos = GetRoot<SceneType>()->GetScene()->GetCamera()->GetPosition();
//}

