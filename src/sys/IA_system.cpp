#include "IA_system.hpp"
#include "dt/dt.hpp"

IASystem::IASystem(){}

void IASystem::update(Manentity_type& EM){
    auto update_one_entity = [&](Entity& e, CIA& cia){
        cia.dt->run(EM, e);
    };
    EM.foreach<SYSCMPs,SYSTAGs>(update_one_entity);
};