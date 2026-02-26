#pragma once

#include <stdexcept>
template <typename type = int>
class Counter {
public:
    Counter(const type& min, const type& max);
    type GetCurrentCounter() const;
    type GetMinCounter() const;
    type GetMaxCounter() const;
    void SetMinCounter(const type& val);
    void SetMaxCounter(const type& val);
    void SetCurrentCounter(const type& val);
    void Next();
    void Previous();
    void ResetBegin();
    void ResetEnd();
    bool IsEnd() const;
    bool IsBegin() const;
    type GetAutoCounterMinToMax();
    type GetAutoCounterMaxToMin();
    type GetCounterMinToMax(const type& min, const type& max);
    type GetCounterMaxToMin(const type& min, const type& max);
    bool AutoIsTimeMinToMax();
    bool AutoIsTimeMaxToMin();
    bool IsTimeMinToMax(const type& min, const type& max);
    bool IsTimeMaxToMin(const type& min, const type& max);
    void Increment(const type& add);
    void Decrement(const type& remove);
private:
    void VerifyMax();
    void VerifyMin();
    void VerifyMax(const type& max);
    void VerifyMin(const type& min);

    type m_maxCounter;
    type m_minCounter; 
    type m_currentCounter;
};

template <typename type>
Counter<type>::Counter(const type& min, const type& max): m_maxCounter(max), m_minCounter(min), m_currentCounter(min)
{}

template <typename type>
type Counter<type>::GetCurrentCounter() const
{ return m_currentCounter; }

template <typename type>
type Counter<type>::GetMinCounter() const
{ return m_minCounter; }

template <typename type>
type Counter<type>::GetMaxCounter() const
{ return m_maxCounter; }

template <typename type>
void Counter<type>::SetMinCounter(const type& val)
{
	m_minCounter = val;
	VerifyMin();
}

template <typename type>
void Counter<type>::SetMaxCounter(const type& val)
{
	m_maxCounter = val;
	VerifyMax();
}

template <typename type>
void Counter<type>::SetCurrentCounter(const type& val)
{
	m_currentCounter = val;
	VerifyMax();
	VerifyMax();
}

template <typename type>
void Counter<type>::Next()
{
	++m_currentCounter;
	VerifyMax();
}

template <typename type>
void Counter<type>::Previous()
{
	--m_currentCounter;
	VerifyMin();
}

template <typename type>
void Counter<type>::ResetBegin()
{ m_currentCounter = m_minCounter; }

template <typename type>
void Counter<type>::ResetEnd()
{ m_currentCounter = m_maxCounter; }

template <typename type>
bool Counter<type>::IsEnd() const
{ return m_currentCounter >= m_maxCounter; }

template <typename type>
bool Counter<type>::IsBegin() const
{ return m_currentCounter <= m_minCounter; }

template <typename type>
type Counter<type>::GetAutoCounterMinToMax()
{
	VerifyMax();
	VerifyMin();
	type tmp = m_currentCounter;
	if (IsEnd())
		ResetBegin();
	else 
		Next();
	return tmp;
}

template <typename type>
type Counter<type>::GetAutoCounterMaxToMin()
{
	VerifyMax();
	VerifyMin();
	type tmp = m_currentCounter;
	IsBegin() ? ResetEnd() : Previous();
	return tmp;
}

template <typename type>
type Counter<type>::GetCounterMinToMax(const type& min, const type& max)
{
	if (min < m_minCounter || max > m_maxCounter)
		throw std::out_of_range("Counter: Range out of bounds.");

	VerifyMin(min);
	VerifyMax(max);

	type tmp = m_currentCounter;
	m_currentCounter = (m_currentCounter >= max) ? min : m_currentCounter + 1;
	return tmp;
}

template <typename type>
type Counter<type>::GetCounterMaxToMin(const type& min, const type& max)
{
	if (min < m_minCounter || max > m_maxCounter)
		throw std::out_of_range("Counter: Range out of bounds.");

	VerifyMin(min);
	VerifyMax(max);

	type tmp = m_currentCounter;
	m_currentCounter = (m_currentCounter <= min) ? max : m_currentCounter - 1;
	return tmp;
}

template <typename type>
bool Counter<type>::AutoIsTimeMinToMax()
{
	VerifyMin();
	VerifyMax();
	if (IsEnd()) {
		ResetBegin();
		return true;
	}
	Next();
	return false;
}

template <typename type>
bool Counter<type>::AutoIsTimeMaxToMin()
{
	VerifyMin();
	VerifyMax();
	if (IsBegin()) {
		ResetEnd();
		return true;
	}
	Previous();
	return false;
}

template <typename type>
bool Counter<type>::IsTimeMinToMax(const type& min, const type& max)
{
	if (min < m_minCounter || max > m_maxCounter)
		throw std::out_of_range("Counter: Range out of bounds.");

	VerifyMin(min);
	VerifyMax(max);
	if (m_currentCounter >= max) {
		m_currentCounter = min;
		return true;
	}
	Next();
	return false;
}

template <typename type>
bool Counter<type>::IsTimeMaxToMin(const type& min, const type& max)
{
	if (min < m_minCounter || max > m_maxCounter)
		throw std::out_of_range("Counter: Range out of bounds.");

	VerifyMin(min);
	VerifyMax(max);
	if (m_currentCounter <= min) {
		m_currentCounter = max;
		return true;
	}
	Previous();
	return false;
}

template <typename type>
void Counter<type>::Increment(const type& add)
{
	m_currentCounter += add;
	VerifyMax();
}

template <typename type>
void Counter<type>::Decrement(const type& remove)
{
	m_currentCounter -= remove;
	VerifyMin();
}

template <typename type>
void Counter<type>::VerifyMax()
{
	if (m_currentCounter > m_maxCounter)
		m_currentCounter = m_maxCounter;
}

template <typename type>
void Counter<type>::VerifyMin()
{
	if (m_currentCounter < m_minCounter)
		m_currentCounter = m_minCounter;
}

template <typename type>
void Counter<type>::VerifyMax(const type& max)
{
	if (m_currentCounter > max)
		m_currentCounter = max;
}

template <typename type>
void Counter<type>::VerifyMin(const type& min)
{
	if (m_currentCounter < min)
		m_currentCounter = min;
}
