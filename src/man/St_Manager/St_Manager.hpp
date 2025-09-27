#pragma once
#include <stack>
#include "state.hpp"
#include "../../Game.hpp"
#include "../../engine/teosinteEngine.hpp"

#include "../../Levels.hpp"

#include "../utils/types.hpp"

enum state_id
{
	GAME,
	INTRO,
	MENU,
	OPTIONS,
    DEATH
};

class St_Manager{
    
    public: 
    std::stack<state> states;
    state newState;
    bool isRemoving;    
    bool isAdding;
    bool isReplacing;
    Manentity_type GE{};
    EngineGL GL {};
    Game game{};
    Levels lvls{};
	framebuffer frameB{};
    int currentselected;
    St_Manager();
    void addState(state_id STID, bool isreplacing);
    void RemoveState();
    void ProcessStateChanges();
    void UpdateEngine(GLFWwindow* window);
   
    

    private: 
        //Almacenamiento de states
        //std::stack<state*> states;

};