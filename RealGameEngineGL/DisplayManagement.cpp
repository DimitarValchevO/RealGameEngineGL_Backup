#include "DisplayManagement.h"

#include "ApplicationManagement.h"
#include "InputSystem.h"

#include <SDL.h>
#include <SDL_image.h>

DisplayManagement::DisplayManagement() : 
    m_resize_callback(), 
    m_sdl_glcontext(), 
    m_window()
{
}

DisplayManagement::~DisplayManagement()
{
}

DisplayManagement* DisplayManagement::get()
{
	static auto instance = DisplayManagement{};
	return &instance;
}

bool DisplayManagement::createDisplay()
{
    /* Initialize the library */
    if (::SDL_Init(SDL_INIT_EVERYTHING) < 0)
        return false;

    ::SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    ::SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    ::SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    ::SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);

    /* Create a windowed mode window and its OpenGL context */
    m_window = ::SDL_CreateWindow(TITLE.c_str(), 200, 200, WIDTH, HEIGHT, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE); //https://wiki.libsdl.org/SDL3/SDL_WindowFlags
    m_sdl_glcontext = ::SDL_GL_CreateContext(m_window);

    ::glewExperimental = GL_TRUE;

    if (::glewInit() != GLEW_OK)
    {
        return false;
    }

    ::glViewport(0, 0, WIDTH, HEIGHT);

    m_resize_callback = resizeDisplay;

    //SDL_image
    ::IMG_Init(IMG_INIT_PNG);

    //::SDL_EnableKeyRepeat(0, 0);
    ApplicationManagement::get()->setup();

	return true;
}

bool DisplayManagement::updateDisplay()
{
    auto window_event = SDL_Event{ 0 };
    bool flag = true;

    /* Loop until the user closes the window */
    while (flag)
    {
        InputSystem::get()->updateQueues();

        if (::SDL_PollEvent(&window_event))
        {
            switch (window_event.type)
            {
            case SDL_KEYDOWN:
            {
                InputSystem::get()->registerKeyAction(window_event.key.keysym.sym, window_event.key.keysym.mod, BUTTON_EVENT::DOWN);
                
                break;
            }
            case SDL_KEYUP:
            {
                InputSystem::get()->registerKeyAction(window_event.key.keysym.sym, window_event.key.keysym.mod, BUTTON_EVENT::UP);

                break;
            }
            case SDL_QUIT:
            {
                flag = false;
                break;
            }
            case SDL_WINDOWEVENT:
            {
                switch (window_event.window.event)
                {
                case SDL_WINDOWEVENT_RESIZED:
                {
                    m_resize_callback(m_window, window_event.window.data1, window_event.window.data2, DISPLAY_INFO);
                    break;
                }
                default:
                {
                    break;
                }
                }
                break;
            }           
            default:
            {
                break;
            }    
            }
        }

        if (!flag) break;

        /* Render here */
        ApplicationManagement::get()->update();

        ::SDL_GL_SwapWindow(m_window);
    }

	return true;
}

bool DisplayManagement::destroyDisplay()
{
    ApplicationManagement::get()->cleanup();

    //SDL
    ::IMG_Quit();

    ::SDL_GL_DeleteContext(m_sdl_glcontext);
    ::SDL_DestroyWindow(m_window);

    ::SDL_Quit();

	return true;
}

SDL_Window* DisplayManagement::getWindow()
{
    return m_window;
}

SDL_GLContext DisplayManagement::getSDL_GLContext()
{
    return m_sdl_glcontext;
}

void DisplayManagement::resizeDisplay(SDL_Window* window, GLsizei width, GLsizei height, DisplayInfo& display_info)
{
    ::glViewport(0, 0, width, height);

    //Renderer info
    display_info.width = width;
    display_info.height = height;
    display_info.resized.push(true);
}

DisplayInfo::DisplayInfo(GLsizei width, GLsizei height, const std::queue<bool>& resized) :
    width(width),
    height(height),
    resized(resized)
{
}
