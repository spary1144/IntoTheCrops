#include "Levels.hpp"
#include "Game.hpp"
#include "engine/teosinteEngine.hpp"

void Levels::clearLevel(Manentity_type& man_e, Sys& systems, EngineGL& GL){
	auto& cs = man_e.getComponentStorage();
	systems.soundito.stopAll();
    cs.clearCS();
	man_e.getEntityArray()[0].resetNextID();// da igual a la entidad que se le haga el reset, nextid es static
    man_e.resetEntityArray();
	GL.camera.LanternIsHeld = true;
}

void Levels::InitSoundsLvl_1(SoundManager& s_mgr){
	s_mgr.playSound("event:/Enviroment/Ambiente");
	s_mgr.setParameter("event:/Enviroment/Ambiente", "Ambiente", 2.5);
	//s_mgr.setParameter("event:/Character/creepy", "close", 0.06);
	//s_mgr.set3DProp("event:/Character/creepy", 20, 1, -50);
	//s_mgr.playSound("event:/Character/creepy");
	s_mgr.set3DProp("event:/HardFX/coche", 0, 0, 0);
	s_mgr.playSound("event:/HardFX/coche");
}

void Levels::InitSoundsLvl_2(SoundManager& s_mgr){
	s_mgr.playSound("event:/Enviroment/Ambiente");
	s_mgr.setParameter("event:/Enviroment/Ambiente", "Ambiente", 2.5);
	s_mgr.setParameter("event:/Character/creepy", "close", 0.06);
	s_mgr.set3DProp("event:/Character/creepy", 20, 1, -50);
	s_mgr.playSound("event:/Character/creepy");
}

void::Levels::InitSoundsLvl_3(SoundManager& s_mgr){
	s_mgr.playSound("event:/Enviroment/AmbienteInterior");
	s_mgr.setParameter("event:/Enviroment/AmbienteInterior", "AmbienteInterior", 2.5);
	s_mgr.set3DProp("event:/HardFX/TV", 0, 0, -9);
	s_mgr.playSound("event:/HardFX/TV");

}

void Levels::InitSoundsLvl_4(SoundManager& s_mgr){
	s_mgr.playSound("event:/Enviroment/Ambiente");
	s_mgr.setParameter("event:/Enviroment/Ambiente", "Ambiente", 2.5);
	s_mgr.setParameter("event:/Character/creepy", "close", 0.06);
	s_mgr.set3DProp("event:/Character/creepy", 20, 1, -50);
	s_mgr.playSound("event:/Character/creepy");

}

void Levels::InitSoundsLvl_5(SoundManager& s_mgr){
	s_mgr.playSound("event:/Enviroment/Ambiente");
	s_mgr.setParameter("event:/Enviroment/Ambiente", "Ambiente", 2.5);
	s_mgr.setParameter("event:/Character/creepy", "close", 0.06);
	//ENEMIGO?
	//s_mgr.set3DProp("event:/Character/creepy", 20, 1, -50);
	//s_mgr.playSound("event:/Character/creepy");
}
void Levels::checkStatus_lvl1(Manentity_type& man_e, EngineGL& GL){
	for (long unsigned int i{} ; i < man_e.getLevelsStatus().lvl_1_objects_status.size() ; ++i){
		auto& ent = man_e.getEntityByID(man_e.getLevelsStatus().lvl_1_objects_status[i]);
		if (ent.hasComponent<CInformation>() && ent.hasTag<TDescription>()){
			ent.eraseTag<TDescription>();
			ent.eraseTag<TCollisionable>();
		}
		if (ent.hasTag<TDoorKeyChurch>()){
			ent.addTag<TNotRenderizable>();
			ent.eraseTag<TDescription>();
			man_e.getEntityCMP<CInformation>(ent).description="";
			ent.eraseTag<TCollisionable>();
			man_e.getInventory().push_back(&ent);
		}
		if (ent.hasTag<TDoor>()){
			ent.eraseTag<TCollisionable>();
			auto& id  = man_e.getEntityCMP<CReference>(ent).id_reference;
			auto& ref = man_e.getEntityByID(id);
			man_e.getEntityCMP<CRenderGL>(ref).modelMatrix.Rotate(80, 0,1,0);
			ref.eraseTag<TWall>();
			man_e.getEntityCMP<CInformation>(ent).description="";
			man_e.getEntityCMP<CInformation>(ent).descriptionPickable="";
		}
		if(ent.hasTag<TBurnable>()){
			auto& id  = man_e.getEntityCMP<CReference>(ent).id_reference;
			auto& ref = man_e.getEntityByID(id);
			ent.eraseTag<TCollisionable>();
			ent.eraseTag<TBurnable>();
			ent.eraseTag<TDescription>();
			man_e.getEntityCMP<CInformation>(ent).description="";
			ref.eraseTag<TWall>();
			ref.eraseTag<TCollisionable>();
			ref.addTag<TNotRenderizable>();
		}
	}
	GL.camera.Position = glm::vec3(19,1.5,-42); //repos
	auto& player_phy = man_e.getEntityCMP<CPhysics>(man_e.getEntityArray()[0]);
	player_phy.x = 19; player_phy.y = 1.5; player_phy.z = -42;
	auto& candil = man_e.getEntityArray()[2];
	auto& model  = man_e.getEntityArray()[1];
	candil.addTag<TPlayer>();
	candil.eraseTag<Tpickable>();
	model.eraseTag<TNotRenderizable>();
	man_e.getEntityCMP<CRenderGL>(candil).modelMatrix.setPosition(0.8, -0.7, 0);
	GL.camera.LanternIsHeld=true;

	man_e.getLevelsStatus().lvl_1_objects_status.clear();
}

