#pragma once

namespace sf
{
	class Event;
}
template<typename typeState>
class IState
{
public:
	IState(typeState* owner);
	virtual ~IState() = default;
	IState* NextState();
	
	void SetState( IState* state);

	virtual void ProcessInput(const sf::Event& event) = 0;
	virtual void Physics(const float& deltatime) = 0;
	virtual void Update(const float& deltatime) = 0;

protected:
	typeState* m_owner;
private:
	IState* m_NextState;
};

template <typename typeState>
IState<typeState>::IState(typeState* owner):m_NextState(nullptr),m_owner(owner)
{

}

template <typename typeState>
IState<typeState>* IState<typeState>::NextState()
{
	if (m_NextState)
		return m_NextState;
	return this;
}

template <typename typeState>
void IState<typeState>::SetState( IState* state)
{
	if (m_NextState)
		delete m_NextState;
	m_NextState = state;
}

