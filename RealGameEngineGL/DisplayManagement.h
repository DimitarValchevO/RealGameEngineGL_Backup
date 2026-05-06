#ifndef DISPLAY_MANAGEMENT_H

#define DISPLAY_MANAGEMENT_H

#include "GL_INCLUDES.h"

#include<string>
#include<queue>

struct DisplayInfo
{
	GLsizei width;
	GLsizei height;
	std::queue<bool> resized;

	DisplayInfo(GLsizei width, GLsizei height, const std::queue<bool>& resized = {});

};

class DisplayManagement
{
private:
	
	const GLsizei WIDTH = 1280;
	const GLsizei HEIGHT = 720;
	const GLuint FPS_CAP = 120;
	const std::string TITLE = "TITLE";

	SDL_Window* m_window;
	SDL_GLContext m_sdl_glcontext;

	void (*m_resize_callback)(SDL_Window* window, GLsizei width, GLsizei height, DisplayInfo& display_info);

protected:

public:

	DisplayInfo DISPLAY_INFO{ WIDTH, HEIGHT, std::queue<bool>{} };

	DisplayManagement();
	~DisplayManagement();

	static DisplayManagement* get();

	SDL_Window* getWindow();
	SDL_GLContext getSDL_GLContext();

	bool createDisplay();
	bool updateDisplay();
	bool destroyDisplay();

	static void resizeDisplay(SDL_Window* window, GLsizei width, GLsizei height, DisplayInfo& display_info);

};

#endif // !DISPLAY_MANAGEMENT_H



