#include "InputSystem.h"

#include<iostream>

InputSystem::InputSystem()
{
}

InputSystem::~InputSystem()
{
}

InputSystem* InputSystem::get()
{
	static auto instance = InputSystem{};
	return &instance;
}

bool InputSystem::updateQueues() //TODO CONFLICTS?
{
	while (!m_up_queue.empty())
	{
		auto q = m_up_queue.front();
		m_up_queue.pop();

		m_key_infos[q].key_state = BUTTON_STATE::UP;
	}
	while (!m_down_queue.empty())
	{
		auto q = m_down_queue.front();
		m_down_queue.pop();

		m_key_infos[q].key_state = BUTTON_STATE::DOWN;
	}

	return true;
}

void InputSystem::registerKeyAction(SDL_Keycode keycode, Uint16 keymod, BUTTON_EVENT event) //?
{
	auto& key_info = m_key_infos[keycode];
	key_info.keymod = keymod;

	switch (event)
	{
	case BUTTON_EVENT::UP:
	{
		if(key_info.key_state != BUTTON_STATE::UP) //somehow?
			key_info.key_state = BUTTON_STATE::RELEASED;

		m_up_queue.push(keycode);

		break;
	}
	case BUTTON_EVENT::DOWN:
	{
		if (key_info.key_state != BUTTON_STATE::DOWN) //somehow?
			key_info.key_state = BUTTON_STATE::PRESSED;

		m_down_queue.push(keycode);

		break;
	}
	default:
	{
		break;
	}
	}
}

bool InputSystem::isKeyReleased(SDL_Keycode keycode)
{
	auto &key_info = m_key_infos[keycode];
	return (key_info.key_state == BUTTON_STATE::RELEASED);
}

bool InputSystem::isKeyReleased(SDL_Keycode keycode, Uint16 keymod)
{
	auto& key_info = m_key_infos[keycode];
	return (key_info.key_state == BUTTON_STATE::RELEASED) || (key_info.keymod & keymod);
}

bool InputSystem::isKeyUp(SDL_Keycode keycode)
{
	auto& key_info = m_key_infos[keycode];
	return (key_info.key_state == BUTTON_STATE::RELEASED || key_info.key_state == BUTTON_STATE::UP);
}

bool InputSystem::isKeyUp(SDL_Keycode keycode, Uint16 keymod)
{
	auto& key_info = m_key_infos[keycode];
	return (key_info.key_state == BUTTON_STATE::RELEASED || key_info.key_state == BUTTON_STATE::UP) || (key_info.keymod & keymod);
}

bool InputSystem::isKeyPressed(SDL_Keycode keycode)
{
	auto& key_info = m_key_infos[keycode];
	return (key_info.key_state == BUTTON_STATE::PRESSED);
}

bool InputSystem::isKeyPressed(SDL_Keycode keycode, Uint16 keymod)
{
	auto& key_info = m_key_infos[keycode];
	return (key_info.key_state == BUTTON_STATE::PRESSED) || (key_info.keymod & keymod);
}

bool InputSystem::isKeyDown(SDL_Keycode keycode)
{
	auto& key_info = m_key_infos[keycode];
	return (key_info.key_state == BUTTON_STATE::PRESSED || key_info.key_state == BUTTON_STATE::DOWN);
}

bool InputSystem::isKeyDown(SDL_Keycode keycode, Uint16 keymod)
{
	auto& key_info = m_key_infos[keycode];
	return (key_info.key_state == BUTTON_STATE::PRESSED || key_info.key_state == BUTTON_STATE::DOWN) || (key_info.keymod & keymod);
}

KeyInfo::KeyInfo(BUTTON_STATE key_state, Uint16 keymod) :
	key_state(key_state),
	keymod(keymod)
{
}
