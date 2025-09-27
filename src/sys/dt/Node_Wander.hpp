#pragma once

#include <iostream>
#include <glm/vec3.hpp>
#include "Node.hpp"

//								TREE STRUCTURE v2.0
//					Left branches = Yes |  Right branches = No
//                      
//                        (    The node you're in    )
//                                  
//                                                  
//	       							See Player
//	       									
//	       					candil on?		(Wander) 
//	       					      
//	       				stand by    in range?
//	       									
//	       						Attack		Chase
//
//

struct Node_Wander : Node{
	Node_Wander() noexcept {};

	void runoent(Manentity_type &EM, Entity& e) noexcept {
		
		auto& phy	 = EM.getEntityCMP<CPhysics>(e);
		auto& cia	 = EM.getEntityCMP<CIA>(e);
 
 		if(cia.current >= cia.tot_patrol)
		 	cia.current = 0; 

		auto const& target = cia.targets[cia.current];
		if(target == cia.invalid){
			cia.current = 0; 
			return;
		}

		glm::vec3 const distance{ target.x - phy.x  , 0  ,  target.z - phy.z }; 
		float value = length(distance.x, distance.x, distance.z, distance.z);
		//std::cout << distance.x << "//" <<  distance.z  << "\n";
		//std::cout << distance.x << "//" <<  distance.z  << "\n";
		//std::cout << distance.length() << "\n";

		if(value < cia.arrival_radius)
			++cia.current; 
			
		phy.vx = glm::normalize(distance).x * 0.024;
		phy.vz = glm::normalize(distance).z  * 0.024;

		//std::cout << value << "\n";
		//std::cout << phy.vx << " " << phy.vz << "\n";
		//std::cout << unsigned(cia.current) << "\n";
		//std::cout << phy.x << "//" << phy.z <<"\n";
	}
	
	void run(Manentity_type& EM, Entity& e) noexcept override{
		
		auto& phy = EM.getEntityCMP<CPhysics>(e);

		phy.vx = 0;
		phy.vz = 0;
		runoent(EM, e);
		//por el momento el enemigo está estático
		//world->enemy->setPatrol(); 
	}
};