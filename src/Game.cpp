#include "Game.hpp"

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <ostream>

//INCLUDE ENGINE OPENGL

// INCLUDE MANAGERS
#include "engine/teosinteEngine.hpp"
//INCLUDE LEVELS
//TYPES 
#include "man/utils/types.hpp"
#include "man/utils/Timer.hpp"

// GAME STRUCT



Game::Game(){};
 // SYS STRUCT 
Sys::Sys(){
    //s_mgr = new SoundManager();
}



void Game::game_update(GLFWwindow* window, EngineGL& GL, framebuffer frameB, Manentity_type& man_e){
	
	UpdateOpenGL(window, GL, frameB);
	systems.input_sys.update(window, man_e, GL);
	systems.ia_sys.update(man_e);
	systems.phy_sys.update(man_e);
	systems.PL_sys.update(man_e,GL);
	//systems.input_sys.MoveCamera(man_e, GL);
	systems.coll_sys.update(man_e, GL, window);
	systems.rend_sys.update(man_e, GL);
	UpdateShaderPlayer(GL);
	renderLights(window,GL);
	//std::cout << GL.camera.Position.x << "  "<< GL.camera.Position.y<< "  " << GL.camera.Position.z << "\n";
	update_candil(GL,man_e);

	//GL.candilResource.setPosition(-0.5,-0.85, 0);
	renderGui(GL);
	renderskybox(GL); //RENDER SKYBOX Y AFTER RENDER UPDATES SIEMPRE LO ULTIMO Y EN ESE ORDEN
	renderinstances(GL, man_e); // IMPORTANTE    el man_e es porque no es global el candil, necesitamos su luz
	systems.rend_sys.updateinstances(man_e, GL);
	
	renderFramebuffer(frameB);
	afterRenderUpdatesOpenGL(window);
	systems.sound_sys.update(man_e, GL); 
	systems.input_sys.resetPlayerVelocity(man_e);
	
}

void Game::update_candil( EngineGL& GL, Manentity_type& man_e)
{
	auto& ent = man_e.getEntityArray()[2];
    auto& light = man_e.getEntityCMP<CPointLight>(ent);
	if(light.isOn) 
	{
		if(man_e.getEntityCMP<CHealth>(man_e.getEntityArray()[2]).health > 0)
		{
			man_e.getEntityCMP<CHealth>(man_e.getEntityArray()[2]).health -= 0.05;
		}
		else
		{
			light.setOff();
			man_e.getEntityCMP<CSound>(man_e.getEntityArray()[2]).s_mgr->setParameter("event:/Character/Fire (Oil)", "Progreso", 10 );
		}
	}
	float currenthealth = man_e.getEntityCMP<CHealth>(man_e.getEntityArray()[2]).health / 100; 
	GL.candilResource.nodeMatrix = glm::mat4(1.0f);
	GL.candilResource.Rotate(90,0,1,0);
    GL.candilResource.Rotate(-90,1,0,0);
    GL.candilResource.Scale(0.05,0.05,0.15);
	GL.candilResource.setPosition(-0.8f, -0.75f, 0.0f);
	GL.candilResource.Scale(1,1,currenthealth);
}
