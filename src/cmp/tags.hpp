#pragma once
////////////////// TAG LIST
//
//


// PLAYER TAG --> PLAYER ACTIONS, PLAYER DIFFERENTIATION
struct TPlayer{};

// ENEMY TAG  --> ENEMY ACTIONS, ENEMY DIFFERENTIATION
struct TEnemy{};

// HEALTH TAG --> NOT MUCH USE, ENTITY HEALTH YES OR NOT
struct THealth{};

// INSTANCE TAG-> DIFFERENTIATION TAG FOR INSTANCE OBJECTS
struct TInstance{};

// COLLIDER TAG-> DIFFERENTIATION FOR A COLLIDER OBJECT
struct TCollider{};

// COLLISIONABLE TAG-> DIFFERENTIATION FOR A COLLISIONABLE OBJECT
struct TCollisionable{};

// NOT RENDER TAG -> IF THIS TAG EXIST , THE ENTITY IS NOT RENDERIZABLE
struct TNotRenderizable{};

// WALL TAG --> A TYPE OF COLLISION : WITH WALLS 
struct TWall {};

// PICKABLE TAG --> A TYPE OF COLLISION : OBJECT PICKABLE
struct Tpickable{};

// SOUND EVENT TAG --> A TYPE OF COLLISION : WHEN COLLISION A SOUND START 
struct TSEvent{};

//TAG FOR DOORS ---> TYPE OF COLLISION, CAN BE OPENED WITH A KEY
struct TDoor{};

//TAG FOR CHURCH KEY --- LIKE AN ID FOR THIS KEY
struct TDoorKeyChurch{};

//TAG FOR BURNABLE ITEMS
struct TBurnable{};

//TAG FOR ENTITIES WITH DESCRIPTION 
struct TDescription{};

//TAG TRANSICION DE NIVEL
struct TTransition{};

//TAG FOR SCALE BOUNDING BOX IN OBJECTS LIKE KEYS 
struct TScaleBoundingBox{};

//bounding box helper for other entities 
struct TBoundingBoxHelp{};

//TO IDENTIFY CONSUMABLE "YESQUERO" 
struct TYesquero{};

// Tag for lantern pick
struct TLantern{};

//Tag for reposition
struct TReposition{};

//Tag to save level status when pass the level
struct TSaveStatus{};
