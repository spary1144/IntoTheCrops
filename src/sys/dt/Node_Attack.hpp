#pragma once

#include <iostream>
#include "Node.hpp"

//								TREE STRUCTURE v2.0
//					Left branches = Yes |  Right branches = No
//                      
//                        (    The node you're in    )
//                                  
//                                                  
//	       							See Player
//	       									
//	       					candil on?		Wander
//	       					      
//	       				stand by    in range?
//	       									
//	       						(Attack)		Chase
//
//


struct Node_Attack : Node{
	Node_Attack() noexcept{};
	
	void run(Manentity_type& EM, Entity& e) noexcept override{
		//std::cout << "I'm Node_Attack! (leaf)\n";

		std::cout << "I ATTACK!!\n";
		EM.getEntityCMP<CPhysics>(e).vx = 0;
		EM.getEntityCMP<CPhysics>(e).vz = 0;
		
		auto& player = EM.getEntityArray()[0];
		auto& salute = EM.getEntityCMP<CHealth>(player);
		salute.health -= 0.7;
		std::cout<< "player health: "<< salute.health<< "\n";

		//molaría que cuando ataque se eche un poco hacia atrás 
		
	}
};