void Levels::load_lvl_1(Manentity_type& man_e, Sys& systems, EngineGL& GL){

//	Todas las entidades tienen que tener fisicas para tener las posiciones y poder renderizar
	InitSoundsLvl_1(systems.soundito);
	//--------------------------------PLAYER---------------------------------------------------//

	////////////// PLAYER -- Collision box
	//	CMPS :  CRenderGL, CPhysics, CInput, CCollision
	//	TAGS : 	TPlayer, TCollider, TNotRenderizable
	auto& player = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CInput, CCollision, CHealth, CStamina, CSound>();	
	man_e.addTagToEntity<TPlayer>(player);
	man_e.addTagToEntity<TCollider>(player);
	man_e.addTagToEntity<TNotRenderizable>(player); //HACER UN CUBE ACORDE AL PLAYER
	man_e.defineCMP<CPhysics>(player, CPhysics{.x=0, .y=1.5, .z=-4});
	man_e.defineCMP<CRenderGL>(player, CRenderGL{.modelMatrix= Model("assets/level1/cube.obj", glm::vec3(0,1.5,-3))});
	man_e.defineCMP<CSound>(player, CSound{.s_mgr = &systems.soundito, .name{"surface"}, .eventvalue = 0,});

	//GL.camera.Position = { 0, 1.5, -4};
	////////////// PLAYER -- Model
	//	CMPS :  CRenderGL, CPhysics
	//	TAGS : 	TPlayer
	auto& player_model = man_e.createEntity_withCMPS<CRenderGL, CPhysics>();	
	man_e.addTagToEntity<TPlayer>(player_model);
	man_e.addTagToEntity<TNotRenderizable>(player_model);
	man_e.defineCMP<CPhysics>(player_model, CPhysics{.x=0.7, .y=-0.5, .z=-2});
	man_e.defineCMP<CRenderGL>(player_model, CRenderGL{.modelMatrix= Model("assets/level1/brazo.obj", glm::vec3(0.7, -0.5, -2))}); 
	man_e.getEntityCMP<CRenderGL>(player_model).modelMatrix.Scale(1.6,2,2);
	//man_e.getEntityCMP<CRenderGL>(player_model).modelMatrix.Rotate(0, 0,1,0);
	////////////// PLAYER -- Model Candil with light
	//	CMPS :  CRenderGL, CPhysics, CPointLight
	//	TAGS : 	TPlayer
	auto& light = man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics, CPointLight, CHealth, CSound, CCollision>(); //MIRAR BIEN
	//man_e.addTagToEntity<TPlayer>(light);
	man_e.addTagToEntity<TLantern>(light);
	man_e.addTagToEntity<TCollisionable>(light);
	man_e.addTagToEntity<Tpickable>(light);
	man_e.addTagToEntity<TScaleBoundingBox>(light);
	//man_e.addTagToEntity<TNotRenderizable>(light);
	man_e.defineCMP<CPhysics>(light,  CPhysics{.x=0.8, .y=0, .z=-45.5});
	man_e.defineCMP<CRenderGL>(light, CRenderGL{.modelMatrix = Model("assets/level1/Candil.obj", glm::vec3(0.8, -0.7, 0))});
	man_e.defineCMP<CSound>(light, CSound{.s_mgr= &systems.soundito}); 
	man_e.getEntityCMP<CRenderGL>(light).modelMatrix.Scale(5,6,5);
	man_e.getEntityCMP<CRenderGL>(light).modelMatrix.Rotate(90, 0,1,0);
	man_e.defineCMP<CPointLight>(light, CPointLight{1.9,0.0,0.0,0.9,0.9,0.9,0.11,0.11,0.11,1,0.7,0.14,true});
	man_e.getEntityCMP<CPointLight>(light).setOff();

	//--------------------------------ENEMY---------------------------------------------------//

	////////////// ENEMY -- Enemy 1 with IA 
	//	CMPS :  CRenderGL, CIA, CPhysics
	//	TAGS : 	TEnemy
	//auto& enemy = man_e.createEntity_withCMPS<CRenderGL, CIA, CPhysics, CSound>();
	//man_e.addTagToEntity<TEnemy>(enemy);
	//man_e.defineCMP<CPhysics>(enemy, CPhysics{.x = 0, .y = 1, .z = 0 , .vx = 1});
	//man_e.defineCMP<CIA>(enemy, CIA{.dt = &systems.dtree, .targets{
	//	glm::vec3{50.f,1.f,0.f} ,
	//	glm::vec3{ 0.f,1.f,50.f},
	//	glm::vec3{50.f,1.f,50.f},
	//	glm::vec3{0.f, 0.f, 0.f},
	//	
	//	
	//	}, .current = 0});
	//man_e.defineCMP<CSound>(enemy, CSound{.s_mgr = &systems.soundito});
	//man_e.getEntityCMP<CRenderGL>(enemy).modelMatrix = Model("assets/level1/enemigo_prov.obj", glm::vec3(0, 0, 0));

	//--------------------------------BOUNDING BOX HELPER FOR OBJECTS WITH SMALL BB--------------------------------------------//
	auto& boundingbox = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(boundingbox);
	man_e.addTagToEntity<TBoundingBoxHelp>(boundingbox);
	man_e.defineCMP<CRenderGL>(boundingbox, CRenderGL{.modelMatrix = Model("assets/level1/boundingbox_help.obj", glm::vec3(0,0,0))});
	//--------------------------------CHURCH OBJECTS--------------------------------------------//
	////////////// IGLESIA Y MAPA  -- Mapa visual de la iglesia y el world
	//	CMPS : CRenderGL, CPhysics   
	//	TAGS : 	
	auto& iglesia = man_e.createEntity_withCMPS< CRenderGL, CPhysics>();	
	man_e.defineCMP<CRenderGL>(iglesia, CRenderGL{ .modelMatrix = Model("assets/level1/Iglesia.obj", glm::vec3(0,-1.5,0))});

	////////////// ALTAR  WITH COLISIONS
	//	CMPS :  CRenderGL, CCollision, CPhysics 
	//	TAGS : 	TCollisionable, TWall
	auto& altar = man_e.createEntity_withCMPS< CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TCollisionable>(altar);
	man_e.addTagToEntity<TWall>(altar);
	man_e.defineCMP<CPhysics>(altar, CPhysics{.x=1.8 , .y = 0, .z = -47});
	man_e.defineCMP<CRenderGL>(altar, CRenderGL{.modelMatrix = Model("assets/level1/Altar_ConCosas.obj", glm::vec3(0,0,0))});

	auto& altar_izq_txt = man_e.createEntity_withCMPS< CInformation, CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TCollisionable>(altar_izq_txt);
	man_e.addTagToEntity<TDescription>(altar_izq_txt);
	man_e.addTagToEntity<TNotRenderizable>(altar_izq_txt);
	man_e.addTagToEntity<TScaleBoundingBox>(altar_izq_txt);
	man_e.defineCMP<CPhysics>(altar_izq_txt, CPhysics{.x=-2 , .y = 0, .z = -47});
	man_e.defineCMP<CRenderGL>(altar_izq_txt, CRenderGL{.modelMatrix = Model("assets/level1/Altar_ConCosas.obj", glm::vec3(0,0,0))});
	auto& altar_drc_txt = man_e.createEntity_withCMPS< CInformation, CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TCollisionable>(altar_drc_txt);
	man_e.addTagToEntity<TDescription>(altar_drc_txt);
	man_e.addTagToEntity<TScaleBoundingBox>(altar_drc_txt);
	man_e.addTagToEntity<TNotRenderizable>(altar_drc_txt);
	man_e.defineCMP<CPhysics>(altar_drc_txt, CPhysics{.x=4.3 , .y = 0, .z = -47});
	man_e.defineCMP<CRenderGL>(altar_drc_txt, CRenderGL{.modelMatrix = Model("assets/level1/Altar_ConCosas.obj", glm::vec3(0,0,0))});

	////////////// BANCS WITH COLISIONS
	//	CMPS :  CRenderGL, CCollision, CPhysics 
	//	TAGS : 	TCollisionable, TWall
	auto& banco1 = man_e.createEntity_withCMPS<CPhysics, CRenderGL, CCollision>();
	man_e.addTagToEntity<TCollisionable>(banco1);
	man_e.addTagToEntity<TWall>(banco1);
	man_e.defineCMP<CPhysics>(banco1, CPhysics{.x =2.70, .y=0.32 ,.z= -40.15});
	man_e.defineCMP<CRenderGL>(banco1, CRenderGL{.modelMatrix = Model("assets/level1/Banco.obj", glm::vec3(0,0,0))});
	auto& banco2 = man_e.createEntity_withCMPS<CPhysics, CRenderGL, CCollision>();
	man_e.addTagToEntity<TCollisionable>(banco2);
	man_e.addTagToEntity<TWall>(banco2);
	man_e.defineCMP<CPhysics>(banco2, CPhysics{.x =-0.51, .y=0.32 ,.z= -40.14});
	man_e.defineCMP<CRenderGL>(banco2, CRenderGL{.modelMatrix = Model("assets/level1/Banco.obj", glm::vec3(0,0,0))});
	auto& banco3 = man_e.createEntity_withCMPS<CPhysics, CRenderGL, CCollision>();
	man_e.addTagToEntity<TCollisionable>(banco3);
	man_e.addTagToEntity<TWall>(banco3);
	man_e.defineCMP<CPhysics>(banco3, CPhysics{.x =2.77, .y=0.32 ,.z= -43.05});
	man_e.defineCMP<CRenderGL>(banco3, CRenderGL{.modelMatrix = Model("assets/level1/Banco.obj", glm::vec3(0,0,0))});
	auto& banco4 = man_e.createEntity_withCMPS<CPhysics, CRenderGL, CCollision>();
	man_e.addTagToEntity<TCollisionable>(banco4);
	man_e.addTagToEntity<TWall>(banco4);
	man_e.defineCMP<CPhysics>(banco4, CPhysics{.x =-0.49, .y=0.32 ,.z= -43.04});
	man_e.defineCMP<CRenderGL>(banco4, CRenderGL{.modelMatrix = Model("assets/level1/Banco.obj", glm::vec3(0,0,0))});

	man_e.getEntityCMP<CRenderGL>(banco1).modelMatrix.Rotate(-17, 0, 1, 0);
	man_e.getEntityCMP<CRenderGL>(banco2).modelMatrix.Rotate(11, 0, 1, 0);
	man_e.getEntityCMP<CRenderGL>(banco3).modelMatrix.Rotate(20, 0, 1, 0);
	man_e.getEntityCMP<CRenderGL>(banco4).modelMatrix.Rotate(-14, 0, 1, 0);
	////////////// Bounding Boxes CHURCH
	//	CMPS :  CRenderGL, CCollision, CPhysics 
	//	TAGS : 	TCollisionable, TWall, TNotRenderizable
	auto& iglesia_Pared_1= man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(iglesia_Pared_1);
	man_e.addTagToEntity<TCollisionable>(iglesia_Pared_1);
	man_e.addTagToEntity<TWall>(iglesia_Pared_1);
	man_e.defineCMP<CPhysics>(iglesia_Pared_1, CPhysics{.x=-1.99, .y = 1, .z = -43.68});
	man_e.defineCMP<CRenderGL>(iglesia_Pared_1, CRenderGL{.modelMatrix = Model("assets/level1/Iglesia_Pared_1.obj", glm::vec3(0,0,0))});
	auto& iglesia_Pared_2= man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(iglesia_Pared_2);
	man_e.addTagToEntity<TCollisionable>(iglesia_Pared_2);
	man_e.addTagToEntity<TWall>(iglesia_Pared_2);
	man_e.defineCMP<CPhysics>(iglesia_Pared_2, CPhysics{.x=6.37 , .y = 1, .z = -46.65});
	man_e.defineCMP<CRenderGL>(iglesia_Pared_2, CRenderGL{.modelMatrix = Model("assets/level1/Iglesia_Pared_2.obj", glm::vec3(0,0,0))});
	auto& iglesia_Pared_3= man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(iglesia_Pared_3);
	man_e.addTagToEntity<TCollisionable>(iglesia_Pared_3);
	man_e.addTagToEntity<TWall>(iglesia_Pared_3);
	man_e.defineCMP<CPhysics>(iglesia_Pared_3, CPhysics{.x=-0.54 , .y = 1, .z = -36.60});
	man_e.defineCMP<CRenderGL>(iglesia_Pared_3, CRenderGL{.modelMatrix = Model("assets/level1/Iglesia_Pared_3.obj", glm::vec3(0,0,0))});
	auto& iglesia_Pared_4= man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(iglesia_Pared_4);
	man_e.addTagToEntity<TCollisionable>(iglesia_Pared_4);
	man_e.addTagToEntity<TWall>(iglesia_Pared_4);
	man_e.defineCMP<CPhysics>(iglesia_Pared_4, CPhysics{.x=2.41 , .y = 1, .z = -36.35});
	man_e.defineCMP<CRenderGL>(iglesia_Pared_4, CRenderGL{.modelMatrix = Model("assets/level1/Iglesia_Pared_4.obj", glm::vec3(0,0,0))});
	auto& iglesia_Pared_5= man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(iglesia_Pared_5);
	man_e.addTagToEntity<TCollisionable>(iglesia_Pared_5);
	man_e.addTagToEntity<TWall>(iglesia_Pared_5);
	man_e.defineCMP<CPhysics>(iglesia_Pared_5, CPhysics{.x=-1.44 , .y = 1, .z = -37.52});
	man_e.defineCMP<CRenderGL>(iglesia_Pared_5, CRenderGL{.modelMatrix = Model("assets/level1/Iglesia_Pared_5.obj", glm::vec3(0,0,0))});
	auto& iglesia_Pared_6= man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(iglesia_Pared_6);
	man_e.addTagToEntity<TCollisionable>(iglesia_Pared_6);
	man_e.addTagToEntity<TWall>(iglesia_Pared_6);
	man_e.defineCMP<CPhysics>(iglesia_Pared_6, CPhysics{.x=4.23, .y = 1, .z = -37.48});
	man_e.defineCMP<CRenderGL>(iglesia_Pared_6, CRenderGL{.modelMatrix = Model("assets/level1/Iglesia_Pared_6.obj", glm::vec3(0,0,0))});
	auto& iglesia_Pared_7= man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(iglesia_Pared_7);
	man_e.addTagToEntity<TCollisionable>(iglesia_Pared_7);
	man_e.addTagToEntity<TWall>(iglesia_Pared_7);
	man_e.defineCMP<CPhysics>(iglesia_Pared_7, CPhysics{.x=6.25 , .y = 1, .z = -39.13});
	man_e.defineCMP<CRenderGL>(iglesia_Pared_7, CRenderGL{.modelMatrix = Model("assets/level1/Iglesia_Pared_7.obj", glm::vec3(0,0,0))});
	auto& iglesia_Pared_8= man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(iglesia_Pared_8);
	man_e.addTagToEntity<TCollisionable>(iglesia_Pared_8);
	man_e.addTagToEntity<TWall>(iglesia_Pared_8);
	man_e.defineCMP<CPhysics>(iglesia_Pared_8, CPhysics{.x=2.20 , .y = 1, .z = -49.44});
	man_e.defineCMP<CRenderGL>(iglesia_Pared_8, CRenderGL{.modelMatrix = Model("assets/level1/Iglesia_Pared_8.obj", glm::vec3(0,0,0))});

	//--------------------------------FENCE COLLISION--------------------------------------------//

	auto& coll_valla_1 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_1 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_1 );
	man_e.addTagToEntity<TWall>(coll_valla_1 );
	man_e.defineCMP<CPhysics>(coll_valla_1 , CPhysics{.x= 0.25 , .y = 0.82, .z = 0.95 });
	man_e.defineCMP<CRenderGL>(coll_valla_1 , CRenderGL{.modelMatrix = Model("assets/level1/Colision_Valla.obj", glm::vec3(0,0,0))});
	auto& coll_valla_2 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_2 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_2 );
	man_e.addTagToEntity<TWall>(coll_valla_2 );
	man_e.defineCMP<CPhysics>(coll_valla_2 , CPhysics{.x= -1.65 , .y = 0.82, .z = -4.57 });
	man_e.defineCMP<CRenderGL>(coll_valla_2 , CRenderGL{.modelMatrix = Model("assets/level1/Colision_Valla.001.obj", glm::vec3(0,0,0))});
	auto& coll_valla_3 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_3 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_3 );
	man_e.addTagToEntity<TWall>(coll_valla_3 );
	man_e.defineCMP<CPhysics>(coll_valla_3 , CPhysics{.x= -7.19 , .y = 0.82, .z = -9.62 });
	man_e.defineCMP<CRenderGL>(coll_valla_3 , CRenderGL{.modelMatrix = Model("assets/level1/Colision_Valla.002.obj", glm::vec3(0,0,0))});
	auto& coll_valla_4 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_4 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_4 );
	man_e.addTagToEntity<TWall>(coll_valla_4 );
	man_e.defineCMP<CPhysics>(coll_valla_4 , CPhysics{.x= 0.17 , .y = 0.82, .z = -13.91 });
	man_e.defineCMP<CRenderGL>(coll_valla_4 , CRenderGL{.modelMatrix = Model("assets/level1/Colision_Valla.003.obj", glm::vec3(0,0,0))});
	auto& coll_valla_5 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_5 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_5 );
	man_e.addTagToEntity<TWall>(coll_valla_5 );
	man_e.defineCMP<CPhysics>(coll_valla_5 , CPhysics{.x= 0.17 , .y = 0.82, .z = -30.88 });
	man_e.defineCMP<CRenderGL>(coll_valla_5 , CRenderGL{.modelMatrix = Model("assets/level1/Colision_Valla.004.obj", glm::vec3(0,0,0))});
	auto& coll_valla_6 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_6 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_6 );
	man_e.addTagToEntity<TWall>(coll_valla_6 );
	man_e.defineCMP<CPhysics>(coll_valla_6 , CPhysics{.x= -12.14 , .y = 0.82, .z = -11.81 });
	man_e.defineCMP<CRenderGL>(coll_valla_6 , CRenderGL{.modelMatrix = Model("assets/level1/Colision_Valla.005.obj", glm::vec3(0,0,0))});
	auto& coll_valla_7 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_7 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_7 );
	man_e.addTagToEntity<TWall>(coll_valla_7 );
	man_e.defineCMP<CPhysics>(coll_valla_7 , CPhysics{.x= 9.72 , .y = 0.82, .z = -9.69 });
	man_e.defineCMP<CRenderGL>(coll_valla_7 , CRenderGL{.modelMatrix = Model("assets/level1/Colision_Valla.006.obj", glm::vec3(0,0,0))});
	auto& coll_valla_8 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_8 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_8 );
	man_e.addTagToEntity<TWall>(coll_valla_8 );
	man_e.defineCMP<CPhysics>(coll_valla_8 , CPhysics{.x= 2.4 , .y = 0.82, .z = -4.45 });
	man_e.defineCMP<CRenderGL>(coll_valla_8 , CRenderGL{.modelMatrix = Model("assets/level1/Colision_Valla.007.obj", glm::vec3(0,0,0))});
	auto& coll_valla_9 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_9 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_9 );
	man_e.addTagToEntity<TWall>(coll_valla_9 );
	man_e.defineCMP<CPhysics>(coll_valla_9 , CPhysics{.x= 16.88 , .y = 0.82, .z = -22.31 });
	man_e.defineCMP<CRenderGL>(coll_valla_9 , CRenderGL{.modelMatrix = Model("assets/level1/Colision_Valla.008.obj", glm::vec3(0,0,0))});
	auto& coll_valla_10 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_10 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_10 );
	man_e.addTagToEntity<TWall>(coll_valla_10 );
	man_e.defineCMP<CPhysics>(coll_valla_10 , CPhysics{.x= 12.33 , .y = 0.82, .z = -22.31 });
	man_e.defineCMP<CRenderGL>(coll_valla_10 , CRenderGL{.modelMatrix = Model("assets/level1/Colision_Valla.009.obj", glm::vec3(0,0,0))});
	auto& coll_valla_11 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_11 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_11 );
	man_e.addTagToEntity<TWall>(coll_valla_11 );
	man_e.defineCMP<CPhysics>(coll_valla_11 , CPhysics{.x = 9.92 , .y = 0.82, .z = -35.07 });
	man_e.defineCMP<CRenderGL>(coll_valla_11 , CRenderGL{.modelMatrix = Model("assets/level1/Colision_Valla.010.obj", glm::vec3(0,0,0))});

	auto& coll_valla_12 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_12 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_12 );
	man_e.addTagToEntity<TWall>(coll_valla_12 );
	man_e.defineCMP<CPhysics>(coll_valla_12 , CPhysics{.x= -6.23 , .y = 0.82, .z = -35.24 });
	man_e.defineCMP<CRenderGL>(coll_valla_12 , CRenderGL{.modelMatrix = Model("assets/level1/Colision_Valla.011.obj", glm::vec3(0,0,0))});

	auto& coll_valla_13 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_13 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_13 );
	man_e.addTagToEntity<TWall>(coll_valla_13 );
	man_e.defineCMP<CPhysics>(coll_valla_13 , CPhysics{.x= -18.76 , .y = 0.82, .z = -38.66 });
	man_e.defineCMP<CRenderGL>(coll_valla_13 , CRenderGL{.modelMatrix = Model("assets/level1/Colision_Valla.012.obj", glm::vec3(0,0,0))});

	auto& coll_valla_14 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_14 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_14 );
	man_e.addTagToEntity<TWall>(coll_valla_14 );
	man_e.defineCMP<CPhysics>(coll_valla_14 , CPhysics{.x= -19.05 , .y = 0.82, .z = -20.72 });
	man_e.defineCMP<CRenderGL>(coll_valla_14 , CRenderGL{.modelMatrix = Model("assets/level1/Colision_Valla.013.obj", glm::vec3(0,0,0))});

	auto& coll_valla_15 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_15 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_15 );
	man_e.addTagToEntity<TWall>(coll_valla_15 );
	man_e.defineCMP<CPhysics>(coll_valla_15 , CPhysics{.x= -26.13, .y = 0.82, .z = -29.77 });
	man_e.defineCMP<CRenderGL>(coll_valla_15 , CRenderGL{.modelMatrix = Model("assets/level1/Colision_Valla.014.obj", glm::vec3(0,0,0))});

	auto& coll_valla_16 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_16 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_16 );
	man_e.addTagToEntity<TWall>(coll_valla_16 );
	man_e.defineCMP<CPhysics>(coll_valla_16 , CPhysics{.x= -11.85 , .y = 0.82, .z = -25.77 });
	man_e.defineCMP<CRenderGL>(coll_valla_16 , CRenderGL{.modelMatrix = Model("assets/level1/Colision_Valla.015.obj", glm::vec3(0,0,0))});
	auto& coll_valla_17 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_17 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_17 );
	man_e.addTagToEntity<TWall>(coll_valla_17 );
	man_e.defineCMP<CPhysics>(coll_valla_17 , CPhysics{.x= -11.36 , .y = 0.82, .z = -37.18 });
	man_e.defineCMP<CRenderGL>(coll_valla_17 , CRenderGL{.modelMatrix = Model("assets/level1/Colision_Valla.016.obj", glm::vec3(0,0,0))});
	auto& coll_valla_18 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_18 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_18 );
	man_e.addTagToEntity<TWall>(coll_valla_18 );
	man_e.defineCMP<CPhysics>(coll_valla_18 , CPhysics{.x= 2.77 , .y = 0.82, .z = -36.02 });
	man_e.defineCMP<CRenderGL>(coll_valla_18 , CRenderGL{.modelMatrix = Model("assets/level1/Colision_Valla.017.obj", glm::vec3(0,0,0))});
	auto& coll_valla_19 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_19 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_19 );
	man_e.addTagToEntity<TWall>(coll_valla_19 );
	man_e.defineCMP<CPhysics>(coll_valla_19 , CPhysics{.x= -1.21 , .y = 0.82, .z = -36.18 });
	man_e.defineCMP<CRenderGL>(coll_valla_19 , CRenderGL{.modelMatrix = Model("assets/level1/Colision_Valla.018.obj", glm::vec3(0,0,0))});
	auto& coll_valla_20 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_20 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_20 );
	man_e.addTagToEntity<TWall>(coll_valla_20 );
	man_e.defineCMP<CPhysics>(coll_valla_20 , CPhysics{.x= 22.36 , .y = 0.82, .z = -39.33 });
	man_e.defineCMP<CRenderGL>(coll_valla_20 , CRenderGL{.modelMatrix = Model("assets/level1/Colision_Valla.019.obj", glm::vec3(0,0,0))});
	auto& coll_valla_21 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_21 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_21 );
	man_e.addTagToEntity<TWall>(coll_valla_21 );
	man_e.defineCMP<CPhysics>(coll_valla_21 , CPhysics{.x= 22.36 , .y = 0.82, .z = -44.08 });
	man_e.defineCMP<CRenderGL>(coll_valla_21 , CRenderGL{.modelMatrix = Model("assets/level1/Colision_Valla.020.obj", glm::vec3(0,0,0))});


	//--------------------------------WORLD OBJECTS--------------------------------------------//

	////////////// COCHE  
	//	CMPS : CInformation, CRenderGL, CCollision, CPhysics   // falsta sound
	//	TAGS : 	TCollisionable, TWall
	auto& coche = man_e.createEntity_withCMPS< CPhysics, CRenderGL, CCollision>();
	man_e.addTagToEntity<TCollisionable>(coche);
	man_e.addTagToEntity<TWall>(coche);
	man_e.defineCMP<CRenderGL>(coche, CRenderGL{.modelMatrix = Model("assets/level1/coche.obj", glm::vec3(0,0,0))});
	man_e.getEntityCMP<CRenderGL>(coche).modelMatrix.Scale(1.2,1.2,1.2);
	man_e.getEntityCMP<CRenderGL>(coche).modelMatrix.Rotate(180, 0, 1, 0);

	auto& coche_txt = man_e.createEntity_withCMPS<CInformation, CPhysics, CRenderGL, CCollision>();
	man_e.addTagToEntity<TCollisionable>(coche_txt);
	man_e.addTagToEntity<TDescription>(coche_txt);
	man_e.addTagToEntity<TNotRenderizable>(coche_txt);
	man_e.defineCMP<CPhysics>(coche_txt, CPhysics{.z = -3});
	man_e.defineCMP<CRenderGL>(coche_txt, CRenderGL{.modelMatrix = Model("assets/level1/boundingbox_help.obj", glm::vec3(0,0,0))});
	////////////// TOCON  
	//	CMPS : CRenderGL, CPhysics   // falsta sound
	//	TAGS : 
	auto& tocon = man_e.createEntity_withCMPS<CPhysics, CRenderGL>();
	man_e.defineCMP<CPhysics>(tocon, CPhysics{.x =-21.88, .y=0.18 ,.z= -32.14});
	man_e.defineCMP<CRenderGL>(tocon, CRenderGL{.modelMatrix = Model("assets/level1/Tocon.obj", glm::vec3(0,0,0))});
	////////////// TUMBAS  
	//	CMPS :  CRenderGL, CCollision, CPhysics   // falsta sound
	//	TAGS : 	TCollisionable, TWall
	auto& tumba1 = man_e.createEntity_withCMPS<CInformation, CPhysics, CRenderGL, CCollision>();
	man_e.addTagToEntity<TCollisionable>(tumba1);
	man_e.addTagToEntity<TWall>(tumba1);
	man_e.defineCMP<CPhysics>(tumba1, CPhysics{.x =-16.59, .y=0.19 ,.z= -23.08});
	man_e.defineCMP<CRenderGL>(tumba1, CRenderGL{.modelMatrix = Model("assets/level1/Tumba1.obj", glm::vec3(0,0,0))});
	auto& tumba1_txt = man_e.createEntity_withCMPS<CInformation, CPhysics, CRenderGL, CCollision>();
	man_e.addTagToEntity<TCollisionable>(tumba1_txt);
	man_e.addTagToEntity<TDescription>(tumba1_txt);
	man_e.addTagToEntity<TNotRenderizable>(tumba1_txt);
	man_e.defineCMP<CPhysics>(tumba1_txt, CPhysics{.x =-16.59, .y=0.19 ,.z= -25.98});
	man_e.defineCMP<CRenderGL>(tumba1_txt, CRenderGL{.modelMatrix = Model("assets/level1/boundingbox_help.obj", glm::vec3(0,0,0))});

	auto& tumba2 = man_e.createEntity_withCMPS<CInformation, CPhysics, CRenderGL, CCollision>();
	man_e.addTagToEntity<TCollisionable>(tumba2);
	man_e.addTagToEntity<TWall>(tumba2);
	man_e.defineCMP<CPhysics>(tumba2, CPhysics{.x =-22.03, .y=0.12 ,.z= -23.63});
	man_e.defineCMP<CRenderGL>(tumba2, CRenderGL{.modelMatrix = Model("assets/level1/Tumba2.obj", glm::vec3(0,0,0))});
	auto& tumba2_txt = man_e.createEntity_withCMPS<CInformation, CPhysics, CRenderGL, CCollision>();
	man_e.addTagToEntity<TCollisionable>(tumba2_txt);
	man_e.addTagToEntity<TDescription>(tumba2_txt);
	man_e.addTagToEntity<TNotRenderizable>(tumba2_txt);
	man_e.defineCMP<CPhysics>(tumba2_txt, CPhysics{.x =-22.03, .y=0.12 ,.z= -25.98});
	man_e.defineCMP<CRenderGL>(tumba2_txt, CRenderGL{.modelMatrix = Model("assets/level1/boundingbox_help.obj", glm::vec3(0,0,0))});

	auto& tumba3 = man_e.createEntity_withCMPS<CInformation, CPhysics, CRenderGL, CCollision>();
	man_e.addTagToEntity<TCollisionable>(tumba3);
	man_e.addTagToEntity<TWall>(tumba3);
	man_e.defineCMP<CPhysics>(tumba3, CPhysics{.x =-23.61, .y=0.06 ,.z= -27.17});
	man_e.defineCMP<CRenderGL>(tumba3, CRenderGL{.modelMatrix = Model("assets/level1/Tumba3.obj", glm::vec3(0,0,0))});
	auto& tumba3_txt = man_e.createEntity_withCMPS<CInformation, CPhysics, CRenderGL, CCollision>();
	man_e.addTagToEntity<TCollisionable>(tumba3_txt);
	man_e.addTagToEntity<TDescription>(tumba3_txt);
	man_e.addTagToEntity<TNotRenderizable>(tumba3_txt);
	man_e.defineCMP<CPhysics>(tumba3_txt, CPhysics{.x =-23.61, .y=0.06 ,.z= -27.98});
	man_e.defineCMP<CRenderGL>(tumba3_txt, CRenderGL{.modelMatrix = Model("assets/level1/boundingbox_help.obj", glm::vec3(0,0,0))});

	auto& tumba4 = man_e.createEntity_withCMPS<CInformation, CPhysics, CRenderGL, CCollision>();
	man_e.addTagToEntity<TCollisionable>(tumba4);
	man_e.addTagToEntity<TWall>(tumba4);
	man_e.defineCMP<CPhysics>(tumba4, CPhysics{.x =-19.04, .y=0.05 ,.z= -22.88});
	man_e.defineCMP<CRenderGL>(tumba4, CRenderGL{.modelMatrix = Model("assets/level1/Tumba4.obj", glm::vec3(0,0,0))});
	auto& tumba4_txt = man_e.createEntity_withCMPS<CInformation, CPhysics, CRenderGL, CCollision>();
	man_e.addTagToEntity<TCollisionable>(tumba4_txt);
	man_e.addTagToEntity<TDescription>(tumba4_txt);
	man_e.addTagToEntity<TNotRenderizable>(tumba4_txt);
	man_e.defineCMP<CPhysics>(tumba4_txt, CPhysics{.x =-19.04, .y=0.05 ,.z= -24.88});
	man_e.defineCMP<CRenderGL>(tumba4_txt, CRenderGL{.modelMatrix = Model("assets/level1/boundingbox_help.obj", glm::vec3(0,0,0))});

	//--------------------------------BURNABLE--------------------------------------------//
	////////////// BURNABLE -- SOLID -- FALTA HACER QUE SE QUEME   
	//	CMPS : CInformation, CRenderGL, CCollision, CPhysics   // falsta sound
	//	TAGS : 	TCollisionable, TWall
	auto& quemable_iglesia = man_e.createEntity_withCMPS< CPhysics, CRenderGL, CCollision>();
	man_e.addTagToEntity<TCollisionable>(quemable_iglesia);
	man_e.addTagToEntity<TWall>(quemable_iglesia);
	man_e.defineCMP<CPhysics>(quemable_iglesia, CPhysics{.x =6.51, .y=0.32 ,.z= -42.17});
	man_e.defineCMP<CRenderGL>(quemable_iglesia, CRenderGL{.modelMatrix = Model("assets/level1/Enredaderas.obj", glm::vec3(0,0,0))});

	auto& quemable_iglesia_txt = man_e.createEntity_withCMPS<CInformation, CPhysics, CRenderGL, CCollision, CReference>();
	man_e.addTagToEntity<TCollisionable>(quemable_iglesia_txt);
	man_e.addTagToEntity<TBurnable>(quemable_iglesia_txt);
	man_e.addTagToEntity<TDescription>(quemable_iglesia_txt);
	man_e.addTagToEntity<TNotRenderizable>(quemable_iglesia_txt);
	man_e.defineCMP<CReference>(quemable_iglesia_txt, CReference{.id_reference = quemable_iglesia.getID()});
	man_e.defineCMP<CPhysics>(quemable_iglesia_txt, CPhysics{.x =4.51, .y=0.32 ,.z= -42.17});
	man_e.defineCMP<CRenderGL>(quemable_iglesia_txt, CRenderGL{.modelMatrix = Model("assets/level1/boundingbox_help.obj", glm::vec3(0,0,0))});

	//--------------------------------DOORS & KEYS--------------------------------------------//
	////////////// CHURCH KEY -- SOLID -- FALTA HACER QUE SE QUEME   
	//	CMPS : CInformation, CRenderGL, CCollision, CPhysics, CPng 
	//	TAGS : 	TCollisionable, TPickable
	auto& key_church = man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics, CCollision, CPng, CSound>();
	man_e.addTagToEntity<TCollisionable>(key_church);
	man_e.addTagToEntity<TScaleBoundingBox>(key_church);
	man_e.addTagToEntity<Tpickable>(key_church);
	man_e.addTagToEntity<TDoorKeyChurch>(key_church);
	man_e.addTagToEntity<TDescription>(key_church);
	man_e.defineCMP<CPhysics>(key_church, CPhysics{.x =-21.88, .y=0.55 ,.z= -32.14});
	man_e.defineCMP<CPng>(key_church, CPng{.icono = Model("assets/level1/icono_llave.obj", glm::vec3(-0.70,0.42,0))});
	man_e.getEntityCMP<CPng>(key_church).icono.Rotate(90,0,1,1);
	man_e.getEntityCMP<CRenderGL>(key_church).modelMatrix.Rotate(90,0,0,1);
	man_e.getEntityCMP<CPng>(key_church).icono.Scale(0.15,0.2,0.2);
	man_e.defineCMP<CRenderGL>(key_church, CRenderGL{.modelMatrix = Model("assets/level1/llave.obj", glm::vec3(0,0,0))});
	man_e.defineCMP<CSound>(key_church, CSound{.s_mgr = &systems.soundito});
	////////////// CHURCH DOOR -- SOLID -- AND LATER NOT WALL  
	//	CMPS : CInformation, CRenderGL, CCollision, CPhysics 
	//	TAGS : 	TCollisionable, TDoor, TWall, TDescription
	auto& church_door = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision, CSound>();
	man_e.addTagToEntity<TCollisionable>(church_door);
	man_e.addTagToEntity<TWall>(church_door);
	man_e.defineCMP<CPhysics>(church_door, CPhysics{.x = 0.29 , .y = 0.99, .z = -35.61});
	man_e.defineCMP<CRenderGL>(church_door, CRenderGL{.modelMatrix = Model("assets/level1/Puerta_Iglesia.obj", glm::vec3(0,0,0))});
	man_e.defineCMP<CSound>(church_door, CSound{.s_mgr = &systems.soundito});

	auto& church_door_text = man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics, CCollision, CReference, CSound>();
	man_e.addTagToEntity<TCollisionable>(church_door_text);
	man_e.addTagToEntity<TDescription>(church_door_text);	
	man_e.addTagToEntity<TNotRenderizable>(church_door_text);
	man_e.addTagToEntity<TDoor>(church_door_text);
	man_e.defineCMP<CReference>(church_door_text, CReference{.id_reference = church_door.getID()});
	man_e.defineCMP<CPhysics>(church_door_text, CPhysics{.x = 0.49 , .y = 0.99, .z = -34.61});
	man_e.defineCMP<CRenderGL>(church_door_text, CRenderGL{.modelMatrix = Model("assets/level1/boundingbox_help.obj", glm::vec3(0,0,0))});
	man_e.defineCMP<CSound>(church_door_text, CSound{.s_mgr = &systems.soundito});
	//--------------------------------HOUSE--------------------------------------------//
	////////////// HAUSE -- SOLID -- AND TP 
	//	CMPS :  CRenderGL, CCollision, CPhysics 
	//	TAGS : 	TCollisionable, TTransition

	auto& casa_hub = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision, CIDLvl>();
	man_e.addTagToEntity<TCollisionable>(casa_hub);
	man_e.addTagToEntity<TTransition>(casa_hub);
	//man_e.addTagToEntity<TWall>(casa_hub); cambiar colision y modelo
	man_e.defineCMP<CPhysics>(casa_hub, CPhysics{.x = 33 , .y = -0.2 , .z = -42});
	man_e.defineCMP<CRenderGL>(casa_hub, CRenderGL{.modelMatrix = Model("assets/level2/casa.obj", glm::vec3(0,0,0))});
	man_e.defineCMP<CIDLvl>(casa_hub, CIDLvl{.lvlid = 2});

	//--------------------------------INSTANCES--------------------------------------------//

	////////////////INSTANCIA VALLA PALOS VERTICALES
	//	CMPS:  CRenderGL, CPhysics
	//  TAGS: TInstance, TNotRenderizable
	auto& valla_pico = man_e.createEntity_withCMPS< CRenderGL, CPhysics>();
	man_e.addTagToEntity<TInstance>(valla_pico);
	man_e.addTagToEntity<TNotRenderizable>(valla_pico);
	man_e.defineCMP<CRenderGL>(valla_pico, CRenderGL{.modelMatrix= Model("assets/level1/Valla_pico.obj", glm::vec3(0,0,0)),.amount=0, .instancePath="assets/level1/instances_Valla_pico.txt"});
	////////////////INSTANCIA VALLA MADERAS HORIZONTALES
	//	CMPS:  CRenderGL, CPhysics
	//  TAGS: TInstance, TNotRenderizable
	auto& valla_tablones = man_e.createEntity_withCMPS< CRenderGL, CPhysics>();
	man_e.addTagToEntity<TInstance>(valla_tablones);
	man_e.addTagToEntity<TNotRenderizable>(valla_tablones);
	man_e.defineCMP<CRenderGL>(valla_tablones, CRenderGL{.modelMatrix= Model("assets/level1/Valla_tablones.obj", glm::vec3(0,-1,0)),.amount=0, .instancePath="assets/level1/instances_Valla_tablones.txt"});

	auto& maiz = man_e.createEntity_withCMPS< CRenderGL, CPhysics>();
	man_e.addTagToEntity<TInstance>(maiz);
	man_e.addTagToEntity<TNotRenderizable>(maiz);
	man_e.defineCMP<CRenderGL>(maiz, CRenderGL{.modelMatrix= Model("assets/level1/Corn.obj", glm::vec3(0,-1,0)),.amount=0, .instancePath="assets/level1/maiz_instances.txt"});

	// Prueba de sonidos

	auto& cuervos_sonido = man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics, CCollision, CSound>();
	man_e.addTagToEntity<TCollisionable>(cuervos_sonido);
	man_e.addTagToEntity<TSEvent>(cuervos_sonido);
	man_e.addTagToEntity<TNotRenderizable>(cuervos_sonido);
	man_e.addTagToEntity<TDescription>(cuervos_sonido);
	man_e.defineCMP<CPhysics>(cuervos_sonido, CPhysics{.x = -13.5  , .y = 1, .z = -33});
	man_e.defineCMP<CRenderGL>(cuervos_sonido, CRenderGL{.modelMatrix = Model("assets/level1/caja2.obj", glm::vec3(0,0,0))});
	man_e.defineCMP<CSound>(cuervos_sonido, CSound{.s_mgr = &systems.soundito, .eventvalue = 4.15f});

	if (man_e.getLevelsStatus().lvl_1_objects_status.size() == 0 ){
		auto& iglesia_sonido = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision, CSound>();
		man_e.addTagToEntity<TNotRenderizable>(iglesia_sonido);
		man_e.addTagToEntity<TCollisionable>(iglesia_sonido);
		man_e.addTagToEntity<TSEvent>(iglesia_sonido);
		man_e.defineCMP<CPhysics>(iglesia_sonido, CPhysics{.x = 1  , .y = 1, .z = -36});
		man_e.defineCMP<CRenderGL>(iglesia_sonido, CRenderGL{.modelMatrix = Model("assets/level1/cube.obj", glm::vec3(0,0,0))});
		man_e.defineCMP<CSound>(iglesia_sonido, CSound{.s_mgr = &systems.soundito, .eventvalue = 0.58f});
	}else{
		auto& iglesia_sonido = man_e.createEntity_withCMPS<>();
		iglesia_sonido.addTag<TNotRenderizable>();
	}

	auto& yesquero = man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics, CCollision, CPng>();
	man_e.addTagToEntity<TCollisionable>(yesquero);
	man_e.addTagToEntity<TScaleBoundingBox>(yesquero);
	man_e.addTagToEntity<Tpickable>(yesquero);
	man_e.addTagToEntity<TYesquero>(yesquero);
	man_e.addTagToEntity<TDescription>(yesquero);
	man_e.defineCMP<CPhysics>(yesquero, CPhysics{.x =5.1, .y=0 ,.z= -43.8});
	man_e.getEntityCMP<CRenderGL>(yesquero).modelMatrix.Rotate(90,0,0,1);
	man_e.defineCMP<CRenderGL>(yesquero, CRenderGL{.modelMatrix = Model("assets/level1/aceite.obj", glm::vec3(0,0,0))});


	//auto& pruebarepo = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	////man_e.addTagToEntity<TNotRenderizable>(pruebarepo );
	//man_e.addTagToEntity<TCollisionable>(pruebarepo );
	//man_e.addTagToEntity<TReposition>(pruebarepo );
	//man_e.defineCMP<CPhysics>(pruebarepo , CPhysics{.x= 4 , .y = 0.82, .z = -33 });
	//man_e.defineCMP<CRenderGL>(pruebarepo , CRenderGL{.modelMatrix = Model("assets/level1/cube.obj", glm::vec3(0,0,0))});

	//auto& yesquero2 = man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics, CCollision, CPng>();
	//man_e.addTagToEntity<TCollisionable>(yesquero2);
	//man_e.addTagToEntity<TScaleBoundingBox>(yesquero2);
	//man_e.addTagToEntity<Tpickable>(yesquero2);
	//man_e.addTagToEntity<TYesquero>(yesquero2);
	//man_e.addTagToEntity<TDescription>(yesquero2);
	//man_e.defineCMP<CPhysics>(yesquero2, CPhysics{.x =04.66, .y=0 ,.z= -33.45});
	//man_e.getEntityCMP<CRenderGL>(yesquero2).modelMatrix.Rotate(90,0,0,1);
	//man_e.defineCMP<CRenderGL>(yesquero2, CRenderGL{.modelMatrix = Model("assets/level1/aceite.obj", glm::vec3(0,0,0))});
	// prueba de texto en modo 0 descripcion estatica
	//auto& prueba1 = man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics, CCollision>();
	//man_e.addTagToEntity<TCollisionable>(prueba1);
	//man_e.addTagToEntity<TScaleBoundingBox>(prueba1);
	//man_e.addTagToEntity<TDescription>(prueba1);
	//man_e.defineCMP<CPhysics>(prueba1, CPhysics{.x =0, .y=0 ,.z= -7});
	//man_e.defineCMP<CRenderGL>(prueba1, CRenderGL{.modelMatrix = Model("assets/level1/cube.obj", glm::vec3(0,0,0))});
	//prueba de texto en modo 1 descripcion en doble fila
	//auto& prueba2 = man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics, CCollision>();
	//man_e.addTagToEntity<TCollisionable>(prueba2);
	//man_e.addTagToEntity<TScaleBoundingBox>(prueba2);
	//man_e.addTagToEntity<TDescription>(prueba2);
	//man_e.defineCMP<CPhysics>(prueba2, CPhysics{.x =0, .y=0 ,.z= -17});
	//man_e.defineCMP<CRenderGL>(prueba2, CRenderGL{.modelMatrix = Model("assets/level1/cube.obj", glm::vec3(0,0,0))});
	//prueba de texto en dialogo	
	//auto& prueba3 = man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics, CCollision>();
	//man_e.addTagToEntity<TCollisionable>(prueba3);
	//man_e.addTagToEntity<TScaleBoundingBox>(prueba3);
	//man_e.addTagToEntity<TDescription>(prueba3);
	//man_e.defineCMP<CPhysics>(prueba3, CPhysics{.x =0, .y=0 ,.z= -27});
	//man_e.defineCMP<CRenderGL>(prueba3, CRenderGL{.modelMatrix = Model("assets/level1/cube.obj", glm::vec3(0,0,0))});
	//prueba de tiempo de aparicion 1 sola vez 
	//auto& prueba4 = man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics, CCollision>();
	//man_e.addTagToEntity<TCollisionable>(prueba4);
	//man_e.addTagToEntity<TScaleBoundingBox>(prueba4);
	//man_e.addTagToEntity<TDescription>(prueba4);
	//man_e.defineCMP<CPhysics>(prueba4, CPhysics{.x =10, .y=0 ,.z= -27});
	//man_e.defineCMP<CRenderGL>(prueba4, CRenderGL{.modelMatrix = Model("assets/level1/cube.obj", glm::vec3(0,0,0))});
	//
	//TEXTOS DE LAS ENTIDADES DE PRUEBA
	//man_e.defineCMP<CInformation>(prueba1,CInformation{.type_of_text = 0, .description="una linea de texto"});
	//man_e.defineCMP<CInformation>(prueba2,CInformation{.type_of_text = 1, .text_list{"HOLA PRIMERA", "HOLA SEGUNDA", ""}});
	//man_e.defineCMP<CInformation>(prueba3,CInformation{.type_of_text = 2, .description{"Ayudame a morir por favor..."}, .text_list{"hola", "que tal", "me importa una mierda", "adios", "pues adios", ""}, .descriptionPickable{"[SPACE] Interact"} });
	//man_e.defineCMP<CInformation>(prueba4,CInformation{.type_of_text = 3, .description{"una y no mas"}});


	auto& texto_1 = man_e.createEntity_withCMPS<CInformation ,CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TDescription>(texto_1);
	man_e.addTagToEntity<TCollisionable>(texto_1);
	man_e.addTagToEntity<TNotRenderizable>(texto_1);
	man_e.defineCMP<CPhysics>(texto_1, CPhysics{.x =7.80, .y=0 ,.z= -11.43});
	man_e.defineCMP<CRenderGL>(texto_1, CRenderGL{.modelMatrix = Model("assets/level1/caja1.obj", glm::vec3(0,0,0))});
	auto& texto_2 = man_e.createEntity_withCMPS<CInformation ,CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TDescription>(texto_2);
	man_e.addTagToEntity<TCollisionable>(texto_2);
	man_e.addTagToEntity<TNotRenderizable>(texto_2);
	man_e.defineCMP<CPhysics>(texto_2, CPhysics{.x =14, .y=0 ,.z= -21.29});
	man_e.defineCMP<CRenderGL>(texto_2, CRenderGL{.modelMatrix = Model("assets/level1/caja2.obj", glm::vec3(0,0,0))});

	auto& texto_cuadro = man_e.createEntity_withCMPS<CInformation ,CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TDescription>(texto_cuadro);
	man_e.addTagToEntity<TCollisionable>(texto_cuadro);
	man_e.addTagToEntity<TScaleBoundingBox>(texto_cuadro);
	man_e.addTagToEntity<TNotRenderizable>(texto_cuadro);
	man_e.defineCMP<CPhysics>(texto_cuadro, CPhysics{.x =5, .y=0 ,.z= -39});
	man_e.defineCMP<CRenderGL>(texto_cuadro, CRenderGL{.modelMatrix = Model("assets/level1/cube.obj", glm::vec3(0,0,0))});


	auto& texto_final1 = man_e.createEntity_withCMPS<CInformation ,CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TDescription>(texto_final1);
	man_e.addTagToEntity<TCollisionable>(texto_final1);
	man_e.addTagToEntity<TNotRenderizable>(texto_final1);
	man_e.defineCMP<CPhysics>(texto_final1, CPhysics{.x = 12 , .y = -0.2 , .z = -42});
	man_e.defineCMP<CRenderGL>(texto_final1, CRenderGL{.modelMatrix = Model("assets/level1/caja1.obj", glm::vec3(0,0,0))});
	auto& texto_final2 = man_e.createEntity_withCMPS<CInformation ,CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TDescription>(texto_final2);
	man_e.addTagToEntity<TCollisionable>(texto_final2);
	man_e.addTagToEntity<TScaleBoundingBox>(texto_final2);
	man_e.addTagToEntity<TNotRenderizable>(texto_final2);
	man_e.defineCMP<CPhysics>(texto_final2, CPhysics{.x =18, .y=0 ,.z= -42});
	man_e.defineCMP<CRenderGL>(texto_final2, CRenderGL{.modelMatrix = Model("assets/level1/cube.obj", glm::vec3(0,0,0))});


	auto& save_status = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TCollisionable>(save_status);
	man_e.addTagToEntity<TSaveStatus>(save_status);
	man_e.addTagToEntity<TNotRenderizable>(save_status);
	man_e.defineCMP<CPhysics>(save_status, CPhysics{.x =19, .y=0 ,.z= -42});
	man_e.defineCMP<CRenderGL>(save_status, CRenderGL{.modelMatrix = Model("assets/level1/caja1.obj", glm::vec3(0,0,0))});

	
	// DESCRIPTIONS
	man_e.defineCMP<CInformation>(light,CInformation{.description="My salvation" ,.descriptionPickable="[Q] Grab"});
	man_e.defineCMP<CInformation>(coche_txt, CInformation{.description = "I got a little bit more than a flat tire..."});
	man_e.defineCMP<CInformation>(church_door_text, CInformation{.description = "It's locked, needs something", .descriptionPickable="[E] Try to open"});
	man_e.defineCMP<CInformation>(quemable_iglesia_txt,CInformation{.description= "Maybe i can burn it", .descriptionPickable="[E] Burn"});
	man_e.defineCMP<CInformation>(key_church,CInformation{.description="This must be it" ,.descriptionPickable="[E] Grab"});
	man_e.defineCMP<CInformation>(yesquero,CInformation{.description="Refills fuel" ,.descriptionPickable="[E] Grab"});
	man_e.defineCMP<CInformation>(altar_izq_txt,CInformation{.type_of_text = 1 ,.text_list{"'You, LORD, keep my lamp burning;","my God turns my darkness into light. | Psalm 18:28'",""} });
	man_e.defineCMP<CInformation>(altar_drc_txt,CInformation{.description{"this stuff looks very old"} });
	man_e.defineCMP<CInformation>(tumba2_txt,CInformation{.type_of_text = 1 ,.text_list{"'Eleanor Elkins - The love of my life","1943 - 1980'",""} });
	man_e.defineCMP<CInformation>(tumba4_txt,CInformation{.type_of_text = 1 ,.text_list{"'Catherine Elkins - The light of our lives","1964 - 1980'",""} });
	man_e.defineCMP<CInformation>(tumba1_txt,CInformation{.type_of_text = 1 ,.text_list{"'Jacob Elkins","1940 - '",""} });
	man_e.defineCMP<CInformation>(tumba3_txt,CInformation{.type_of_text = 0 ,.description{"'Toby our beloved pet'"} });
	man_e.defineCMP<CInformation>(texto_1,CInformation{.type_of_text = 3 ,.description{"There's got to be someone arround here..."} });
	man_e.defineCMP<CInformation>(texto_2,CInformation{.type_of_text = 3 ,.description{"It's cold out here"}});
	man_e.defineCMP<CInformation>(cuervos_sonido,CInformation{.type_of_text = 3 ,.description{"Well, those look like tombs..."}, .times_to_print_text{150} });
	man_e.defineCMP<CInformation>(texto_cuadro,CInformation{.type_of_text = 1 ,.text_list{"'Lord have mercy'","An old painting signed by 'E.Elkins'",""} });
	man_e.defineCMP<CInformation>(texto_final1,CInformation{.type_of_text = 3 ,.description{"Okay, I can see a house"}, .times_to_print_text{120} });
	man_e.defineCMP<CInformation>(texto_final2,CInformation{.type_of_text = 3 ,.description{"Better be careful... just in case"}, .times_to_print_text{100} });

	//std::cout << "Entities level 1 : " << man_e.getEntityArray().size() <<"\n";
	//std::cout << "ID entity [0] :  " << man_e.getEntityArray()[0].getID() << "\n";
	//std::cout << "ARRAY DE ENTIDADES CON EL STATUS CAMBIADO DE LVL 1" << "\n";
	//for (long unsigned int i=0; i < man_e.getLevelsStatus().lvl_1_objects_status.size() ;++i){
	//	std::cout << "Status changed for id "<< man_e.getLevelsStatus().lvl_1_objects_status[i] << "\n";
	//}
}

