#pragma once
#include "man/utils/types.hpp"

struct Sys;
struct EngineGL; 
struct Levels{

    void clearLevel(Manentity_type& man_e, Sys& systems, EngineGL& GL);

    void load_lvl_1(Manentity_type& man_e, Sys& systems, EngineGL& GL);
    void checkStatus_lvl1(Manentity_type& man_e, EngineGL& GL);
    void InitSoundsLvl_1(SoundManager& );
    void load_lvl_2(Manentity_type& man_e, Sys& systems, EngineGL& GL);
    void InitSoundsLvl_2(SoundManager& );
    void load_lvl_3(Manentity_type& man_e, Sys& systems, EngineGL& GL); 
    void InitSoundsLvl_3(SoundManager& ); 
    void load_lvl_4(Manentity_type& man_e, Sys& systems, EngineGL& GL); 
    void InitSoundsLvl_4(SoundManager& );
    void load_lvl_5(Manentity_type& man_e, Sys& systems, EngineGL& GL); 
    void InitSoundsLvl_5(SoundManager& );

    //.
    //.
    //.    
};