#include "Collision_system.hpp"
#include "../engine/teosinteEngine.hpp"
#include "../man/SoundManager.hpp"
#include "../Levels.hpp"
#include "../man/St_Manager/St_Manager.hpp"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

void Collision_System::initCollisions(Manentity_type& EM){
    Point bb_helper_min{};
    Point bb_helper_max{};
    Point bb_helper_init_min{};
    Point bb_helper_init_max{};
    auto update_one_entity = [&](Entity& e, CCollision& c, CRenderGL& r, CPhysics& phy){
        //std::cout << "Entidad iniciada : " << e.getID() << "\n"; 
        for (int i = 0; i < (int)r.modelMatrix.meshes.size(); ++i){
            for (int j= 1; j < (int)r.modelMatrix.meshes[i].vertices.size(); ++j){
                auto& V = r.modelMatrix.meshes[i].vertices[j].Position;
                if(V.x < c.min.x) c.min.x = V.x;
                if(V.y < c.min.y) c.min.y = V.y;
                if(V.z < c.min.z) c.min.z = V.z;
                if(V.x > c.max.x) c.max.x = V.x;
                if(V.y > c.max.y) c.max.y = V.y;
                if(V.z > c.max.z) c.max.z = V.z;
            }
        }

        if(e.hasTag<TScaleBoundingBox>()){
            c.min.x -= 1; c.min.y -= 1; c.min.z -= 1;
            c.max.x += 1; c.max.y += 1; c.max.z += 1;

            c.minInit.x = c.min.x; c.minInit.y = c.min.y; c.minInit.z = c.min.z;
            c.maxInit.x = c.max.x; c.maxInit.y = c.max.y; c.maxInit.z = c.max.z;
            c.min.x += phy.x; 
            c.min.y += phy.y;
            c.min.z += phy.z;
            c.max.x += phy.x;
            c.max.y += phy.y;
            c.max.z += phy.z;

        }else{
            c.minInit.x = c.min.x; c.minInit.y = c.min.y; c.minInit.z = c.min.z;
            c.maxInit.x = c.max.x; c.maxInit.y = c.max.y; c.maxInit.z = c.max.z;
            c.min.x += phy.x; 
            c.min.y += phy.y;
            c.min.z += phy.z;
            c.max.x += phy.x;
            c.max.y += phy.y;
            c.max.z += phy.z;
        }

        if (e.hasTag<TBoundingBoxHelp>()){
            bb_helper_min = c.min; 
            bb_helper_max = c.max; 
            bb_helper_init_min = c.minInit;
            bb_helper_init_max = c.maxInit;

        }

    };
	EM.foreach<SYSCMPs, SYSTAG_ALL>(update_one_entity);
}

void Collision_System::update(Manentity_type& EM, EngineGL& GL, GLFWwindow* window){
    updateBoundingBoxes(EM, GL);

    auto update_one_entity = [&](Entity& e, CCollision& c,  CRenderGL& r, CPhysics& phy){
        auto catch_entity = [&](Entity& e2, CCollision& c2, CRenderGL& r2, CPhysics& phy2){

            if (collisionAABB(c, c2) == 1){ //hay colision
                if (e2.hasTag<TWall>() && !e2.hasTag<TDoor>()){           
                    CollisionWithWalls(GL, window);
                    GL.camera.colision = true;
                }else if (e2.hasTag<Tpickable>()) {
                    CollisionWithPickable(window, EM, e2, GL);
                }else if (e2.hasTag<TSEvent>()) {
                    CollisionWithSoundEvent(EM, e2);
                }else if (e2.hasTag<TDoor>()){
                    CollisionWithDoor(window,GL, EM, e, e2, r2);
                }else if (e2.hasTag<TBurnable>()){
                    CollisionWithBurnable(window,GL, EM, e, e2, r2);
                }else if (e2.hasTag<TTransition>()){
                    CollisionWithTransition(EM, GL, e2);
                }else if (e2.hasTag<TReposition>()){
                    CollisionWithReposition(EM, GL, e);
                }else if (e2.hasTag<TSaveStatus>()){
                    CollisionToSaveLvlStatus(EM, GL, e2);
                }

                if(e2.hasTag<TDescription>()){
                    CollisionWithDescription(window,EM,GL, e2);
                } 
            }else{
                GL.camera.colision =false;
            }

        };
        EM.foreach<SYSCMPs,STSTAGsCOLLISIONABLES>(catch_entity);
    };
	EM.foreach<SYSCMPs, SYSTAGs>(update_one_entity);
}

