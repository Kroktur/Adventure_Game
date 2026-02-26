#include "StateMachine.h"

bool IsKeyPressed(const sf::Keyboard::Key& key)
{
	if (sf::Keyboard::isKeyPressed(key))
	{
		return true;
	}
	return false;
}

bool IsAllKeyPressed(const std::initializer_list<sf::Keyboard::Key>& key)
{
	for (auto actualkey : key)
	{
		if (!sf::Keyboard::isKeyPressed(actualkey))
		{
			return false;
		}
	}
	return true;
}

bool IsOneKeyPressed(const std::initializer_list<sf::Keyboard::Key>& key)
{
	for (auto actualkey : key)
	{
		if (sf::Keyboard::isKeyPressed(actualkey))
		{
			return true;
		}
	}
	return false;
}
