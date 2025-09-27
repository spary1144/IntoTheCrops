#pragma once
#include "state.hpp"
#include <cstdint>
struct St_Game : state
{   
    
    St_Game() noexcept;
    ~St_Game()=default;

	void run();

    private:
    uint8_t currentlevel;
};
