#include "St_Intro.hpp"

#include <GLFW/glfw3.h>
#include <iostream>

#include "../../engine/teosinteEngine.hpp"
St_Intro::St_Intro() noexcept{}

void St_Intro::init(){}


void St_Intro::run(GLFWwindow* window, EngineGL& GL, framebuffer frameB)
{   
    UpdateOpenGL(window, GL, frameB);
    GL.Guishader.use();
    GL.plano.Draw(GL.Guishader);
    renderFramebuffer(frameB);
    afterRenderUpdatesOpenGL(window);
    
    if(glfwGetKey(window, GLFW_KEY_K) == GLFW_PRESS){
        //std::cout << "le doy a la K en intro" << "\n";
    }
}