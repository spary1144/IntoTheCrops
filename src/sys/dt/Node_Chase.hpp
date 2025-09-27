#pragma once

#include <iostream>
#include <algorithm>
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
//	       						Attack		(Chase)
//
//

struct Node_Chase : Node{
	Node_Chase() noexcept{};


	void run(Manentity_type& EM, Entity& e) noexcept override{
		std::cout << "I'm Node_Chase! (leaf)\n";

		auto& player  		= EM.getEntityArray()[0];
		auto& cphyplayer	= EM.getEntityCMP<CPhysics>(player);

		auto& cia 	   		= EM.getEntityCMP<CIA>(e);
		auto& cphyia   		= EM.getEntityCMP<CPhysics>(e);  
		
	

/*		
		cphyia.vx = (cphyplayer.x - cphyia.x)*0.005;
		cphyia.vz = (cphyplayer.z - cphyia.z)*0.005;
		
		

		//Steer calculates the movement forces isntead of flat velocity
		float const max_vel = cia.max_vel;

		glm::vec3 dvel {EM.getEntityCMP<CPhysics>(player).x - EM.getEntityCMP<CPhysics>(e).x ,0 
					,   EM.getEntityCMP<CPhysics>(player).z - EM.getEntityCMP<CPhysics>(e).z };
		

		
		dvel = glm::normalize(dvel) * max_vel; 
		
		glm::vec3 steer { dvel.x - cphyia.vx, 0, dvel.z - cphyia.vz }; 

		cphyia.vx += steer.x * (1/60);
		cphyia.vz += steer.z * (1/60);
*/
		//Velocity depending on distance of the player
/*
		float dist = distance(cphyia.x, cphyplayer.x, cphyia.z, cphyplayer.z);
		if( dist < 5 ){
			cphyia.vx -= (1/120);
			cphyia.vz -= (1/120);
		}
*/		
		//std::cout << EM.getEntityCMP<CPhysics>(e).vx << "  "  << EM.getEntityCMP<CPhysics>(e).vz << "\n";

	}
};