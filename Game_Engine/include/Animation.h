#pragma once

#include "MyMath.h"
#include "Timer.h"
#include "functional"
template<typename texturetype>
class SpriteManager {
public:
	SpriteManager();
    SpriteManager(texturetype& SpriteSheet, const Vec2u& spriteSheetSize,const Vec2u& deadZoneSize, const Vec2u& numberOfFrame);
    Rect<int> getFrame(const unsigned int& index) const;
	texturetype& GetTexture();
	Vec2u GetSpriteSheetSize() const;
	Vec2u GetOneFrameSize() const;
	Vec2u GetDeadZoneSize() const;
	Vec2u GetNumberRowAndCol() const;
	void Reset(texturetype& SpriteSheet, const Vec2u& spriteSheetSize, const Vec2u& deadZoneSize, const Vec2u& numberOfFrame);
private:
	const unsigned int getMaxIndex() const;
	texturetype* m_SpriteSheet;
	Vec2u m_spriteSheetSize;
	Vec2u m_spriteFrameSize;
	Vec2u m_deadZoneSize;
	Vec2u m_numberOfFrame;
};

template<typename texturetype>
class AnimSprite {
public:
	AnimSprite(SpriteManager<texturetype>* spritesheet, Timer timer, const unsigned int& Start, const unsigned int& End, const bool& limitedIteration = false);

	template<typename Shapetype>
	void InitSprite(Shapetype* shape, const std::function<void(Shapetype*, texturetype&, const Rect<int>&)>& init);
	template<typename Shapetype>
	void UpdateSprite(Shapetype* shape, const float& deltaTime, const std::function<void(Shapetype*, const Rect<int>&)>& update);

	void SetIteration(const unsigned int& maxIteration);
	void SetIteration(const bool& activateIteration);
	void SetMinMax(const unsigned int& min, const unsigned int& max);
	void SetMaxTimer(const float& seconds);
	bool ActionEnd();
	float GetMaxTimer();
	void Reset(SpriteManager<texturetype>* spritesheet, Timer timer, const unsigned int& Start, const unsigned int& End, const bool& limitedIteration = false);
	const float GetMaxTimer() const;

private:
	template<typename Shapetype>
    void LimitedUpdateSprite(Shapetype* shape, const float& deltaTime, const std::function<void(Shapetype*, const Rect<int>&)>& fn);
    SpriteManager<texturetype>* m_SpriteSheet;
    Timer m_timer;
    Counter<unsigned int> m_counter;
    Counter<unsigned int> m_iteration;
    bool m_limitedIteration;
};
template<typename texturetype>
AnimSprite<texturetype>::AnimSprite(SpriteManager<texturetype>* spritesheet, Timer timer, const unsigned int& Start, const unsigned int& End, const bool& limitediteration) :m_SpriteSheet(spritesheet), m_counter(Start, End), m_timer(timer), m_iteration(0, 1), m_limitedIteration(limitediteration)
{

}
template<typename texturetype>
template<typename Shapetype>
void AnimSprite<texturetype>::InitSprite(Shapetype* shape, const std::function<void(Shapetype*, texturetype&, const Rect<int>&)>& init)
{
	init(shape, m_SpriteSheet->GetTexture(), m_SpriteSheet->getFrame(m_counter.GetMinCounter()));
}
template<typename texturetype>
template<typename Shapetype>
void AnimSprite<texturetype>::UpdateSprite(Shapetype* shape, const float& deltatime, const std::function<void(Shapetype*, const Rect<int>&)>& fn)
{
	if (m_limitedIteration)
	{
		this->LimitedUpdateSprite(shape, deltatime, fn);
		return;
	}
	if (!m_timer.AutoIsTimeMinToMax(deltatime))
		return;
	
	fn(shape, m_SpriteSheet->getFrame(m_counter.GetAutoCounterMinToMax()));
}
template<typename texturetype>
void AnimSprite<texturetype>::SetIteration(const  unsigned int& MaxIteration)
{
	m_iteration.SetMaxCounter(MaxIteration);

}
template<typename texturetype>
void AnimSprite<texturetype>::SetIteration(const bool& activateiteration)
{
	m_limitedIteration = activateiteration;
}
template<typename texturetype>
void AnimSprite<texturetype>::SetMinMax(const unsigned int& min, const unsigned int& max)
{
	m_counter.SetMaxCounter(max);
	m_counter.SetMinCounter(min);
}
template<typename texturetype>
void AnimSprite<texturetype>::SetMaxTimer(const float& second)
{
	m_timer.SetMaxTimer(second);
}
template<typename texturetype>
bool AnimSprite<texturetype>::ActionEnd()
{
	return m_iteration.IsEnd();
}
template<typename texturetype>
float AnimSprite<texturetype>::GetMaxTimer()
{
	return m_timer.GetMaxTimer();
}
template<typename texturetype>
void  AnimSprite<texturetype>::Reset(SpriteManager<texturetype>* spritesheet, Timer timer, const unsigned int& Start,
	const unsigned int& End, const bool& limitediteration)
{
	m_SpriteSheet = spritesheet;
	m_timer = timer;
	m_counter.SetMinCounter(Start);
	m_counter.SetMaxCounter(End);
	m_limitedIteration = limitediteration;
}
template<typename texturetype>
const float AnimSprite<texturetype>::GetMaxTimer() const
{
	return m_timer.GetMaxTimer();
}

