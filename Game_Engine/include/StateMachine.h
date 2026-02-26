#pragma once
#include <vector>
#include "MyMath.h"
#include "State.h"

template<typename type>
class StateMachine
{
public:
	StateMachine(IState<type>* StartingState, const size_t& sizeofStorage);
	~StateMachine();
	void handle();
	IState<type>* GetCurrentState();
	IState<type>* GetCurrentState()const;
private:
	size_t m_size;
	IState<type>* m_currentState;
	std::vector<IState<type>*> m_allState;
};

template<typename type>
StateMachine<type>::StateMachine(IState<type>* StartingState, const size_t& sizeofStorage) :m_currentState(StartingState), m_size(sizeofStorage)
{
	m_allState.push_back(m_currentState);
	ClampValue<size_t>(1, 10, m_size);
}
template<typename type>
StateMachine<type>::~StateMachine()
{
	for (std::make_signed_t<size_t> i = m_allState.size() - 1; i >= 0; --i)
	{
		delete m_allState[i];
		m_allState[i] = nullptr;
	}
}
template<typename type>
void StateMachine<type>::handle()
{
	auto state = m_currentState->NextState();
	if (state != m_currentState)
	{
		m_currentState = state;
		m_allState.push_back(state);
	}
	if (m_allState.size() >= m_size)
	{
		delete m_allState[0];
		m_allState[0] = nullptr;
		m_allState.erase(m_allState.begin());
	}
}
template<typename type>
IState<type>* StateMachine<type>::GetCurrentState()
{
	return m_currentState;
}
template<typename type>
IState<type>* StateMachine<type>::GetCurrentState() const
{
	return m_currentState;
}


bool IsKeyPressed(const sf::Keyboard::Key& key);
bool IsAllKeyPressed(const std::initializer_list<sf::Keyboard::Key>& key);
bool IsOneKeyPressed(const std::initializer_list<sf::Keyboard::Key>& key);