void Levels::load_lvl_2(Manentity_type& man_e, Sys& systems, EngineGL& GL){
	GL.camera.LanternIsHeld = true;
	//Descomentar para cuando tengamos que cambiar de lvl
	//	Todas las entidades tienen que tener fisicas para tener las posiciones y poder renderizar
	InitSoundsLvl_2(systems.soundito);
	//--------------------------------PLAYER---------------------------------------------------//
		
	////////////// PLAYER -- Collision box
	//	CMPS :  CRenderGL, CPhysics, CInput, CCollision
	//	TAGS : 	TPlayer, TCollider, TNotRenderizable
	auto& player = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CInput, CCollision, CHealth, CStamina, CSound>();	
	man_e.addTagToEntity<TPlayer>(player);
	man_e.addTagToEntity<TCollider>(player);
	man_e.addTagToEntity<TNotRenderizable>(player); //HACER UN CUBE ACORDE AL PLAYER
	man_e.defineCMP<CPhysics>(player, CPhysics{.x=0, .y=1.5, .z=0});
	
	//man_e.defineCMP<CPhysics>(player, CPhysics{.x=50, .y=1.31, .z=-0.2});
	man_e.defineCMP<CRenderGL>(player, CRenderGL{.modelMatrix= Model("assets/level1/cube.obj", glm::vec3(0,1.5,-3))});
	man_e.defineCMP<CSound>(player, CSound{.s_mgr = &systems.soundito, .name{"surface"}, .eventvalue = 0,});
	GL.camera.Position = { 0, 1.50 , 0 };
	man_e.getInventory().clear();
	//std::cout << man_e.getEntityCMP<CPhysics>(player).x << "  " << man_e.getEntityCMP<CPhysics>(player).z << "\n";

	////////////// PLAYER -- Model
	//	CMPS :  CRenderGL, CPhysics
	//	TAGS : 	TPlayer
	auto& player_model = man_e.createEntity_withCMPS<CRenderGL, CPhysics>();	
	man_e.addTagToEntity<TPlayer>(player_model);
	//man_e.defineCMP<CPhysics>(player_model, CPhysics{.x=4, .z= -4});
	man_e.defineCMP<CRenderGL>(player_model, CRenderGL{.modelMatrix= Model("assets/level1/brazo.obj", glm::vec3(0.7, -0.5, -2))}); 
	man_e.getEntityCMP<CRenderGL>(player_model).modelMatrix.Scale(1.6,2,2);
	//man_e.getEntityCMP<CRenderGL>(player_model).modelMatrix.Rotate(0, 0,1,0);
	////////////// PLAYER -- Model Candil with light
	//	CMPS :  CRenderGL, CPhysics, CPointLight
	//	TAGS : 	TPlayer
	auto& light = man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics, CPointLight, CHealth, CSound, CCollision>(); //MIRAR BIEN
	man_e.addTagToEntity<TPlayer>(light);
	man_e.addTagToEntity<TLantern>(light);
	man_e.addTagToEntity<TCollisionable>(light);
	//man_e.addTagToEntity<Tpickable>(light);
	man_e.addTagToEntity<TScaleBoundingBox>(light);
	//man_e.addTagToEntity<TNotRenderizable>(light);
	man_e.defineCMP<CPhysics>(light,  CPhysics{.x=0.8, .y=0, .z=-1});
	man_e.defineCMP<CRenderGL>(light, CRenderGL{.modelMatrix = Model("assets/level1/Candil.obj", glm::vec3(0.8, -0.7, 0))});
	man_e.defineCMP<CSound>(light, CSound{.s_mgr= &systems.soundito}); 
	man_e.getEntityCMP<CRenderGL>(light).modelMatrix.Scale(5,6,5);
	man_e.getEntityCMP<CRenderGL>(light).modelMatrix.Rotate(90, 0,1,0);
	man_e.defineCMP<CPointLight>(light, CPointLight{1.9,0.0,0.0,0.9,0.9,0.9,0.11,0.11,0.11,1,0.7,0.14,true});
	man_e.getEntityCMP<CPointLight>(light).setOnLamp();

	//--------------------------------ENEMY---------------------------------------------------//

	////////////// ENEMY -- Enemy 1 with IA 
	//	CMPS :  CRenderGL, CIA, CPhysics
	//	TAGS : 	TEnemy
	auto& enemy = man_e.createEntity_withCMPS<CRenderGL, CIA, CPhysics, CSound>();
	man_e.addTagToEntity<TEnemy>(enemy);
	man_e.defineCMP<CPhysics>(enemy, CPhysics{.x = 50, .y = 0, .z = -1 , .vx = 0});
	man_e.defineCMP<CIA>(enemy, CIA{.dt = &systems.dtree, .targets{
		
		glm::vec3{19.48f,  1.f,  -13.12f},
		glm::vec3{31.40f,  1.f,  -12.67f},
		glm::vec3{32.f  ,  1.f,  -28.55f},
		glm::vec3{49.27f,  1.f,  -20.82f},
		glm::vec3{49.72f,  1.f,   13.10f},
		glm::vec3{62.25f,  1.f,   24.91f},
		glm::vec3{50.f  ,  1.f,   36.65f},
		glm::vec3{29.93f,  1.f,   35.59f},
		glm::vec3{30.37f,  1.f,   22.42f},
		glm::vec3{26.10f,  1.f,   12.49f},
		glm::vec3{14.11f,  1.f,    3.95f}
			
		}
	});

	man_e.defineCMP<CSound>(enemy, CSound{.s_mgr = &systems.soundito});
	man_e.getEntityCMP<CRenderGL>(enemy).modelMatrix = Model("assets/level1/enemigo_prov.obj", glm::vec3(0, 0, 0));
	man_e.getEntityCMP<CRenderGL>(enemy).modelMatrix.Rotate(90, 0,1,0);
	man_e.getEntityCMP<CRenderGL>(enemy).modelMatrix.Scale(0.5,0.5,0.5);

	
	auto& escenario = man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics>();	
	man_e.defineCMP<CRenderGL>(escenario, CRenderGL{ .modelMatrix = Model("assets/level2/Mapa2_Completo_Sin_Vallas2.obj", glm::vec3(0,0,0))});
	

	//---------------------------DEFINICION DE LOS MODELOS EN LVL2--------------------------------//

	auto& balancin  = man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TCollisionable>(balancin);
	man_e.addTagToEntity<TWall>(balancin);
	man_e.defineCMP<CRenderGL>(balancin, CRenderGL{ .modelMatrix = Model("assets/level2/Balancin.obj", glm::vec3(0, 0, 0))});
	man_e.defineCMP<CPhysics>(balancin, CPhysics{.x = 25.53, .y = 0.66, .z = 19.23});

	auto& columpio  = man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TCollisionable>(columpio);
	man_e.addTagToEntity<TWall>(columpio);
	man_e.defineCMP<CRenderGL>(columpio, CRenderGL{ .modelMatrix = Model("assets/level2/Columpios.obj", glm::vec3(0, 0, 0))});
	man_e.defineCMP<CPhysics>(columpio, CPhysics{.x = 16.13, .y = 1.65, .z = 20.82});
//Colisiones por pensar
	auto& arenero 	= man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TCollisionable>(arenero);
	man_e.addTagToEntity<TWall>(arenero);
	man_e.defineCMP<CRenderGL>(arenero, CRenderGL{ .modelMatrix = Model("assets/level2/Arenero.obj", glm::vec3(0, 0, 0))});
	man_e.defineCMP<CPhysics>(arenero, CPhysics{.x = 19.43, .y = 0.06, .z = 14.11});
	
	auto& pozo 		= man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics>();
	man_e.defineCMP<CRenderGL>(pozo, CRenderGL{ .modelMatrix = Model("assets/level2/pozo_basic.obj", glm::vec3(0, 0, 0))});
	man_e.defineCMP<CPhysics>(pozo, CPhysics{.x = 36.80, .y = 0.85, .z = 22.88});
	
	auto& pozo_coli = man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TCollisionable>(pozo_coli);
	man_e.addTagToEntity<TWall>(pozo_coli);
	man_e.addTagToEntity<TNotRenderizable>(pozo_coli);
	man_e.defineCMP<CRenderGL>(pozo_coli, CRenderGL{ .modelMatrix = Model("assets/level2/Pozo_Coli.obj", glm::vec3(0, 0, 0))});
	man_e.defineCMP<CPhysics>(pozo_coli, CPhysics{.x = 36.80, .y = 0.85, .z = 22.88});


	auto& caperro 	= man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TCollisionable>(caperro);
	man_e.addTagToEntity<TWall>(caperro);
	man_e.defineCMP<CRenderGL>(caperro, CRenderGL{ .modelMatrix = Model("assets/level2/Casita_Perro.obj", glm::vec3(0, 0 , 0))});
	man_e.defineCMP<CPhysics>(caperro, CPhysics{.x = 31.55, .y = 0.02, .z = -6.02});

	// PUERTA DE LAS VALLAS

	auto& pvalla 	= man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TCollisionable>(pvalla);
	man_e.addTagToEntity<TWall>(pvalla);
	man_e.defineCMP<CRenderGL>(pvalla, CRenderGL{ .modelMatrix = Model("assets/level2/PValla1.obj", glm::vec3(0 , 0 , 0))});
	man_e.defineCMP<CPhysics>(pvalla, CPhysics{.x = 58.99, .y = 1.24, .z = -21.82});

	auto& pvalla2 	= man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TCollisionable>(pvalla2);
	man_e.addTagToEntity<TWall>(pvalla2);
	man_e.defineCMP<CRenderGL>(pvalla2, CRenderGL{ .modelMatrix = Model("assets/level2/PValla2.obj", glm::vec3(0, 0, 0))});
	man_e.defineCMP<CPhysics>(pvalla2, CPhysics{.x = 58.97, .y = 0, .z = -26.76});

	auto& pvalla3 	= man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TCollisionable>(pvalla3);
	man_e.addTagToEntity<TWall>(pvalla3);
	man_e.defineCMP<CRenderGL>(pvalla3, CRenderGL{ .modelMatrix = Model("assets/level2/PValla3.obj", glm::vec3(0, 0, 0))});
	man_e.defineCMP<CPhysics>(pvalla3, CPhysics{.x = 58.88, .y = 1.25, .z = -31.72});

	//CULTIVOS

	auto& cultivo 	= man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics>();
	man_e.defineCMP<CRenderGL>(cultivo, CRenderGL{ .modelMatrix = Model("assets/level2/Campo.obj", glm::vec3(0, 0 , 0))});
	man_e.defineCMP<CPhysics>(cultivo, CPhysics{.x = 13.56, .y = 0, .z = -23.0});

	auto& cultivo2 	= man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics>();
	man_e.defineCMP<CRenderGL>(cultivo2, CRenderGL{ .modelMatrix = Model("assets/level2/Campo.obj", glm::vec3(0, 0 , 0))});
	man_e.defineCMP<CPhysics>(cultivo2, CPhysics{.x = 25.39, .y = 0, .z = -23.0});

	//VALLAS

	////////////////INSTANCIA VALLA PALOS VERTICALES
	//	CMPS:  CRenderGL, CPhysics
	//  TAGS: TInstance, TNotRenderizable
	auto& valla_pico = man_e.createEntity_withCMPS< CRenderGL, CPhysics>();
	man_e.addTagToEntity<TInstance>(valla_pico);
	man_e.addTagToEntity<TNotRenderizable>(valla_pico);
	man_e.defineCMP<CRenderGL>(valla_pico, CRenderGL{.modelMatrix= Model("assets/level1/Valla_pico.obj", glm::vec3(0,0,0)),.amount=0, .instancePath="assets/level2/Instancia_Valla_pico22.txt"});
	////////////////INSTANCIA VALLA MADERAS HORIZONTALES
	//	CMPS:  CRenderGL, CPhysics
	//  TAGS: TInstance, TNotRenderizable
	auto& valla_tablones = man_e.createEntity_withCMPS< CRenderGL, CPhysics>();
	man_e.addTagToEntity<TInstance>(valla_tablones);
	man_e.addTagToEntity<TNotRenderizable>(valla_tablones);
	man_e.defineCMP<CRenderGL>(valla_tablones, CRenderGL{.modelMatrix= Model("assets/level1/Valla_tablones.obj", glm::vec3(0,-1,0)),.amount=0, .instancePath="assets/level2/Instancia_Valla_tablon22.txt"});

	auto& maiz = man_e.createEntity_withCMPS< CRenderGL, CPhysics>();
	man_e.addTagToEntity<TInstance>(maiz);
	man_e.addTagToEntity<TNotRenderizable>(maiz);
	man_e.defineCMP<CRenderGL>(maiz, CRenderGL{.modelMatrix= Model("assets/level1/Corn.obj", glm::vec3(0,-1,0)),.amount=0, .instancePath="assets/level2/Instancia_corn222.txt"});
	
	//POSTE DE DIRECCION

	auto& poste 	= man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics>();
	man_e.defineCMP<CRenderGL>(poste, CRenderGL{ .modelMatrix = Model("assets/level2/Direccion_Poste.obj", glm::vec3(0, 0 , 0))});
	man_e.defineCMP<CPhysics>(poste, CPhysics{.x = 15.08, .y = 1.94, .z = -1.76});

	// CASA

	auto& casa 		= man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics>();
	man_e.defineCMP<CRenderGL>(  casa, CRenderGL{ .modelMatrix = Model("assets/level2/casa.obj", glm::vec3(0, 0 , 0))});
	man_e.defineCMP<CPhysics>(   casa, CPhysics{.x = 36.45, .y = -0.07, .z = 1.14});

	auto& col_casa = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(col_casa );
	man_e.addTagToEntity<TCollisionable>(col_casa );
	man_e.addTagToEntity<TWall>(col_casa );
	man_e.defineCMP<CPhysics>(col_casa , CPhysics{.x= 36.49 , .y = 1.64, .z = -2.77 });
	man_e.defineCMP<CRenderGL>(col_casa , CRenderGL{.modelMatrix = Model("assets/level2/Casa_Coli1.obj", glm::vec3(0,0,0))});
	auto& col_casa2 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(col_casa2 );
	man_e.addTagToEntity<TCollisionable>(col_casa2 );
	man_e.addTagToEntity<TWall>(col_casa2 );
	man_e.defineCMP<CPhysics>(col_casa2 , CPhysics{.x= 42.74 , .y = 1.64, .z = 2.25 });
	man_e.defineCMP<CRenderGL>(col_casa2 , CRenderGL{.modelMatrix = Model("assets/level2/Casa_Coli2.obj", glm::vec3(0,0,0))});
	auto& col_casa3 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(col_casa3 );
	man_e.addTagToEntity<TCollisionable>(col_casa3 );
	man_e.addTagToEntity<TWall>(col_casa3 );
	man_e.defineCMP<CPhysics>(col_casa3 , CPhysics{.x= 35.88 , .y = 1.64, .z = 5.43 });
	man_e.defineCMP<CRenderGL>(col_casa3 , CRenderGL{.modelMatrix = Model("assets/level2/Casa_Coli3.obj", glm::vec3(0,0,0))});
	auto& col_casa4 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(col_casa4 );
	man_e.addTagToEntity<TCollisionable>(col_casa4 );
	man_e.addTagToEntity<TWall>(col_casa4 );
	man_e.defineCMP<CPhysics>(col_casa4 , CPhysics{.x= 35.43 , .y = 1.64, .z = -1.11 });
	man_e.defineCMP<CRenderGL>(col_casa4 , CRenderGL{.modelMatrix = Model("assets/level2/Casa_Coli4.obj", glm::vec3(0,0,0))});

	//COLISIONES DE LAS VALLAS
	auto& coll_valla_0 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_0 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_0 );
	man_e.addTagToEntity<TWall>(coll_valla_0 );
	man_e.defineCMP<CPhysics>(coll_valla_0 , CPhysics{.x= -1.07 , .y = 0.9, .z = 1.90 });
	man_e.defineCMP<CRenderGL>(coll_valla_0 , CRenderGL{.modelMatrix = Model("assets/level2/Valla2_Coli.obj", glm::vec3(0,0,0))});
	auto& coll_valla_1 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_1 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_1 );
	man_e.addTagToEntity<TWall>(coll_valla_1 );
	man_e.defineCMP<CPhysics>(coll_valla_1 , CPhysics{.x= -1.07 , .y = 0.9, .z = -2.30 });
	man_e.defineCMP<CRenderGL>(coll_valla_1 , CRenderGL{.modelMatrix = Model("assets/level2/Valla2_Coli.001.obj", glm::vec3(0,0,0))});
	auto& coll_valla_2 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_2 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_2 );
	man_e.addTagToEntity<TWall>(coll_valla_2 );
	man_e.defineCMP<CPhysics>(coll_valla_2 , CPhysics{.x= 9.03 , .y = 0.9, .z = -17.38 });
	man_e.defineCMP<CRenderGL>(coll_valla_2 , CRenderGL{.modelMatrix = Model("assets/level2/Valla2_Coli.002.obj", glm::vec3(0,0,0))});
	auto& coll_valla_3 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_3 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_3 );
	man_e.addTagToEntity<TWall>(coll_valla_3 );
	man_e.defineCMP<CPhysics>(coll_valla_3 , CPhysics{.x= 9.03 , .y = 0.9, .z = 14.38 });
	man_e.defineCMP<CRenderGL>(coll_valla_3 , CRenderGL{.modelMatrix = Model("assets/level2/Valla2_Coli.003.obj", glm::vec3(0,0,0))});
	//DIAGONAL (PENSANDO SI PONER O NO)
	//auto& coll_valla_4 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	////man_e.addTagToEntity<TNotRenderizable>(coll_valla_4 );
	//man_e.addTagToEntity<TCollisionable>(coll_valla_4 );
	//man_e.addTagToEntity<TWall>(coll_valla_4 );
	//man_e.defineCMP<CPhysics>(coll_valla_4 , CPhysics{.x= 19.03 , .y = 0.9, .z = 33.23 });
	//man_e.defineCMP<CRenderGL>(coll_valla_4 , CRenderGL{.modelMatrix = Model("assets/level2/Valla2_Coli.004.obj", glm::vec3(0,0,0))});

	auto& coll_valla_5 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_5 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_5 );
	man_e.addTagToEntity<TWall>(coll_valla_5 );
	man_e.defineCMP<CPhysics>(coll_valla_5 , CPhysics{.x= 42.81 , .y = 0.9, .z = 40.58 });
	man_e.defineCMP<CRenderGL>(coll_valla_5 , CRenderGL{.modelMatrix = Model("assets/level2/Valla2_Coli.005.obj", glm::vec3(0,0,0))});
	auto& coll_valla_6 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_6 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_6 );
	man_e.addTagToEntity<TWall>(coll_valla_6 );
	man_e.defineCMP<CPhysics>(coll_valla_6 , CPhysics{.x= 52.86 , .y = 0.9, .z = -5.3 });
	man_e.defineCMP<CRenderGL>(coll_valla_6 , CRenderGL{.modelMatrix = Model("assets/level2/Valla2_Coli.006.obj", glm::vec3(0,0,0))});
	auto& coll_valla_7 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_7 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_7 );
	man_e.addTagToEntity<TWall>(coll_valla_7 );
	man_e.defineCMP<CPhysics>(coll_valla_7 , CPhysics{.x= 66.57 , .y = 0.9, .z = 25.15 });
	man_e.defineCMP<CRenderGL>(coll_valla_7 , CRenderGL{.modelMatrix = Model("assets/level2/Valla2_Coli.007.obj", glm::vec3(0,0,0))});
	auto& coll_valla_8 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_8 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_8 );
	man_e.addTagToEntity<TWall>(coll_valla_8 );
	man_e.defineCMP<CPhysics>(coll_valla_8 , CPhysics{.x= 49.07 , .y = 0.9, .z = -32.06 });
	man_e.defineCMP<CRenderGL>(coll_valla_8 , CRenderGL{.modelMatrix = Model("assets/level2/Valla2_Coli.008.obj", glm::vec3(0,0,0))});
	auto& coll_valla_9 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_9 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_9 );
	man_e.addTagToEntity<TWall>(coll_valla_9 );
	man_e.defineCMP<CPhysics>(coll_valla_9 , CPhysics{.x= 72.73 , .y = 0.9, .z = -21.51 });
	man_e.defineCMP<CRenderGL>(coll_valla_9 , CRenderGL{.modelMatrix = Model("assets/level2/Valla2_Coli.009.obj", glm::vec3(0,0,0))});
	auto& coll_valla_10 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(coll_valla_10 );
	man_e.addTagToEntity<TCollisionable>(coll_valla_10 );
	man_e.addTagToEntity<TWall>(coll_valla_10 );
	man_e.defineCMP<CPhysics>(coll_valla_10 , CPhysics{.x= 59.87 , .y = 0.9, .z = 10.88 });
	man_e.defineCMP<CRenderGL>(coll_valla_10 , CRenderGL{.modelMatrix = Model("assets/level2/Valla2_Coli.010.obj", glm::vec3(0,0,0))});
	//DIAGONALES
	//auto& coll_valla_11 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	////man_e.addTagToEntity<TNotRenderizable>(coll_valla_11 );
	//man_e.addTagToEntity<TCollisionable>(coll_valla_11 );
	//man_e.addTagToEntity<TWall>(coll_valla_11 );
	//man_e.defineCMP<CPhysics>(coll_valla_11 , CPhysics{.x= 65.09 , .y = 0.9, .z = -51.16 });
	//man_e.defineCMP<CRenderGL>(coll_valla_11 , CRenderGL{.modelMatrix = Model("assets/level2/Valla2_Coli.011.obj", glm::vec3(0,0,0))});
	//auto& coll_valla_12 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	////man_e.addTagToEntity<TNotRenderizable>(coll_valla_12 );
	//man_e.addTagToEntity<TCollisionable>(coll_valla_12 );
	//man_e.addTagToEntity<TWall>(coll_valla_12 );
	//man_e.defineCMP<CPhysics>(coll_valla_12 , CPhysics{.x= 75.37 , .y = 0.9, .z = 50.74 });
	//man_e.defineCMP<CRenderGL>(coll_valla_12 , CRenderGL{.modelMatrix = Model("assets/level2/Valla2_Coli.012.obj", glm::vec3(0,0,0))});

	auto& yesquero = man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics, CCollision, CPng>();
	man_e.addTagToEntity<TCollisionable>(yesquero);
	man_e.addTagToEntity<TScaleBoundingBox>(yesquero);
	man_e.addTagToEntity<Tpickable>(yesquero);
	man_e.addTagToEntity<TYesquero>(yesquero);
	man_e.addTagToEntity<TDescription>(yesquero);
	man_e.defineCMP<CPhysics>(yesquero, CPhysics{.x =15, .y=0 ,.z= -1});
	man_e.getEntityCMP<CRenderGL>(yesquero).modelMatrix.Rotate(90,0,0,1);
	man_e.defineCMP<CRenderGL>(yesquero, CRenderGL{.modelMatrix = Model("assets/level1/aceite.obj", glm::vec3(0,0,0))});
	auto& yesquero2 = man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TCollisionable>(yesquero2);
	man_e.addTagToEntity<TScaleBoundingBox>(yesquero2);
	man_e.addTagToEntity<Tpickable>(yesquero2);
	man_e.addTagToEntity<TYesquero>(yesquero2);
	man_e.addTagToEntity<TDescription>(yesquero2);
	man_e.defineCMP<CPhysics>(yesquero2, CPhysics{.x =5.1, .y=0 ,.z= -43.8});
	man_e.getEntityCMP<CRenderGL>(yesquero2).modelMatrix.Rotate(90,0,0,1);
	man_e.defineCMP<CRenderGL>(yesquero2, CRenderGL{.modelMatrix = Model("assets/level1/aceite.obj", glm::vec3(0,0,0))});


	//auto& debug 		=  man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision, CIDLvl>();
	//man_e.addTagToEntity<TCollisionable>(debug);
	////man_e.addTagToEntity<TWall>(debug );
	//man_e.addTagToEntity<TTransition>(debug);
	//man_e.defineCMP<CPhysics>(debug, CPhysics{.x=20, .y=1, .z=-50});
	//man_e.defineCMP<CRenderGL>(debug , CRenderGL{.modelMatrix = Model("assets/cube.obj", glm::vec3(0,0,0))});
	//man_e.defineCMP<CIDLvl>(debug, CIDLvl{.lvlid = 1});
