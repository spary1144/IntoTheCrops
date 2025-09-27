#include "St_Manager.hpp"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <iostream>
//#include <utility>


#include "St_Game.hpp"
#include "St_Intro.hpp"

St_Manager::St_Manager()
{   
    currentselected  = 0;
    this->isRemoving = false;
    lvls.load_lvl_1(GE, game.systems, GL);
    game.systems.coll_sys.initCollisions(GE);

}

void St_Manager::addState(state_id STID, bool isreplacing)
{
    this->isAdding=true;
    this->isReplacing=isreplacing;
    switch(STID)
    {
        case GAME: 
        {
            newState = state(state_id::GAME);
            break; 
        }
        case INTRO: 
        {
            newState = state(state_id::INTRO);
            break;

        }
        case MENU: 
        {
            newState = state(state_id::MENU);
            break;

        }
        case OPTIONS: 
        {
            
            break;
        }
        case DEATH: 
        {
            newState = state(state_id::DEATH);
            break;
        }
    }
}

void St_Manager::RemoveState() //se ha pasado codigo de process stat changes aqui
{
    this->states.pop(); //pop en las pilas para el de arriba

        if(!this->states.empty())
        {
            //this->states.top()->resume();
            //this->states.top()->Resume();

        }
}


void St_Manager::ProcessStateChanges()
{
    if(this->isAdding)
    {
        if(!this->states.empty())
        {
            if(this->isReplacing)
            {
                this->states.pop(); //eliminamos y reemplazamos
            }
            else
            {
                //this->states.top()->Pause();
            }

        }
        this->states.push(this->newState);
        //this->states.top()->Init();
        this->isAdding = false;
    }
}

