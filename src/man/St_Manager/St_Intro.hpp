#pragma once

#include "state.hpp"
#define GLFW_INCLUDE_NONE
struct EngineGL;
struct GLFWwindow;
struct framebuffer;

struct St_Intro : state
{
    St_Intro() noexcept;

    void init();

    ~St_Intro()=default;
	void run(GLFWwindow* window, EngineGL& GL, framebuffer frameB);

};