//
	//man_e.getEntityCMP<CRenderGL>(debug).modelMatrix.Scale(20,20,20);

	//Transition entity

	auto& transitionlvl2 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision, CIDLvl>();
	//man_e.addTagToEntity<TNotRenderizable>(transitionlvl2 );
	man_e.addTagToEntity<TCollisionable>(transitionlvl2);
	//man_e.addTagToEntity<TWall>(transitionlvl2 );
	man_e.addTagToEntity<TTransition>(transitionlvl2);
	man_e.defineCMP<CPhysics>(transitionlvl2, CPhysics{.x=-6.5, .y=1.31, .z=-0.2});
	man_e.defineCMP<CRenderGL>(transitionlvl2 , CRenderGL{.modelMatrix = Model("assets/level1/Transition_Colision.obj", glm::vec3(0,0,0))});
	man_e.defineCMP<CIDLvl>(transitionlvl2, CIDLvl{.lvlid = 1});
	
// 	-----------------------------------------------------------------------------
	
	man_e.defineCMP<CInformation>(light,CInformation{.description="My salvation" ,.descriptionPickable="[Q] Grab"});
	man_e.defineCMP<CInformation>(yesquero, CInformation{.description="Refills fuel" ,.descriptionPickable="[E] Grab"});
	man_e.defineCMP<CInformation>(yesquero2,CInformation{.description="Refills fuel" ,.descriptionPickable="[E] Grab"});
}