template<typename texturetype>
template<typename shapetype>
void AnimSprite<texturetype>::LimitedUpdateSprite(shapetype* shape, const float& deltatime, const std::function<void(shapetype*, const Rect<int>&)>& fn)
{
	if (!m_timer.AutoIsTimeMinToMax(deltatime))
		return;
	if (m_iteration.IsEnd())
		return;
	auto curent = m_counter.GetAutoCounterMinToMax();
	fn(shape, m_SpriteSheet->getFrame(curent));
	if (curent >= m_counter.GetMaxCounter())
		m_iteration.Next();

}


template <typename texturetype>
SpriteManager<texturetype>::SpriteManager():m_SpriteSheet(nullptr),m_spriteSheetSize(Vec2u{}),m_spriteFrameSize(Vec2u{}),m_deadZoneSize(Vec2u{}),m_numberOfFrame(Vec2u{})
{
}

template<typename texturetype>
SpriteManager<texturetype>::SpriteManager(texturetype& SpriteSheet, const Vec2u& spriteSheetSize, const Vec2u& deadZoneSize, const Vec2u& numberOfFrame) :
	m_SpriteSheet(&SpriteSheet)
	, m_spriteSheetSize(spriteSheetSize)
	, m_deadZoneSize(deadZoneSize)
	, m_numberOfFrame(numberOfFrame)
	, m_spriteFrameSize(Vec2u(0, 0))
{
	if (numberOfFrame.x == 0 || numberOfFrame.y == 0)
		throw std::runtime_error("Can not divide by 0");

	m_spriteFrameSize.x = (m_spriteSheetSize.x - m_numberOfFrame.x * m_deadZoneSize.x) / m_numberOfFrame.x;
	m_spriteFrameSize.y = (m_spriteSheetSize.y - m_numberOfFrame.y * m_deadZoneSize.y) / m_numberOfFrame.y;
}

template<typename texturetype>
Rect<int> SpriteManager<texturetype>::getFrame(const unsigned int& index) const
{
	if (index > getMaxIndex())
		throw std::out_of_range("out of range");

	auto realindex = index - 1;

	auto row = realindex / m_numberOfFrame.x;
	auto col = realindex % m_numberOfFrame.x;

	auto x = col * (m_spriteFrameSize.x + m_deadZoneSize.x);
	auto y = row * (m_spriteFrameSize.y + m_deadZoneSize.y);

	return Rect<int>(Vec2i(x, y), Vec2i(m_spriteFrameSize.x, m_spriteFrameSize.y));
}

template<typename texturetype>
texturetype& SpriteManager<texturetype>::GetTexture()
{
	return *m_SpriteSheet;
}
template<typename texturetype>
Vec2u SpriteManager<texturetype>::GetSpriteSheetSize() const
{
	return m_spriteSheetSize;
}
template<typename texturetype>
Vec2u SpriteManager<texturetype>::GetOneFrameSize() const
{
	return m_spriteFrameSize;
}
template<typename texturetype>
Vec2u SpriteManager<texturetype>::GetDeadZoneSize() const
{
	return m_deadZoneSize;
}
template<typename texturetype>
Vec2u SpriteManager<texturetype>::GetNumberRowAndCol() const
{
	return m_numberOfFrame;
}
template<typename texturetype>
void SpriteManager<texturetype>::Reset(texturetype& SpriteSheet, const Vec2u& spriteSheetSize,
	const Vec2u& deadZoneSize, const Vec2u& numberOfFrame)
{
	if (numberOfFrame.x == 0 || numberOfFrame.y == 0)
		throw std::runtime_error("Can not divide by 0");

	m_deadZoneSize = deadZoneSize;
	m_spriteSheetSize = spriteSheetSize;
	m_numberOfFrame = numberOfFrame;
	m_SpriteSheet = &SpriteSheet;
	m_spriteFrameSize.x = (m_spriteSheetSize.x - m_numberOfFrame.x * m_deadZoneSize.x) / m_numberOfFrame.x;
	m_spriteFrameSize.y = (m_spriteSheetSize.y - m_numberOfFrame.y * m_deadZoneSize.y) / m_numberOfFrame.y;
}
template<typename texturetype>
const  unsigned int   SpriteManager<texturetype>::getMaxIndex() const
{
	return m_numberOfFrame.x * m_numberOfFrame.y;
}

