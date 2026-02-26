#include "Timer.h"

#include <stdexcept>

Timer::Timer(const float& max) :m_maxTimer(max), m_minTimer(0), m_currentTimer(0)
{}

float Timer::GetCurrentTimer()
{
	return m_currentTimer;
}

const float Timer::GetCurrentTimer() const
{
	return m_currentTimer;
}

float Timer::GetMinTimer()
{
	return m_minTimer;
}

const float Timer::GetMinTimer() const
{
	return m_minTimer;
}

float Timer::GetMaxTimer()
{
	return m_maxTimer;
}

const float Timer::GetMaxTimer() const
{
	return m_maxTimer;
}

void Timer::SetMinTimer(const float& val)
{
	m_minTimer = val;
	VerifyMin();
}

void Timer::SetMaxTimer(const float& val)
{
	m_maxTimer = val;
	VerifyMax();
}

void Timer::Next(const float& deltatime)
{
	m_currentTimer += deltatime;
	VerifyMax();
}

void Timer::Previous(const float& deltatime)
{
	m_currentTimer -= deltatime;
	VerifyMin();
}

void Timer::ResetBegin()
{
	m_currentTimer = m_minTimer;
}

void Timer::ResetEnd()
{
	m_currentTimer = m_maxTimer;
}

bool Timer::IsEnd()
{
	if (m_currentTimer >= m_maxTimer)
		return true;
	return false;
}

bool Timer::IsBegin()
{
	if (m_currentTimer <= m_minTimer)
		return true;
	return false;
}

float Timer::GetAutoTimerMinToMax(const float& deltatime)
{
	VerifyMin();
	VerifyMax();
	auto tmp = m_currentTimer;
	if (IsEnd())
		ResetBegin();
	else
		Next(deltatime);
	return tmp;
}

float Timer::GetAutoTimerMaxToMin(const float& deltatime)
{
	VerifyMin();
	VerifyMax();
	auto tmp = m_currentTimer;
	if (IsBegin())
		ResetEnd();
	else
		Previous(deltatime);
	return tmp;
}

float Timer::GetTimerMinToMax(const float& min, const float& max, const float& deltatime)
{

	if (min < m_minTimer || max > m_maxTimer)
		throw std::out_of_range("out of range");

	VerifyMin(min);
	VerifyMax(max);
	auto tmp = m_currentTimer;
	if (m_currentTimer >= max)
		m_currentTimer = min;
	else
		Next(deltatime);
	return tmp;
}

float Timer::GetTimerMaxToMin(const float& min, const float& max, const float& deltatime)
{

	if (min < m_minTimer || max > m_maxTimer)
		throw std::out_of_range("out of range");

	VerifyMin(min);
	VerifyMax(max);
	auto tmp = m_currentTimer;
	if (m_currentTimer <= min)
		m_currentTimer = max;
	else
		Previous(deltatime);
	return tmp;
}

bool Timer::AutoIsTimeMinToMax(const float& deltatime)
{
	VerifyMin();
	VerifyMax();
	if (IsEnd())
	{
		ResetBegin();
		return true;
	}
	Next(deltatime);
	return false;
}

bool Timer::AutoIsTimeMaxToMin(const float& deltatime)
{
	VerifyMin();
	VerifyMax();

	if (IsBegin())
	{
		ResetEnd();
		return true;
	}
	Previous(deltatime);
	return false;
}

bool Timer::IsTimeMinToMax(const float& min, const float& max, const float& deltatime)
{
	if (min < m_minTimer || max > m_maxTimer)
		throw std::out_of_range("out of range");

	VerifyMin(min);
	VerifyMax(max);

	if (m_currentTimer >= max)
	{
		m_currentTimer = min;
		return true;
	}
	Next(deltatime);
	return false;
}

bool Timer::IsTimeMaxToMin(const float& min, const float& max, const float& deltatime)
{
	if (min < m_minTimer || max > m_maxTimer)
		throw std::out_of_range("out of range");

	VerifyMin(min);
	VerifyMax(max);

	if (m_currentTimer <= min)
	{
		m_currentTimer = max;
		return true;
	}
	Previous(deltatime);
	return false;
}

void Timer::Increment(const float& add, const float& deltatime)
{
	m_currentTimer += add * deltatime;
}

void Timer::Decrement(const float& remove, const float& deltatime)
{
	m_currentTimer -= remove * deltatime;
}

void Timer::VerifyMax()
{
	if (m_currentTimer > m_maxTimer)
		m_currentTimer = m_maxTimer;
}

void Timer::VerifyMin()
{
	if (m_currentTimer < m_minTimer)
		m_currentTimer = m_minTimer;
}

void Timer::VerifyMax(const float& max)
{
	if (m_currentTimer > max)
		m_currentTimer = max;
}

void Timer::VerifyMin(const float& min)
{
	if (m_currentTimer < min)
		m_currentTimer = min;
}