void Levels::load_lvl_3(Manentity_type& man_e, Sys& systems, EngineGL& GL){
	InitSoundsLvl_3(systems.soundito);

	//createPlayer(man_e, systems, GL);

	auto& player = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CInput, CCollision, CHealth, CStamina, CSound>();	
	man_e.addTagToEntity<TPlayer>(player);
	man_e.addTagToEntity<TCollider>(player);
	man_e.addTagToEntity<TNotRenderizable>(player); //HACER UN CUBE ACORDE AL PLAYER
	man_e.defineCMP<CPhysics>(player, CPhysics{.x=0, .y=1.5, .z=-4});
	man_e.defineCMP<CRenderGL>(player, CRenderGL{.modelMatrix= Model("assets/level1/cube.obj", glm::vec3(0,1.5,-3))});
	man_e.defineCMP<CSound>(player, CSound{.s_mgr = &systems.soundito, .name{"surface"}, .eventvalue = 0,});

	GL.camera.Position = { 0, 1.5, -4};
	////////////// PLAYER -- Model
	//	CMPS :  CRenderGL, CPhysics
	//	TAGS : 	TPlayer
	auto& player_model = man_e.createEntity_withCMPS<CRenderGL, CPhysics>();	
	man_e.addTagToEntity<TPlayer>(player_model);
	man_e.addTagToEntity<TNotRenderizable>(player_model);
	//man_e.defineCMP<CPhysics>(player_model, CPhysics{.x=4, .z= -4});
	man_e.defineCMP<CRenderGL>(player_model, CRenderGL{.modelMatrix= Model("assets/level1/brazo.obj", glm::vec3(0.7, -0.5, -2))}); 
	man_e.getEntityCMP<CRenderGL>(player_model).modelMatrix.Scale(1.6,2,2);
	//man_e.getEntityCMP<CRenderGL>(player_model).modelMatrix.Rotate(0, 0,1,0);
	////////////// PLAYER -- Model Candil with light
	//	CMPS :  CRenderGL, CPhysics, CPointLight
	//	TAGS : 	TPlayer
	auto& light = man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics, CPointLight, CHealth, CSound, CCollision>(); //MIRAR BIEN
	//man_e.addTagToEntity<TPlayer>(light);
	man_e.addTagToEntity<TLantern>(light);
	man_e.addTagToEntity<TCollisionable>(light);
	man_e.addTagToEntity<Tpickable>(light);
	man_e.addTagToEntity<TScaleBoundingBox>(light);
	//man_e.addTagToEntity<TNotRenderizable>(light);
	man_e.defineCMP<CPhysics>(light,  CPhysics{.x=0.8, .y=0, .z=-45.5});
	man_e.defineCMP<CRenderGL>(light, CRenderGL{.modelMatrix = Model("assets/level1/Candil.obj", glm::vec3(0.8, -0.7, 0))});
	man_e.defineCMP<CSound>(light, CSound{.s_mgr= &systems.soundito}); 
	man_e.getEntityCMP<CRenderGL>(light).modelMatrix.Scale(5,6,5);
	man_e.getEntityCMP<CRenderGL>(light).modelMatrix.Rotate(90, 0,1,0);
	man_e.defineCMP<CPointLight>(light, CPointLight{1.9,0.0,0.0,0.9,0.9,0.9,0.11,0.11,0.11,1,0.7,0.14,true});
	man_e.getEntityCMP<CPointLight>(light).setOff();

	//ESCENARIO

	auto& escenario = man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics>();	
	man_e.defineCMP<CRenderGL>(escenario, CRenderGL{ .modelMatrix = Model("assets/level3/Casa_Interior_Basic.obj", glm::vec3(0,0,0))});
	
	//PUERTAS DE LA CASA
	auto& puerta = man_e.createEntity_withCMPS<CInformation, CPhysics, CRenderGL, CCollision>();
	man_e.addTagToEntity<TCollisionable>(puerta);
	man_e.addTagToEntity<TWall>(puerta);
	//man_e.addTagToEntity<TDoor>(puerta);
	man_e.defineCMP<CPhysics>(puerta, CPhysics{.x =0.34, .y=0 ,.z= 0.42});
	man_e.defineCMP<CRenderGL>(puerta, CRenderGL{.modelMatrix = Model("assets/level3/Puerta.obj", glm::vec3(0,0,0))});
	auto& puerta2 = man_e.createEntity_withCMPS<CInformation, CPhysics, CRenderGL, CCollision>();
	man_e.addTagToEntity<TCollisionable>(puerta2);
	man_e.addTagToEntity<TWall>(puerta2);
	//man_e.addTagToEntity<TDoor>(puerta2);
	man_e.defineCMP<CPhysics>(puerta2, CPhysics{.x = 0.17, .y=0 ,.z= -2.78});
	man_e.defineCMP<CRenderGL>(puerta2, CRenderGL{.modelMatrix = Model("assets/level3/Puerta.obj", glm::vec3(0,0,0))});
	auto& puerta3 = man_e.createEntity_withCMPS<CInformation, CPhysics, CRenderGL, CCollision>();
	man_e.addTagToEntity<TCollisionable>(puerta3);
	man_e.addTagToEntity<TWall>(puerta3);
	//man_e.addTagToEntity<TDoor>(puerta3);
	man_e.defineCMP<CPhysics>(puerta3, CPhysics{.x = 8.85, .y=0 , .z= -0.78});
	man_e.defineCMP<CRenderGL>(puerta3, CRenderGL{.modelMatrix = Model("assets/level3/Puerta_Rotada.obj", glm::vec3(0,0,0))});
	auto& puerta4 = man_e.createEntity_withCMPS<CInformation, CPhysics, CRenderGL, CCollision>();
	man_e.addTagToEntity<TCollisionable>(puerta4);
	man_e.addTagToEntity<TWall>(puerta4);
	//man_e.addTagToEntity<TDoor>(puerta4);
	man_e.defineCMP<CPhysics>(puerta4, CPhysics{.x = 17.65, .y=0 , .z = 0.65});
	man_e.defineCMP<CRenderGL>(puerta4, CRenderGL{.modelMatrix = Model("assets/level3/Puerta.obj", glm::vec3(0,0,0))});
	auto& puerta5 = man_e.createEntity_withCMPS<CInformation, CPhysics, CRenderGL, CCollision>();
	man_e.addTagToEntity<TCollisionable>(puerta5);
	man_e.addTagToEntity<TWall>(puerta5);
	//man_e.addTagToEntity<TDoor>(puerta5);
	man_e.defineCMP<CPhysics>(puerta5, CPhysics{.x =17, .y=0 , .z= -13.36});
	man_e.defineCMP<CRenderGL>(puerta5, CRenderGL{.modelMatrix = Model("assets/level3/Puerta.obj", glm::vec3(0,0,0))});
	auto& puerta6 = man_e.createEntity_withCMPS<CInformation, CPhysics, CRenderGL, CCollision>();
	man_e.addTagToEntity<TCollisionable>(puerta6);
	man_e.addTagToEntity<TWall>(puerta6);
	//man_e.addTagToEntity<TDoor>(puerta6);
	man_e.defineCMP<CPhysics>(puerta6, CPhysics{.x =12.06, .y=0 , .z= -10.06});
	man_e.defineCMP<CRenderGL>(puerta6, CRenderGL{.modelMatrix = Model("assets/level3/Puerta_Rotada.obj", glm::vec3(0,0,0))});
	
	//COLISIONES INTERIOR CASA

	auto& casa_colision = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(casa_colision );
	man_e.addTagToEntity<TCollisionable>(casa_colision );
	man_e.addTagToEntity<TWall>(casa_colision );
	man_e.defineCMP<CPhysics>(casa_colision , CPhysics{.x= -3.23 , .y = 1, .z = -6.67});
	man_e.defineCMP<CRenderGL>(casa_colision , CRenderGL{.modelMatrix = Model("assets/level3/IntCasa_Coli.obj", glm::vec3(0,0,0))});
	auto& casa_colision1 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(casa_colision1 );
	man_e.addTagToEntity<TCollisionable>(casa_colision1 );
	man_e.addTagToEntity<TWall>(casa_colision1 );
	man_e.defineCMP<CPhysics>(casa_colision1 , CPhysics{.x= 6.45, .y = 1, .z = -13.45});
	man_e.defineCMP<CRenderGL>(casa_colision1 , CRenderGL{.modelMatrix = Model("assets/level3/IntCasa_Coli.001.obj", glm::vec3(0,0,0))}); 
	auto& casa_colision2 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(casa_colision2 );
	man_e.addTagToEntity<TCollisionable>(casa_colision2 );
	man_e.addTagToEntity<TWall>(casa_colision2 );
	man_e.defineCMP<CPhysics>(casa_colision2 , CPhysics{.x= 18.84 , .y = 1, .z = -13.41});
	man_e.defineCMP<CRenderGL>(casa_colision2 , CRenderGL{.modelMatrix = Model("assets/level3/IntCasa_Coli.002.obj", glm::vec3(0,0,0))});
	auto& casa_colision3 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(casa_colision3 );
	man_e.addTagToEntity<TCollisionable>(casa_colision3 );
	man_e.addTagToEntity<TWall>(casa_colision3 );
	man_e.defineCMP<CPhysics>(casa_colision3 , CPhysics{.x= 8.87 , .y = 1, .z = 3.33});
	man_e.defineCMP<CRenderGL>(casa_colision3 , CRenderGL{.modelMatrix = Model("assets/level3/IntCasa_Coli.003.obj", glm::vec3(0,0,0))});
	auto& casa_colision4 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(casa_colision4 );
	man_e.addTagToEntity<TCollisionable>(casa_colision4 );
	man_e.addTagToEntity<TWall>(casa_colision4 );
	man_e.defineCMP<CPhysics>(casa_colision4 , CPhysics{.x= 20.32 , .y = 1, .z = -3.13});
	man_e.defineCMP<CRenderGL>(casa_colision4 , CRenderGL{.modelMatrix = Model("assets/level3/IntCasa_Coli.004.obj", glm::vec3(0,0,0))});
	auto& casa_colision5 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(casa_colision5 );
	man_e.addTagToEntity<TCollisionable>(casa_colision5 );
	man_e.addTagToEntity<TWall>(casa_colision5 );
	man_e.defineCMP<CPhysics>(casa_colision5 , CPhysics{.x= 14.59 , .y = 1, .z = 7.23});
	man_e.defineCMP<CRenderGL>(casa_colision5 , CRenderGL{.modelMatrix = Model("assets/level3/IntCasa_Coli.005.obj", glm::vec3(0,0,0))});
	auto& casa_colision6 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(casa_colision6 );
	man_e.addTagToEntity<TCollisionable>(casa_colision6 );
	man_e.addTagToEntity<TWall>(casa_colision6 );
	man_e.defineCMP<CPhysics>(casa_colision6 , CPhysics{.x= 4.65, .y = 1, .z = 0.45});
	man_e.defineCMP<CRenderGL>(casa_colision6 , CRenderGL{.modelMatrix = Model("assets/level3/IntCasa_Coli.006.obj", glm::vec3(0,0,0))});
	auto& casa_colision7 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(casa_colision7 );
	man_e.addTagToEntity<TCollisionable>(casa_colision7 );
	man_e.addTagToEntity<TWall>(casa_colision7 );
	man_e.defineCMP<CPhysics>(casa_colision7 , CPhysics{.x= -1.9456716775894165 , .y = 1, .z = -2.7918996810913086});
	man_e.defineCMP<CRenderGL>(casa_colision7 , CRenderGL{.modelMatrix = Model("assets/level3/IntCasa_Coli.007.obj", glm::vec3(0,0,0))});
	auto& casa_colision8 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(casa_colision8 );
	man_e.addTagToEntity<TCollisionable>(casa_colision8 );
	man_e.addTagToEntity<TWall>(casa_colision8 );
	man_e.defineCMP<CPhysics>(casa_colision8 , CPhysics{.x= -1.9312962293624878, .y = 1, .z = 0.4554486870765686});
	man_e.defineCMP<CRenderGL>(casa_colision8 , CRenderGL{.modelMatrix = Model("assets/level3/IntCasa_Coli.008.obj", glm::vec3(0,0,0))});
	auto& casa_colision9 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(casa_colision9 );
	man_e.addTagToEntity<TCollisionable>(casa_colision9 );
	man_e.addTagToEntity<TWall>(casa_colision9 );
	man_e.defineCMP<CPhysics>(casa_colision9 , CPhysics{.x= 8.042163848876953, .y = 1, .z = -2.7918992042541504});
	man_e.defineCMP<CRenderGL>(casa_colision9 , CRenderGL{.modelMatrix = Model("assets/level3/IntCasa_Coli.009.obj", glm::vec3(0,0,0))});
	auto& casa_colision10 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(casa_colision10 );
	man_e.addTagToEntity<TCollisionable>(casa_colision10 );
	man_e.addTagToEntity<TWall>(casa_colision10 );
	man_e.defineCMP<CPhysics>(casa_colision10 , CPhysics{.x= 12.10 , .y = 1, .z = -6.36});
	man_e.defineCMP<CRenderGL>(casa_colision10 , CRenderGL{.modelMatrix = Model("assets/level3/IntCasa_Coli.010.obj", glm::vec3(0,0,0))});
	auto& casa_colision11 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(casa_colision11 );
	man_e.addTagToEntity<TCollisionable>(casa_colision11 );
	man_e.addTagToEntity<TWall>(casa_colision11 );
	man_e.defineCMP<CPhysics>(casa_colision11 , CPhysics{.x= 14.36 , .y = 1, .z = -1.01});
	man_e.defineCMP<CRenderGL>(casa_colision11 , CRenderGL{.modelMatrix = Model("assets/level3/IntCasa_Coli.011.obj", glm::vec3(0,0,0))});
	auto& casa_colision12 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(casa_colision12 );
	man_e.addTagToEntity<TCollisionable>(casa_colision12 );
	man_e.addTagToEntity<TWall>(casa_colision12 );
	man_e.defineCMP<CPhysics>(casa_colision12 , CPhysics{.x= 12.10 , .y = 1, .z = -12.12});
	man_e.defineCMP<CRenderGL>(casa_colision12 , CRenderGL{.modelMatrix = Model("assets/level3/IntCasa_Coli.012.obj", glm::vec3(0,0,0))});
	auto& casa_colision13 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(casa_colision13 );
	man_e.addTagToEntity<TCollisionable>(casa_colision13 );
	man_e.addTagToEntity<TWall>(casa_colision13 );
	man_e.defineCMP<CPhysics>(casa_colision13 , CPhysics{.x= 18.98 , .y = 1, .z = 0.66});
	man_e.defineCMP<CRenderGL>(casa_colision13 , CRenderGL{.modelMatrix = Model("assets/level3/IntCasa_Coli.013.obj", glm::vec3(0,0,0))});
	auto& casa_colision14 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(casa_colision14 );
	man_e.addTagToEntity<TCollisionable>(casa_colision14 );
	man_e.addTagToEntity<TWall>(casa_colision14 );
	man_e.defineCMP<CPhysics>(casa_colision14 , CPhysics{.x= 15.48 , .y = 1, .z = 0.66});
	man_e.defineCMP<CRenderGL>(casa_colision14 , CRenderGL{.modelMatrix = Model("assets/level3/IntCasa_Coli.014.obj", glm::vec3(0,0,0))});
	auto& casa_colision15 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(casa_colision15 );
	man_e.addTagToEntity<TCollisionable>(casa_colision15 );
	man_e.addTagToEntity<TWall>(casa_colision15 );
	man_e.defineCMP<CPhysics>(casa_colision15 , CPhysics{.x= 8.87 , .y = 1, .z = -2.31});
	man_e.defineCMP<CRenderGL>(casa_colision15 , CRenderGL{.modelMatrix = Model("assets/level3/IntCasa_Coli.015.obj", glm::vec3(0,0,0))});
	auto& casa_colision16 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(casa_colision16 );
	man_e.addTagToEntity<TCollisionable>(casa_colision16 );
	man_e.addTagToEntity<TWall>(casa_colision16 );
	man_e.defineCMP<CPhysics>(casa_colision16 , CPhysics{.x= 18.90 , .y = 1, .z = -2.78});
	man_e.defineCMP<CRenderGL>(casa_colision16 , CRenderGL{.modelMatrix = Model("assets/level3/IntCasa_Coli.016.obj", glm::vec3(0,0,0))});

}

