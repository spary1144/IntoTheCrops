
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <iostream>

//
#include "man/St_Manager/St_Manager.hpp"

//TIMER
#include "man/utils/Timer.hpp"

#include "myImGui.hpp"

template<typename T>
void seetype(T){std::cout<< __PRETTY_FUNCTION__ << "\n"; }

int main(){
	
	//IMGUI
	
	// Setup Dear ImGui context

	//Control de los FPS del juego (veces que se actualizan los sistemas)
	/*
				  1/fps
	*/
	uint8_t fps = 1/60;
	teo_time::Timer timer;

	GLFWwindow* window;
	window = startEngine();

	myImGui GUI;
	GUI.init(window); 
	

	St_Manager state_manager;
	state_manager.addState(state_id::INTRO, false);
	
	while(!glfwWindowShouldClose(window)){
		//IMGUI
		//pollevents checkea los input
		glfwPollEvents();
		//GUI.newFrame();
		//GUI.createWindow1();

		//
		if(timer.getElapsedTime().count() >= fps){
			timer.setTimer();
			state_manager.ProcessStateChanges();
			state_manager.UpdateEngine(window);
			//este no hace falta
			timer.getElapsedTime();
		}

		//GUI.Render(window);
		//glfwSwapBuffers(window);

	}
	
	glfwDestroyWindow(window);
	glfwTerminate();
	return 0;
}
