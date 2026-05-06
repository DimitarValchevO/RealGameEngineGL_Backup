//#define SDL_MAIN_HANDLED

//#include<SDL.h>

#include "GL_INCLUDES.h"

#include "DisplayManagement.h"

int main(int argc, char** argv)
{
    if(!DisplayManagement::get()->createDisplay()) return -1;

    if(!DisplayManagement::get()->updateDisplay()) return -1;

    if(!DisplayManagement::get()->destroyDisplay()) return -1;

    return 0;
}