void Levels::load_lvl_4(Manentity_type& man_e, Sys& systems, EngineGL& GL){
	clearLevel(man_e, systems, GL);
//	Todas las entidades tienen que tener fisicas para tener las posiciones y poder renderizar
	InitSoundsLvl_4(systems.soundito);
	//--------------------------------PLAYER---------------------------------------------------//

	////////////// PLAYER -- Collision box
	//	CMPS :  CRenderGL, CPhysics, CInput, CCollision
	//	TAGS : 	TPlayer, TCollider, TNotRenderizable
	auto& player = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CInput, CCollision, CHealth, CStamina, CSound>();	
	man_e.addTagToEntity<TPlayer>(player);
	man_e.addTagToEntity<TCollider>(player);
	man_e.addTagToEntity<TNotRenderizable>(player); //HACER UN CUBE ACORDE AL PLAYER
	man_e.defineCMP<CPhysics>(player, CPhysics{.x=0, .y=1.5, .z=-4});
	man_e.defineCMP<CRenderGL>(player, CRenderGL{.modelMatrix= Model("assets/level1/cube.obj", glm::vec3(0,1.5,-3))});
	man_e.defineCMP<CSound>(player, CSound{.s_mgr = &systems.soundito, .name{"surface"}, .eventvalue = 0,});

	GL.camera.Position = { 0, 1.5, -4};
	////////////// PLAYER -- Model
	//	CMPS :  CRenderGL, CPhysics
	//	TAGS : 	TPlayer
	auto& player_model = man_e.createEntity_withCMPS<CRenderGL, CPhysics>();	
	man_e.addTagToEntity<TPlayer>(player_model);
	man_e.addTagToEntity<TNotRenderizable>(player_model);
	//man_e.defineCMP<CPhysics>(player_model, CPhysics{.x=4, .z= -4});
	man_e.defineCMP<CRenderGL>(player_model, CRenderGL{.modelMatrix= Model("assets/level1/brazo.obj", glm::vec3(0.7, -0.5, -2))}); 
	man_e.getEntityCMP<CRenderGL>(player_model).modelMatrix.Scale(1.6,2,2);
	//man_e.getEntityCMP<CRenderGL>(player_model).modelMatrix.Rotate(0, 0,1,0);
	////////////// PLAYER -- Model Candil with light
	//	CMPS :  CRenderGL, CPhysics, CPointLight
	//	TAGS : 	TPlayer
	auto& light = man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics, CPointLight, CHealth, CSound, CCollision>(); //MIRAR BIEN
	//man_e.addTagToEntity<TPlayer>(light);
	man_e.addTagToEntity<TLantern>(light);
	man_e.addTagToEntity<TCollisionable>(light);
	man_e.addTagToEntity<Tpickable>(light);
	man_e.addTagToEntity<TScaleBoundingBox>(light);
	//man_e.addTagToEntity<TNotRenderizable>(light);
	man_e.defineCMP<CPhysics>(light,  CPhysics{.x=0.8, .y=0, .z=-45.5});
	man_e.defineCMP<CRenderGL>(light, CRenderGL{.modelMatrix = Model("assets/level1/Candil.obj", glm::vec3(0.8, -0.7, 0))});
	man_e.defineCMP<CSound>(light, CSound{.s_mgr= &systems.soundito}); 
	man_e.getEntityCMP<CRenderGL>(light).modelMatrix.Scale(5,6,5);
	man_e.getEntityCMP<CRenderGL>(light).modelMatrix.Rotate(90, 0,1,0);
	man_e.defineCMP<CPointLight>(light, CPointLight{1.9,0.0,0.0,0.9,0.9,0.9,0.11,0.11,0.11,1,0.7,0.14,true});
	man_e.getEntityCMP<CPointLight>(light).setOff();

	auto& escenario = man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics>();	
	man_e.defineCMP<CRenderGL>(escenario, CRenderGL{ .modelMatrix = Model("assets/level4/level4.obj", glm::vec3(0,0,0))});

	//COLISIONES LVL 4
	auto& Colilvl4_01 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl4_01 );
	man_e.addTagToEntity<TCollisionable>(Colilvl4_01 );
	man_e.addTagToEntity<TWall>(Colilvl4_01 );
	man_e.defineCMP<CPhysics>(Colilvl4_01 , CPhysics{.x= -3.3646833896636963 , .y = 0.005483582615852356, .z = 3.754791736602783});
	man_e.defineCMP<CRenderGL>(Colilvl4_01 , CRenderGL{.modelMatrix = Model("assets/level4/Colilvl4_01.obj", glm::vec3(0,0,0))});
	auto& Colilvl4_18 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl4_18 );
	man_e.addTagToEntity<TCollisionable>(Colilvl4_18 );
	man_e.addTagToEntity<TWall>(Colilvl4_18 );
	man_e.defineCMP<CPhysics>(Colilvl4_18 , CPhysics{.x= 3.3646833896636963 , .y = 0.005483582615852356, .z = 3.754791736602783});
	man_e.defineCMP<CRenderGL>(Colilvl4_18 , CRenderGL{.modelMatrix = Model("assets/level4/Colilvl4_18.obj", glm::vec3(0,0,0))});
	auto& Colilvl4_17 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl4_17 );
	man_e.addTagToEntity<TCollisionable>(Colilvl4_17 );
	man_e.addTagToEntity<TWall>(Colilvl4_17 );
	man_e.defineCMP<CPhysics>(Colilvl4_17 , CPhysics{.x= 10.581685066223145 , .y = 0.005483582615852356, .z = -7.168239116668701});
	man_e.defineCMP<CRenderGL>(Colilvl4_17 , CRenderGL{.modelMatrix = Model("assets/level4/Colilvl4_17.obj", glm::vec3(0,0,0))});
	auto& Colilvl4_02 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl4_02 );
	man_e.addTagToEntity<TCollisionable>(Colilvl4_02 );
	man_e.addTagToEntity<TWall>(Colilvl4_02 );
	man_e.defineCMP<CPhysics>(Colilvl4_02 , CPhysics{.x= -10.679211616516113 , .y = 0.005483582615852356, .z = -7.168239116668701});
	man_e.defineCMP<CRenderGL>(Colilvl4_02 , CRenderGL{.modelMatrix = Model("assets/level4/Colilvl4_02.obj", glm::vec3(0,0,0))});
	auto& Colilvl4_16 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl4_16 );
	man_e.addTagToEntity<TCollisionable>(Colilvl4_16 );
	man_e.addTagToEntity<TWall>(Colilvl4_16 );
	man_e.defineCMP<CPhysics>(Colilvl4_16 , CPhysics{.x= 18.237558364868164 , .y = 0.005483582615852356, .z = -13.758806228637695});
	man_e.defineCMP<CRenderGL>(Colilvl4_16 , CRenderGL{.modelMatrix = Model("assets/level4/Colilvl4_16.obj", glm::vec3(0,0,0))});
	auto& Colilvl4_15 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl4_15 );
	man_e.addTagToEntity<TCollisionable>(Colilvl4_15 );
	man_e.addTagToEntity<TWall>(Colilvl4_15 );
	man_e.defineCMP<CPhysics>(Colilvl4_15 , CPhysics{.x= 15.753433227539062 , .y = 0.005483582615852356, .z = -20.236865997314453});
	man_e.defineCMP<CRenderGL>(Colilvl4_15 , CRenderGL{.modelMatrix = Model("assets/level4/Colilvl4_15.obj", glm::vec3(0,0,0))});
	auto& Colilvl4_14 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl4_14 );
	man_e.addTagToEntity<TCollisionable>(Colilvl4_14 );
	man_e.addTagToEntity<TWall>(Colilvl4_14 );
	man_e.defineCMP<CPhysics>(Colilvl4_14 , CPhysics{.x= 13.263679504394531 , .y = 0.005483582615852356, .z = -23.79696273803711});
	man_e.defineCMP<CRenderGL>(Colilvl4_14 , CRenderGL{.modelMatrix = Model("assets/level4/Colilvl4_14.obj", glm::vec3(0,0,0))});
	auto& Colilvl4_05 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl4_05 );
	man_e.addTagToEntity<TCollisionable>(Colilvl4_05 );
	man_e.addTagToEntity<TWall>(Colilvl4_05 );
	man_e.defineCMP<CPhysics>(Colilvl4_05 , CPhysics{.x= -13.214914321899414 , .y = 0.005483582615852356, .z = -23.79696273803711});
	man_e.defineCMP<CRenderGL>(Colilvl4_05 , CRenderGL{.modelMatrix = Model("assets/level4/Colilvl4_05.obj", glm::vec3(0,0,0))});
	auto& Colilvl4_03 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl4_03 );
	man_e.addTagToEntity<TCollisionable>(Colilvl4_03 );
	man_e.addTagToEntity<TWall>(Colilvl4_03 );
	man_e.defineCMP<CPhysics>(Colilvl4_03 , CPhysics{.x= -18.18879508972168 , .y = 0.005483582615852356, .z = -13.758806228637695});
	man_e.defineCMP<CRenderGL>(Colilvl4_03 , CRenderGL{.modelMatrix = Model("assets/level4/Colilvl4_03.obj", glm::vec3(0,0,0))});
	auto& Colilvl4_04 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl4_04 );
	man_e.addTagToEntity<TCollisionable>(Colilvl4_04 );
	man_e.addTagToEntity<TWall>(Colilvl4_04 );
	man_e.defineCMP<CPhysics>(Colilvl4_04 , CPhysics{.x= -15.796566009521484 , .y = 0.005483582615852356, .z = -20.236865997314453});
	man_e.defineCMP<CRenderGL>(Colilvl4_04 , CRenderGL{.modelMatrix = Model("assets/level4/Colilvl4_04.obj", glm::vec3(0,0,0))});
	auto& Colilvl4_10 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl4_10 );
	man_e.addTagToEntity<TCollisionable>(Colilvl4_10 );
	man_e.addTagToEntity<TWall>(Colilvl4_10 );
	man_e.defineCMP<CPhysics>(Colilvl4_10 , CPhysics{.x= -0.04859352111816406 , .y = 0.005483582615852356, .z = -37.304100036621094});
	man_e.defineCMP<CRenderGL>(Colilvl4_10 , CRenderGL{.modelMatrix = Model("assets/level4/Colilvl4_10.obj", glm::vec3(0,0,0))});
	auto& Colilvl4_12 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl4_12 );
	man_e.addTagToEntity<TCollisionable>(Colilvl4_12 );
	man_e.addTagToEntity<TWall>(Colilvl4_12 );
	man_e.defineCMP<CPhysics>(Colilvl4_12 , CPhysics{.x= 10.630449295043945 , .y = 0.005483582615852356, .z = -31.176849365234375});
	man_e.defineCMP<CRenderGL>(Colilvl4_12 , CRenderGL{.modelMatrix = Model("assets/level4/Colilvl4_12.obj", glm::vec3(0,0,0))});
	auto& Colilvl4_07 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl4_07 );
	man_e.addTagToEntity<TCollisionable>(Colilvl4_07 );
	man_e.addTagToEntity<TWall>(Colilvl4_07 );
	man_e.defineCMP<CPhysics>(Colilvl4_07 , CPhysics{.x= -10.651857376098633 , .y = 0.005483582615852356, .z = -31.176849365234375});
	man_e.defineCMP<CRenderGL>(Colilvl4_07 , CRenderGL{.modelMatrix = Model("assets/level4/Colilvl4_07.obj", glm::vec3(0,0,0))});
	auto& Colilvl4_13 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl4_13 );
	man_e.addTagToEntity<TCollisionable>(Colilvl4_13 );
	man_e.addTagToEntity<TWall>(Colilvl4_13 );
	man_e.defineCMP<CPhysics>(Colilvl4_13 , CPhysics{.x= 11.704373359680176 , .y = 0.005483582615852356, .z = -27.434362411499023});
	man_e.defineCMP<CRenderGL>(Colilvl4_13 , CRenderGL{.modelMatrix = Model("assets/level4/Colilvl4_13.obj", glm::vec3(0,0,0))});
	auto& Colilvl4_06 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl4_06 );
	man_e.addTagToEntity<TCollisionable>(Colilvl4_06 );
	man_e.addTagToEntity<TWall>(Colilvl4_06 );
	man_e.defineCMP<CPhysics>(Colilvl4_06 , CPhysics{.x= -11.744196891784668 , .y = 0.005483582615852356, .z = -27.434362411499023});
	man_e.defineCMP<CRenderGL>(Colilvl4_06 , CRenderGL{.modelMatrix = Model("assets/level4/Colilvl4_06.obj", glm::vec3(0,0,0))});
	auto& Colilvl4_11 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl4_11 );
	man_e.addTagToEntity<TCollisionable>(Colilvl4_11 );
	man_e.addTagToEntity<TWall>(Colilvl4_11 );
	man_e.defineCMP<CPhysics>(Colilvl4_11 , CPhysics{.x= 7.851934432983398 , .y = 0.005483582615852356, .z = -34.79819869995117});
	man_e.defineCMP<CRenderGL>(Colilvl4_11 , CRenderGL{.modelMatrix = Model("assets/level4/Colilvl4_11.obj", glm::vec3(0,0,0))});
	auto& Colilvl4_08 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl4_08 );
	man_e.addTagToEntity<TCollisionable>(Colilvl4_08 );
	man_e.addTagToEntity<TWall>(Colilvl4_08 );
	man_e.defineCMP<CPhysics>(Colilvl4_08 , CPhysics{.x= -8.120380401611328 , .y = 0.005483582615852356, .z = -34.79819869995117});
	man_e.defineCMP<CRenderGL>(Colilvl4_08 , CRenderGL{.modelMatrix = Model("assets/level4/Colilvl4_08.obj", glm::vec3(0,0,0))});
	auto& Colilvl4_09 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl4_09 );
	man_e.addTagToEntity<TCollisionable>(Colilvl4_09 );
	man_e.addTagToEntity<TWall>(Colilvl4_09 );
	man_e.defineCMP<CPhysics>(Colilvl4_09 , CPhysics{.x= -5.518178939819336 , .y = 0.005483582615852356, .z = -35.93540573120117});
	man_e.defineCMP<CRenderGL>(Colilvl4_09 , CRenderGL{.modelMatrix = Model("assets/level4/Colilvl4_09.obj", glm::vec3(0,0,0))});
	auto& Colilvl4_19 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl4_19 );
	man_e.addTagToEntity<TCollisionable>(Colilvl4_19 );
	man_e.addTagToEntity<TWall>(Colilvl4_19 );
	man_e.defineCMP<CPhysics>(Colilvl4_19 , CPhysics{.x= 5.318161964416504 , .y = 0.005483582615852356, .z = -35.93540573120117});
	man_e.defineCMP<CRenderGL>(Colilvl4_19 , CRenderGL{.modelMatrix = Model("assets/level4/Colilvl4_11.001.obj", glm::vec3(0,0,0))});
	auto& Transitionlvl4to2 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Transitionlvl4to2 );
	man_e.addTagToEntity<TCollisionable>(Transitionlvl4to2 );
	man_e.addTagToEntity<TWall>(Transitionlvl4to2 );
	man_e.defineCMP<CPhysics>(Transitionlvl4to2 , CPhysics{.x= 0.0 , .y = 0.04087495803833008, .z = 11.33956527709961});
	man_e.defineCMP<CRenderGL>(Transitionlvl4to2 , CRenderGL{.modelMatrix = Model("assets/level4/Transitionlvl4to2.obj", glm::vec3(0,0,0))});

	auto& valla_pico = man_e.createEntity_withCMPS< CRenderGL, CPhysics>();
	man_e.addTagToEntity<TInstance>(valla_pico);
	man_e.addTagToEntity<TNotRenderizable>(valla_pico);
	man_e.defineCMP<CRenderGL>(valla_pico, CRenderGL{.modelMatrix= Model("assets/level1/Valla_pico.obj", glm::vec3(0,0,0)),.amount=0, .instancePath="assets/level4/Valla4_picos.txt"});
	////////////////INSTANCIA VALLA MADERAS HORIZONTALES
	//	CMPS:  CRenderGL, CPhysics
	//  TAGS: TInstance, TNotRenderizable
	auto& valla_tablones = man_e.createEntity_withCMPS< CRenderGL, CPhysics>();
	man_e.addTagToEntity<TInstance>(valla_tablones);
	man_e.addTagToEntity<TNotRenderizable>(valla_tablones);
	man_e.defineCMP<CRenderGL>(valla_tablones, CRenderGL{.modelMatrix= Model("assets/level1/Valla_tablones.obj", glm::vec3(0,-1,0)),.amount=0, .instancePath="assets/level4/Valla4_tablones.txt"});

