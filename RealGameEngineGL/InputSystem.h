#ifndef INPUT_SYSTEM_H

#define INPUT_SYSTEM_H

#include"SDL.h"

#include<map>
#include<queue>

//https://www.libsdl.org/release/SDL-1.2.15/docs/html/guideinputkeyboard.html
//https://www.libsdl.org/release/SDL-1.2.15/docs/html/sdlkey.html

enum class BUTTON_EVENT
{
	UP,
	DOWN
};

enum class BUTTON_STATE
{
	UP,		/*<---*/	RELEASED,
	DOWN,	/*<---*/	PRESSED
};

struct KeyInfo
{
	BUTTON_STATE key_state = BUTTON_STATE::UP;
	Uint16 keymod = KMOD_NONE;

	KeyInfo(BUTTON_STATE key_state = BUTTON_STATE::UP, Uint16 keymod = KMOD_NONE);
};

class InputSystem
{
private:

	std::map<SDL_Keycode, KeyInfo> m_key_infos;

	std::queue<SDL_Keycode> m_up_queue;
	std::queue<SDL_Keycode> m_down_queue;

protected:

public:
	
	InputSystem();
	~InputSystem();

	static InputSystem* get();

	bool updateQueues();

	void registerKeyAction(SDL_Keycode keycode, Uint16 keymod, BUTTON_EVENT event); //action!

	bool isKeyReleased(SDL_Keycode keycode);
	bool isKeyReleased(SDL_Keycode keycode, Uint16 keymod);

	bool isKeyUp(SDL_Keycode keycode);
	bool isKeyUp(SDL_Keycode keycode, Uint16 keymod);

	bool isKeyPressed(SDL_Keycode keycode);
	bool isKeyPressed(SDL_Keycode keycode, Uint16 keymod);

	bool isKeyDown(SDL_Keycode keycode);
	bool isKeyDown(SDL_Keycode keycode, Uint16 keymod);

};

#endif // !INPUT_SYSTEM_H