int  Collision_System::collisionAABB(CCollision& c, CCollision& c2){
    // Exit with no intersection if separated along an axis
    if (c.max.x < c2.min.x || c.min.x > c2.max.x ) return 0;
    if (c.max.y < c2.min.y || c.min.y > c2.max.y ) return 0;
    if (c.max.z < c2.min.z || c.min.z > c2.max.z ) return 0;
    // Overlapping on all axes means AABBs are intersecting
    return 1;
}

void Collision_System::updateBoundingBoxes(Manentity_type& EM, EngineGL& GL){
    using rend= Typelist<CCollision, CRenderGL, CPhysics>;
	using tags = Typelist<>;
    auto updateBB = [&](Entity& e,CCollision& c, CRenderGL& r, CPhysics& phy){
        if (!e.hasTag<TPlayer>()){
            //para el enemigo, tag enemy
        }else{
            if ((GL.camera.movement = true)){
                c.min.x = c.minInit.x + phy.x;
                c.min.y = c.minInit.y + phy.y;
                c.min.z = c.minInit.z + phy.z;
                c.max.x = c.maxInit.x + phy.x;
                c.max.y = c.maxInit.y + phy.y;
                c.max.z = c.maxInit.z + phy.z;
            }
        }
    };
    EM.foreach<rend, tags>(updateBB);

}

void Collision_System::CollisionWithWalls(EngineGL& GL, GLFWwindow* window){
    
    GL.camera.Position = GL.camera.LastPosition;
    
}
 
void Collision_System::CollisionWithPickable(GLFWwindow* window, Manentity_type& EM, Entity& object, EngineGL &GL){
    //En este punto TPickable ya ha sido comprobado
    
    
    if (!object.hasTag<TNotRenderizable>()){ // si la entidad no tiene el tag norenderizable 
    	GL.renderText(EM.getEntityCMP<CInformation>(object).descriptionPickable, GL.SRC_WIDTH/4, GL.SRC_HEIGHT/2, 0.8f, glm::vec3(1.0f, 1.0f, 1.0f));

        if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS && !object.hasTag<TLantern>()){

            if(!object.hasTag<TYesquero>()){

                object.addTag<TNotRenderizable>(); // simulo recogida del objeto
                object.eraseTag<TDescription>();
                auto& inventory = EM.getInventory();
                inventory.push_back(&object);
                EM.getEntityCMP<CSound>(object).s_mgr->playSound("event:/HardFX/Llave");
            
            }
            else 
            {
                if(GL.camera.LanternIsHeld)
                {
                    object.addTag<TNotRenderizable>(); // simulo recogida del objeto
                    object.eraseTag<TDescription>();
                    //cogemos la segunda entidad, que es la linterna, cambiar por tag de luz o algo así
                    EM.getEntityCMP<CHealth>(EM.getEntityArray()[2]).health = 100;
                }
                
            }

        }

        if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS){
            if (GL.camera.last_last_q == 0 && GL.camera.last_q == 1 && GL.camera.pressed_q == 0){
                if(object.hasTag<TLantern>()){
                    GL.camera.pressed_q = 1;
                    object.addTag<TPlayer>();
                    object.eraseTag<Tpickable>();
                    EM.getEntityArray()[1].eraseTag<TNotRenderizable>();
                    EM.getEntityCMP<CRenderGL>(object).modelMatrix.setPosition(0.8, -0.7, 0);
                    GL.camera.LanternIsHeld=true;
                }
            }
        }
    }
}

void Collision_System::CollisionWithSoundEvent(Manentity_type& EM, Entity& e2){
    //1. Se reproduce sonido
    //2. Quitar tag colisionable
    //3. Disfrutar del sonidito
    auto& cmp = EM.getEntityCMP<CSound>(e2);

    cmp.s_mgr->setParameter("event:/Enviroment/Ambiente", "Ambiente", cmp.eventvalue);
     
    e2.eraseTag<TSEvent>();
}