void St_Manager::UpdateEngine(GLFWwindow* window){   
    switch(states.top().type){
        case state_id::INTRO: 
        {   
            St_Intro st_intro;
            st_intro.run(window, GL, frameB); 
            //((St_Intro *) states.top())->run(window, GL, frameB);

            if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            {
                //game.endManNSys();
                glfwSetWindowSize(window, 1920,1080);
                glfwSetWindowShouldClose(window, true);
                //RemoveState();
            }

            if(glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
            {
                initRaton(window);
                game.systems.rend_sys.initinstances(GE, GL);
                addState(state_id::GAME,true); 
                
            }
            
            break;

        }
        case state_id::GAME:
        {
            St_Game st_Game;
            st_Game.run();
            //((St_Game *) states.top())->run();
            game.game_update(window, GL, frameB, GE);

            if(glfwGetKey(window, GLFW_KEY_K) == GLFW_PRESS)
            {
                    addState(state_id::INTRO,false);
                    //RemoveState();
            }

            if(glfwGetKey(window, GLFW_KEY_TAB) == GLFW_PRESS)
            {
                addState(state_id::MENU,false);
            }


            if (GE.getEntityCMP<CHealth>(GE.getEntityArray()[0]).health <= 0){
                addState(state_id::DEATH,false);
            }

            auto update_lvl = [&](Entity& e, CIDLvl& cidlvl){
                if(cidlvl.changed != 0){
                    cidlvl.changed = 0;
                    switch (cidlvl.lvlid)
                    {
                    case 1:
                        //std::cout << "No vamo pal lvl 1\n";
                        lvls.clearLevel(GE, game.systems, GL);
                        lvls.load_lvl_1(GE, game.systems, GL);
                        game.systems.rend_sys.initinstances(GE, GL);
                        game.systems.coll_sys.initCollisions(GE);
                        lvls.checkStatus_lvl1(GE, GL);
                        //game.initSystems(); 
                        break;

                    case 2:
                        //std::cout << "No vamo pal lvl 2\n";
                        lvls.clearLevel(GE, game.systems, GL);
                        lvls.load_lvl_2(GE, game.systems, GL);
                        game.systems.rend_sys.initinstances(GE, GL);
                        game.systems.coll_sys.initCollisions(GE);
                        //game.initSystems();
                        break;
                        //...
                    default:
                        break;
                    }

                    //std::cout << unsigned(cidlvl.changed) << "\n";
                }
            };
	        GE.foreach<Typelist<CIDLvl>, Typelist<>>(update_lvl);

            /*
            if (((St_Intro *) states.top())->HandleInputIntro(engine.GetWindow()))
            { 
                if(((St_Intro *) states.top())->selected==0)
                { // nueva partida
                    juego->play(); // Reproduccion/Pausa de música
                    menu->pause();
                    AddState(this->GAME,true);
                }
                else
                {
                    if(((St_Intro *) states.top())->selected==1)
                    {
                        juego->play();// Reproduccion/Pausa de música
                        menu->pause();
                        AddState(this->GAME,true);                            
                        engine.cargarPlayer(); // Cargar el jugador desde el archivo de guardado
                        
                    }else
                    {
                        //esto esta vacion porque la ventana se cierra al instante desde el handler
                    }
                    
                }
            }
            engine.RenderInicio(((St_Intro *) states.top())->selected);
            */
            break;
        }
        case state_id::OPTIONS: 
        {   
            /*
            if(((St_Menu *) states.top())->HandleInputMenu(engine.GetWindow()))
            {
                if(((St_Menu *) states.top())->selected==0)
                { //continuar borra el estado menu
                    RemoveState(); 
                    juego->play();
                    menu->pause();
                }
                else
                { // salir a inicio borra y superpone el estado inicio
                    engine.guardar();


                    RemoveState();
                    AddState(this->INTRO,true);
                }
            }
            engine.RenderMenu(((St_Menu *) states.top())->selected); */
            break;
        }
        case state_id::MENU:
            {
                
                UpdateOpenGL(window, GL, frameB);
                GL.Guishader.use();
                
                
                for(uint8_t i = 0 ; (uint8_t)i < GE.getInventory().size(); ++i){
                    if(i < 3)
                    {
                        auto& ent = GE.getInventory()[i];
                        if(ent->hasComponent<CPng>()){
                            auto& png = GE.getEntityCMP<CPng>(*ent);
                            png.icono.setPosition(-0.70,0.55*(i-1.15),0);
                            png.icono.Draw(GL.Guishader);
                            if(i == currentselected){
                                GL.candilResource.setPosition(-0.70,0.55*(i-1.15),0);
                                GL.candilResource.Draw(GL.Guishader);
                            }
                        }
                    }
                    
                } GL.inventario.Draw(GL.Guishader);

                renderFramebuffer(frameB);
                afterRenderUpdatesOpenGL(window);
                
                if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS){
                    std::cout << "bajo a " << currentselected << "\n";
                    RemoveState();
                }
                
                if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS){

                    if(currentselected>0)
                    {
                        currentselected--;
                        std::cout << "bajo a " << currentselected << "\n";
                    }
                }

                if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS){
                    if(currentselected<2)
                    {
                        currentselected++;
                        std::cout << "subo a " << currentselected << "\n";
                    }
                }
            /*
            if(((St_Options *) states.top())->HandleInputOptions(engine.GetWindow()))
            {
                if(((St_Options *) states.top())->selected==0)
                { //continuar borra el estado menu
                    juego->play();// Reproduccion/Pausa de música
                    menu->pause();
                    AddState(this->GAME,true);                            
                    engine.cargarPlayer();
                }
                else
                {
                    AddState(this->INTRO,true);
                }
            }
            engine.RenderMenuDeath(((St_Options *) states.top())->selected); */
            break;
            }

            case DEATH: 

            UpdateOpenGL(window, GL, frameB);
            GL.Guishader.use();
            GL.death.Draw(GL.Guishader);

            if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            {
                //game.endManNSys();
                glfwSetWindowShouldClose(window, true);
            }

            renderFramebuffer(frameB);
            afterRenderUpdatesOpenGL(window);
            break;


    }
}