//	auto& maiz = man_e.createEntity_withCMPS< CRenderGL, CPhysics>();
//	man_e.addTagToEntity<TInstance>(maiz);
//	man_e.addTagToEntity<TNotRenderizable>(maiz);
//	man_e.defineCMP<CRenderGL>(maiz, CRenderGL{.modelMatrix= Model("assets/level1/Corn.obj", glm::vec3(0,-1,0)),.amount=0, .instancePath="assets/level1/maiz_instances.txt"});
	


}

void Levels::load_lvl_5(Manentity_type& man_e, Sys& systems, EngineGL& GL){

//	Todas las entidades tienen que tener fisicas para tener las posiciones y poder renderizar
	InitSoundsLvl_5(systems.soundito);
	//--------------------------------PLAYER---------------------------------------------------//

	////////////// PLAYER -- Collision box
	//	CMPS :  CRenderGL, CPhysics, CInput, CCollision
	//	TAGS : 	TPlayer, TCollider, TNotRenderizable
	auto& player = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CInput, CCollision, CHealth, CStamina, CSound>();	
	man_e.addTagToEntity<TPlayer>(player);
	man_e.addTagToEntity<TCollider>(player);
	man_e.addTagToEntity<TNotRenderizable>(player); //HACER UN CUBE ACORDE AL PLAYER
	man_e.defineCMP<CPhysics>(player, CPhysics{.x=0, .y=1.5, .z=-4});
	man_e.defineCMP<CRenderGL>(player, CRenderGL{.modelMatrix= Model("assets/level1/cube.obj", glm::vec3(0,1.5,-3))});
	man_e.defineCMP<CSound>(player, CSound{.s_mgr = &systems.soundito, .name{"surface"}, .eventvalue = 0,});

	GL.camera.Position = { 0, 1.5, -4};
	////////////// PLAYER -- Model
	//	CMPS :  CRenderGL, CPhysics
	//	TAGS : 	TPlayer
	auto& player_model = man_e.createEntity_withCMPS<CRenderGL, CPhysics>();	
	man_e.addTagToEntity<TPlayer>(player_model);
	man_e.addTagToEntity<TNotRenderizable>(player_model);
	//man_e.defineCMP<CPhysics>(player_model, CPhysics{.x=4, .z= -4});
	man_e.defineCMP<CRenderGL>(player_model, CRenderGL{.modelMatrix= Model("assets/level1/brazo.obj", glm::vec3(0.7, -0.5, -2))}); 
	man_e.getEntityCMP<CRenderGL>(player_model).modelMatrix.Scale(1.6,2,2);
	//man_e.getEntityCMP<CRenderGL>(player_model).modelMatrix.Rotate(0, 0,1,0);
	////////////// PLAYER -- Model Candil with light
	//	CMPS :  CRenderGL, CPhysics, CPointLight
	//	TAGS : 	TPlayer
	auto& light = man_e.createEntity_withCMPS<CInformation, CRenderGL, CPhysics, CPointLight, CHealth, CSound, CCollision>(); //MIRAR BIEN
	//man_e.addTagToEntity<TPlayer>(light);
	man_e.addTagToEntity<TLantern>(light);
	man_e.addTagToEntity<TCollisionable>(light);
	man_e.addTagToEntity<Tpickable>(light);
	man_e.addTagToEntity<TScaleBoundingBox>(light);
	//man_e.addTagToEntity<TNotRenderizable>(light);
	man_e.defineCMP<CPhysics>(light,  CPhysics{.x=0.8, .y=0, .z=-45.5});
	man_e.defineCMP<CRenderGL>(light, CRenderGL{.modelMatrix = Model("assets/level1/Candil.obj", glm::vec3(0.8, -0.7, 0))});
	man_e.defineCMP<CSound>(light, CSound{.s_mgr= &systems.soundito}); 
	man_e.getEntityCMP<CRenderGL>(light).modelMatrix.Scale(5,6,5);
	man_e.getEntityCMP<CRenderGL>(light).modelMatrix.Rotate(90, 0,1,0);
	man_e.defineCMP<CPointLight>(light, CPointLight{1.9,0.0,0.0,0.9,0.9,0.9,0.11,0.11,0.11,1,0.7,0.14,true});
	man_e.getEntityCMP<CPointLight>(light).setOff();

	auto& escenario = man_e.createEntity_withCMPS< CRenderGL, CPhysics>();
	man_e.defineCMP<CRenderGL>(escenario, CRenderGL{ .modelMatrix = Model("assets/level5/level52.obj", glm::vec3(0,-1.5,0))});

	auto& puerta_granero1 = man_e.createEntity_withCMPS< CRenderGL, CPhysics, CCollision, CSound>();
	man_e.addTagToEntity<TCollisionable>(puerta_granero1); 
	man_e.addTagToEntity<TWall>(puerta_granero1);
	//man_e.addTagToEntity<TDoor>(puerta_granero1);
	man_e.defineCMP<CPhysics>(puerta_granero1,  CPhysics{.x= 3, .y = 0, .z = -23.6});
	man_e.defineCMP<CRenderGL>(puerta_granero1, CRenderGL{ .modelMatrix = Model("assets/level5/Puerta_Granero.obj", glm::vec3(0,-1.5,0))});
	man_e.defineCMP<CSound>(puerta_granero1, CSound{.s_mgr= &systems.soundito});

	auto& puerta_granero2 = man_e.createEntity_withCMPS< CRenderGL, CPhysics, CCollision, CSound>();
	man_e.addTagToEntity<TCollisionable>(puerta_granero2); 
	man_e.addTagToEntity<TWall>(puerta_granero2);
	//man_e.addTagToEntity<TDoor>(puerta_granero2);
	man_e.defineCMP<CPhysics>(puerta_granero2,  CPhysics{.x= 6.41, .y = 0, .z = -23.6});
	man_e.defineCMP<CRenderGL>(puerta_granero2, CRenderGL{ .modelMatrix = Model("assets/level5/Puerta_Granero.obj", glm::vec3(0,-1.5,0))});
	man_e.defineCMP<CSound>(puerta_granero2, CSound{.s_mgr= &systems.soundito});


	////////////////INSTANCIA VALLA PALOS VERTICALES
	//	CMPS:  CRenderGL, CPhysics
	//  TAGS: TInstance, TNotRenderizable
	auto& valla_pico = man_e.createEntity_withCMPS< CRenderGL, CPhysics>();
	man_e.addTagToEntity<TInstance>(valla_pico);
	man_e.addTagToEntity<TNotRenderizable>(valla_pico);
	man_e.defineCMP<CRenderGL>(valla_pico, CRenderGL{.modelMatrix= Model("assets/level1/Valla_pico.obj", glm::vec3(0,0,0)),.amount=0, .instancePath="assets/level5/vallas5_pico.txt"});
	////////////////INSTANCIA VALLA MADERAS HORIZONTALES
	//	CMPS:  CRenderGL, CPhysics
	//  TAGS: TInstance, TNotRenderizable
	auto& valla_tablones = man_e.createEntity_withCMPS< CRenderGL, CPhysics>();
	man_e.addTagToEntity<TInstance>(valla_tablones);
	man_e.addTagToEntity<TNotRenderizable>(valla_tablones);
	man_e.defineCMP<CRenderGL>(valla_tablones, CRenderGL{.modelMatrix= Model("assets/level1/Valla_tablones.obj", glm::vec3(0,-1,0)),.amount=0, .instancePath="assets/level5/vallas5_tablones.txt"});

	//COLISIONES DE LAS VALLAS

	auto& Colilvl5_1 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl5_1 );
	man_e.addTagToEntity<TCollisionable>(Colilvl5_1 );
	man_e.addTagToEntity<TWall>(Colilvl5_1 );
	man_e.defineCMP<CPhysics>(Colilvl5_1 , CPhysics{.x= -2.4831888675689697 , .y = -2.562999725341797e-06, .z = 3.8704166412353516});
	man_e.defineCMP<CRenderGL>(Colilvl5_1 , CRenderGL{.modelMatrix = Model("assets/level5/Colilvl5_1.obj", glm::vec3(0,0,0))});

	auto& Colilvl5_7 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl5_7 );
	man_e.addTagToEntity<TCollisionable>(Colilvl5_7 );
	man_e.addTagToEntity<TWall>(Colilvl5_7 );
	man_e.defineCMP<CPhysics>(Colilvl5_7 , CPhysics{.x= 3.1837356090545654 , .y = -2.562999725341797e-06, .z = 1.9814417362213135});
	man_e.defineCMP<CRenderGL>(Colilvl5_7 , CRenderGL{.modelMatrix = Model("assets/level5/Colilvl5_7.obj", glm::vec3(0,0,0))});

	auto& Colilvl5_2 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl5_2 );
	man_e.addTagToEntity<TCollisionable>(Colilvl5_2 );
	man_e.addTagToEntity<TWall>(Colilvl5_2 );
	man_e.defineCMP<CPhysics>(Colilvl5_2 , CPhysics{.x= -6.729178428649902 , .y = -2.562999725341797e-06, .z = -3.172745943069458});
	man_e.defineCMP<CRenderGL>(Colilvl5_2 , CRenderGL{.modelMatrix = Model("assets/level5/Colilvl5_2.obj", glm::vec3(0,0,0))});

	auto& Colilvl5_3 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl5_3 );
	man_e.addTagToEntity<TCollisionable>(Colilvl5_3 );
	man_e.addTagToEntity<TWall>(Colilvl5_3 );
	man_e.defineCMP<CPhysics>(Colilvl5_3 , CPhysics{.x= -11.234623908996582 , .y = -2.562999725341797e-06, .z = -6.436895847320557});
	man_e.defineCMP<CRenderGL>(Colilvl5_3 , CRenderGL{.modelMatrix = Model("assets/level5/Colilvl5_3.obj", glm::vec3(0,0,0))});

	auto& Colilvl5_4 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl5_4 );
	man_e.addTagToEntity<TCollisionable>(Colilvl5_4 );
	man_e.addTagToEntity<TWall>(Colilvl5_4 );
	man_e.defineCMP<CPhysics>(Colilvl5_4 , CPhysics{.x= -12.705789566040039 , .y = -2.562999725341797e-06, .z = -9.28727912902832});
	man_e.defineCMP<CRenderGL>(Colilvl5_4 , CRenderGL{.modelMatrix = Model("assets/level5/Colilvl5_4.obj", glm::vec3(0,0,0))});

	auto& Colilvl5_5 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl5_5 );
	man_e.addTagToEntity<TCollisionable>(Colilvl5_5 );
	man_e.addTagToEntity<TWall>(Colilvl5_5 );
	man_e.defineCMP<CPhysics>(Colilvl5_5 , CPhysics{.x= -14.284517288208008 , .y = -2.562999725341797e-06, .z = -22.79578971862793});
	man_e.defineCMP<CRenderGL>(Colilvl5_5 , CRenderGL{.modelMatrix = Model("assets/level5/Colilvl5_5.obj", glm::vec3(0,0,0))});

	auto& Colilvl5_6 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl5_6 );
	man_e.addTagToEntity<TCollisionable>(Colilvl5_6 );
	man_e.addTagToEntity<TWall>(Colilvl5_6 );
	man_e.defineCMP<CPhysics>(Colilvl5_6 , CPhysics{.x= -10.856833457946777 , .y = -2.562999725341797e-06, .z = -36.028785705566406});
	man_e.defineCMP<CRenderGL>(Colilvl5_6 , CRenderGL{.modelMatrix = Model("assets/level5/Colilvl5_6.obj", glm::vec3(0,0,0))});

	auto& Colilvl5_10 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl5_10 );
	man_e.addTagToEntity<TCollisionable>(Colilvl5_10 );
	man_e.addTagToEntity<TWall>(Colilvl5_10 );
	man_e.defineCMP<CPhysics>(Colilvl5_10 , CPhysics{.x= 1.3446476459503174 , .y = -2.562999725341797e-06, .z = -9.345913887023926});
	man_e.defineCMP<CRenderGL>(Colilvl5_10 , CRenderGL{.modelMatrix = Model("assets/level5/Colilvl5_10.obj", glm::vec3(0,0,0))});

	auto& Colilvl5_8 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl5_8 );
	man_e.addTagToEntity<TCollisionable>(Colilvl5_8 );
	man_e.addTagToEntity<TWall>(Colilvl5_8 );
	man_e.defineCMP<CPhysics>(Colilvl5_8 , CPhysics{.x= -1.4222840070724487 , .y = -2.562999725341797e-06, .z = -6.808659076690674});
	man_e.defineCMP<CRenderGL>(Colilvl5_8 , CRenderGL{.modelMatrix = Model("assets/level5/Colilvl5_8.obj", glm::vec3(0,0,0))});

	auto& Colilvl5_11 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl5_11 );
	man_e.addTagToEntity<TCollisionable>(Colilvl5_11 );
	man_e.addTagToEntity<TWall>(Colilvl5_11 );
	man_e.defineCMP<CPhysics>(Colilvl5_11 , CPhysics{.x= 9.022424697875977 , .y = -2.562999725341797e-06, .z = -12.316452026367188});
	man_e.defineCMP<CRenderGL>(Colilvl5_11 , CRenderGL{.modelMatrix = Model("assets/level5/Colilvl5_11.obj", glm::vec3(0,0,0))});

	auto& Colilvl5_9 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl5_9 );
	man_e.addTagToEntity<TCollisionable>(Colilvl5_9 );
	man_e.addTagToEntity<TWall>(Colilvl5_9 );
	man_e.defineCMP<CPhysics>(Colilvl5_9 , CPhysics{.x= -5.689233779907227 , .y = -2.562999725341797e-06, .z = -8.0868501663208});
	man_e.defineCMP<CRenderGL>(Colilvl5_9 , CRenderGL{.modelMatrix = Model("assets/level5/Colilvl5_9.obj", glm::vec3(0,0,0))});

	auto& Colilvl5_12 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl5_12 );
	man_e.addTagToEntity<TCollisionable>(Colilvl5_12 );
	man_e.addTagToEntity<TWall>(Colilvl5_12 );
	man_e.defineCMP<CPhysics>(Colilvl5_12 , CPhysics{.x= 17.93233871459961 , .y = -2.562999725341797e-06, .z = -15.161138534545898});
	man_e.defineCMP<CRenderGL>(Colilvl5_12 , CRenderGL{.modelMatrix = Model("assets/level5/Colilvl5_12.obj", glm::vec3(0,0,0))});

	auto& Colilvl5_13 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl5_13 );
	man_e.addTagToEntity<TCollisionable>(Colilvl5_13 );
	man_e.addTagToEntity<TWall>(Colilvl5_13 );
	man_e.defineCMP<CPhysics>(Colilvl5_13 , CPhysics{.x= 26.16339683532715 , .y = -2.562999725341797e-06, .z = -23.75623893737793});
	man_e.defineCMP<CRenderGL>(Colilvl5_13 , CRenderGL{.modelMatrix = Model("assets/level5/Colilvl5_13.obj", glm::vec3(0,0,0))});

	auto& Colilvl5_14 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl5_14 );
	man_e.addTagToEntity<TCollisionable>(Colilvl5_14 );
	man_e.addTagToEntity<TWall>(Colilvl5_14 );
	man_e.defineCMP<CPhysics>(Colilvl5_14 , CPhysics{.x= -7.245948314666748 , .y = 0.6747881770133972, .z = -41.45564270019531});
	man_e.defineCMP<CRenderGL>(Colilvl5_14 , CRenderGL{.modelMatrix = Model("assets/level5/Colilvl5_14.obj", glm::vec3(0,0,0))});

	auto& Colilvl5_16 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl5_16 );
	man_e.addTagToEntity<TCollisionable>(Colilvl5_16 );
	man_e.addTagToEntity<TWall>(Colilvl5_16 );
	man_e.defineCMP<CPhysics>(Colilvl5_16 , CPhysics{.x= 4.7269287109375 , .y = 0.6747881770133972, .z = -59.172977447509766});
	man_e.defineCMP<CRenderGL>(Colilvl5_16 , CRenderGL{.modelMatrix = Model("assets/level5/Colilvl5_16.obj", glm::vec3(0,0,0))});

	auto& Colilvl5_19 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl5_19 );
	man_e.addTagToEntity<TCollisionable>(Colilvl5_19 );
	man_e.addTagToEntity<TWall>(Colilvl5_19 );
	man_e.defineCMP<CPhysics>(Colilvl5_19 , CPhysics{.x= 16.632465362548828 , .y = 0.6747881770133972, .z = -41.50042724609375});
	man_e.defineCMP<CRenderGL>(Colilvl5_19 , CRenderGL{.modelMatrix = Model("assets/level5/Colilvl5_19.obj", glm::vec3(0,0,0))});

	auto& Colilvl5_17 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl5_17 );
	man_e.addTagToEntity<TCollisionable>(Colilvl5_17 );
	man_e.addTagToEntity<TWall>(Colilvl5_17 );
	man_e.defineCMP<CPhysics>(Colilvl5_17 , CPhysics{.x= 12.320261001586914 , .y = 0.6747881770133972, .z = -23.89010238647461});
	man_e.defineCMP<CRenderGL>(Colilvl5_17 , CRenderGL{.modelMatrix = Model("assets/level5/Colilvl5_17.obj", glm::vec3(0,0,0))});

	auto& Colilvl5_18 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl5_18 );
	man_e.addTagToEntity<TCollisionable>(Colilvl5_18 );
	man_e.addTagToEntity<TWall>(Colilvl5_18 );
	man_e.defineCMP<CPhysics>(Colilvl5_18 , CPhysics{.x= -2.9750447273254395 , .y = 0.6747881770133972, .z = -23.89010238647461});
	man_e.defineCMP<CRenderGL>(Colilvl5_18 , CRenderGL{.modelMatrix = Model("assets/level5/Colilvl5_18.obj", glm::vec3(0,0,0))});

	auto& Colilvl5_15 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl5_15 );
	man_e.addTagToEntity<TCollisionable>(Colilvl5_15 );
	man_e.addTagToEntity<TWall>(Colilvl5_15 );
	man_e.defineCMP<CPhysics>(Colilvl5_15 , CPhysics{.x= 21.46672248840332 , .y = -2.562999725341797e-06, .z = -31.112424850463867});
	man_e.defineCMP<CRenderGL>(Colilvl5_15 , CRenderGL{.modelMatrix = Model("assets/level5/Colilvl5_15.obj", glm::vec3(0,0,0))});

	auto& Colilvl5_20 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl5_20 );
	man_e.addTagToEntity<TCollisionable>(Colilvl5_20 );
	man_e.addTagToEntity<TWall>(Colilvl5_20 );
	man_e.defineCMP<CPhysics>(Colilvl5_20 , CPhysics{.x= -3.314997911453247 , .y = -2.562999725341797e-06, .z = -34.16627502441406});
	man_e.defineCMP<CRenderGL>(Colilvl5_20 , CRenderGL{.modelMatrix = Model("assets/level5/Colilvl5_20.obj", glm::vec3(0,0,0))});

	auto& Colilvl5_21 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Colilvl5_21 );
	man_e.addTagToEntity<TCollisionable>(Colilvl5_21 );
	man_e.addTagToEntity<TWall>(Colilvl5_21 );
	man_e.defineCMP<CPhysics>(Colilvl5_21 , CPhysics{.x= -0.0063014160841703415 , .y = -2.562999725341797e-06, .z = -28.93134117126465});
	man_e.defineCMP<CRenderGL>(Colilvl5_21 , CRenderGL{.modelMatrix = Model("assets/level5/Colilvl5_21.obj", glm::vec3(0,0,0))});

	auto& Sotano = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision>();
	man_e.addTagToEntity<TNotRenderizable>(Sotano );
	man_e.addTagToEntity<TCollisionable>(Sotano );
	man_e.addTagToEntity<TWall>(Sotano );
	man_e.defineCMP<CPhysics>(Sotano , CPhysics{.x= 4.548366069793701 , .y = 0.2683122158050537, .z = -53.41701126098633});
	man_e.defineCMP<CRenderGL>(Sotano , CRenderGL{.modelMatrix = Model("assets/level5/Sotano.obj", glm::vec3(0,0,0))});
	

	auto& Transitionlvl5to2 = man_e.createEntity_withCMPS<CRenderGL, CPhysics, CCollision, CIDLvl>();
	//man_e.addTagToEntity<TNotRenderizable>(Transitionlvl5to2 );
	man_e.addTagToEntity<TCollisionable>(Transitionlvl5to2 );
	man_e.addTagToEntity<TTransition>(Transitionlvl5to2 );
	man_e.defineCMP<CPhysics>(Transitionlvl5to2 , CPhysics{.x= 0.42177677154541016 , .y = 0.6210246086120605, .z = 12.256818771362305});
	man_e.defineCMP<CRenderGL>(Transitionlvl5to2 , CRenderGL{.modelMatrix = Model("assets/level5/Transitionlvl5to2.obj", glm::vec3(0,0,0))});
	man_e.defineCMP<CIDLvl>(Transitionlvl5to2, CIDLvl{.lvlid = 2});
	
}