void Collision_System::CollisionWithDoor(GLFWwindow* window, EngineGL& GL, Manentity_type& EM, Entity& e, Entity& e2, CRenderGL& r2){
    auto& cinf = EM.getEntityCMP<CInformation>(e2);

    //usar abajo los auto de arriba 
    if (EM.getInventory().size()>0){
        GL.renderText(EM.getEntityCMP<CInformation>(e2).descriptionPickable, GL.SRC_WIDTH/4, GL.SRC_HEIGHT/2, 0.8f, glm::vec3(1.0f, 1.0f, 1.0f));
    }
    if (e2.hasComponent<CReference>()){
        std::size_t reference_ID = EM.getEntityCMP<CReference>(e2).id_reference;
        auto& entity_door = EM.getEntityByID(reference_ID);
        auto& render_door = EM.getEntityCMP<CRenderGL>(entity_door);
        if (cinf.descriptionPickable != (const char*)""){
            if (PressEToOpenDoor(window, EM, GL, entity_door, render_door)){
                e2.eraseTag<TCollisionable>();
                e2.eraseTag<TDescription>();
                //EM.getEntityCMP<CSound>(e2).s_mgr->playSound("event:/HardFX/Door-Various");
            };
        }

    }else{
        PressEToOpenDoor(window, EM, GL, e2, r2);
    }

}

bool Collision_System::PressEToOpenDoor(GLFWwindow* window, Manentity_type& EM, EngineGL& GL, Entity& e, CRenderGL& r){
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS){
        for(uint8_t i = 0 ; (uint8_t)i < EM.getInventory().size();++i){
            if (EM.getInventory()[i]->hasTag<TDoorKeyChurch>()){
                e.eraseTag<TWall>();
                e.eraseTag<TCollisionable>();
                r.modelMatrix.Rotate(80, 0,1,0);
                return true;
            }
        }
    }
    return false;
}

void Collision_System::CollisionWithBurnable(GLFWwindow* window, EngineGL& GL, Manentity_type& EM, Entity& e, Entity& e2, CRenderGL& r2){
   
    auto& ent= EM.getEntityArray()[2];
    auto& light= EM.getEntityCMP<CPointLight>(ent);
    if (light.isOn && GL.camera.LanternIsHeld){
        GL.renderText(EM.getEntityCMP<CInformation>(e2).descriptionPickable, GL.SRC_WIDTH/4, GL.SRC_HEIGHT/2, 0.8f, glm::vec3(1.0f, 1.0f, 1.0f));
        if (e2.hasComponent<CReference>()){
            std::size_t reference_ID = EM.getEntityCMP<CReference>(e2).id_reference;
            auto& ent_quemable = EM.getEntityByID(reference_ID);
            if (PressEToBurn(window, EM, ent_quemable)){
                e2.eraseTag<TCollisionable>();
                e2.eraseTag<TDescription>();
            }
        }else{
            PressEToBurn(window, EM, e2);
        }

    }
}

void Collision_System::CollisionWithTransition(Manentity_type& EM, EngineGL& GL, Entity& e2){

    //EM.getEntityCMP<CHealth>(e).health = 0 ;
    
    // Cambiamos el changed del componente del nivel para comprobar a posterior si está cambiado o no
    //std::cout << EM.getEntityCMP<CPhysics>(EM.getEntityArray()[0]).x << " " << EM.getEntityCMP<CPhysics>(EM.getEntityArray()[0]).z;
    auto& cid = EM.getEntityCMP<CIDLvl>(e2); 
    cid.changed = 1; 

    auto& player_model= EM.getEntityArray()[1];
    auto& candil= EM.getEntityArray()[2];
    player_model.addTag<TNotRenderizable>();
    candil.addTag<TNotRenderizable>();
    GL.transition.Draw(GL.shaderPlayer);


}
bool Collision_System::PressEToBurn(GLFWwindow* window, Manentity_type& EM, Entity& e){
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS){
        e.eraseTag<TCollisionable>();
        e.eraseTag<TWall>();
        e.addTag<TNotRenderizable>();
        return true;
    }
    return false;
}

void Collision_System::CollisionWithDescription(GLFWwindow* window, Manentity_type& EM, EngineGL& GL, Entity& e2){
    auto& cinformation = EM.getEntityCMP<CInformation>(e2);
    if (cinformation.type_of_text == 0){
        GL.renderText(cinformation.description, GL.SRC_WIDTH/4, GL.SRC_HEIGHT/2.2, 0.7f, glm::vec3(1.0f, 1.0f, 1.0f));
    }else if (cinformation.type_of_text == 1){
        double altura = 2.2;
        for (long unsigned int i = 0 ; i < cinformation.text_list.size() ; ++i){
            if (cinformation.text_list[i] != (const char*)""){
                GL.renderText(cinformation.text_list[i], GL.SRC_WIDTH/4, GL.SRC_HEIGHT/altura, 0.7f, glm::vec3(1.0f, 1.0f, 1.0f));
                altura += 0.15;
            }else{
                break;
            }
        }
    }else if (cinformation.type_of_text == 2){
        if (cinformation.text_list[dialogo] != (const char*)""){
            GL.renderText(cinformation.text_list[dialogo], GL.SRC_WIDTH/4, GL.SRC_HEIGHT/2.2, 0.7f, glm::vec3(1.0f, 1.0f, 1.0f));
            if (cinformation.descriptionPickable != (const char*)"no-pickable"){
                GL.renderText(cinformation.descriptionPickable, GL.SRC_WIDTH/4, GL.SRC_HEIGHT/2, 0.7f, glm::vec3(1.0f, 1.0f, 1.0f));
            }
        }else{
            dialogo = 0;
            cinformation.type_of_text = 0;
        }
        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS){
            if ( GL.camera.last_pressed_space == 0 && GL.camera.pressed_space == 1){
                dialogo++;
                cinformation.descriptionPickable = "no-pickable";
            } 
        }
    }else if (cinformation.type_of_text == 3){
        GL.renderText(cinformation.description, GL.SRC_WIDTH/4, GL.SRC_HEIGHT/2.2, 0.7f, glm::vec3(1.0f, 1.0f, 1.0f));
        
        if (cinformation.times_to_print_text == 0){
            e2.eraseTag<TDescription>();
        }
        
        cinformation.times_to_print_text--;
    }
}

void Collision_System::CollisionWithReposition(Manentity_type& EM, EngineGL& GL, Entity& e){
    //chocamos contra el objeto
    // Si chocamos con el objeto se realiza la reposición
    // podemos intentar hacerlo con la velocidad que tiene el player en el momento
    
    auto& cphysics = EM.getEntityCMP<CPhysics>(e);

    //tenemos que cambiar estas unidades a la reposición correcta para el laberinto
    //Por si queremos hacer 
    /*if(e.hasTag<TRepositionL>()){
        cphysics.x -= 10 ;
        cphysics.z -= 10 ;
    }else{
        cphysics.x -= 10 ;
        cphysics.z -= 10 ;
    }*/
    // no sé cuál es el eje que varía de signo pero 
    
    cphysics.x -= 10 ;
    cphysics.z -= 10 ;

}

void Collision_System::CollisionToSaveLvlStatus(Manentity_type& EM, EngineGL& GL, Entity& e2){
    auto one_time_descriptions= [&](Entity& e, CInformation& cinf){
        if (cinf.type_of_text == 3){ // only one time, next level without this text
            EM.getLevelsStatus().lvl_1_objects_status.push_back( e.getID() );
        }
    };
    EM.foreach<Typelist<CInformation>,Typelist<>>(one_time_descriptions);

    auto save_key_status= [&](Entity& e){
        EM.getLevelsStatus().lvl_1_objects_status.push_back( e.getID() );
    };
    EM.foreach<Typelist<>,Typelist<TDoorKeyChurch>>(save_key_status);

    auto save_door_status= [&](Entity& e){
        EM.getLevelsStatus().lvl_1_objects_status.push_back( e.getID() );
    };
    EM.foreach<Typelist<>,Typelist<TDoor>>(save_door_status);

    auto save_burnable_status= [&](Entity& e){
        EM.getLevelsStatus().lvl_1_objects_status.push_back( e.getID() );
    };
    EM.foreach<Typelist<>,Typelist<TBurnable>>(save_burnable_status);
    
    e2.eraseTag<TSaveStatus>();
    e2.eraseTag<TCollisionable>();
}
