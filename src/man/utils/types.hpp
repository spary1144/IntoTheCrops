
#pragma once
#include "../../cmp/CInformation.hpp"
#include "../../cmp/CRenderGL.hpp"
#include "../../cmp/CPhysics.hpp"
#include "../../cmp/CInput.hpp"
#include "../../cmp/tags.hpp"
#include "../../cmp/CCamera.hpp"
#include "../../cmp/CIA.hpp"
#include "../../cmp/CDirectionalLight.hpp"
#include "../../cmp/CPointLight.hpp"
#include "../../cmp/CSound.hpp"
#include "../../cmp/CCollision.hpp"
#include "../../cmp/CPng.hpp"
#include "../../cmp/CHealth.hpp"
#include "../../cmp/CStamina.hpp"
#include "../../cmp/CIDLvl.hpp"
#include "../../cmp/CReference.hpp"
#include "../entitymanager.hpp"


//ADD +1
//TAGS : 18
//CMPS : 14
using TagList = 
Typelist<TPlayer
        , TEnemy
        , THealth
        , TInstance
        , TCollider
        , TCollisionable
        , TNotRenderizable
        , TWall
        , Tpickable
        , TSEvent
        , TDoor
        , TDoorKeyChurch
        , TBurnable
        , TTransition
        , TDescription
        , TScaleBoundingBox
        , TBoundingBoxHelp
        , TYesquero
        , TLantern
        , TReposition
        , TSaveStatus
        >;
using ComponentList = 
Typelist<CInformation
        , CRenderGL
        , CPhysics
        , CInput
        , CCamera
        , CIA
        , CDirectionalLight
        , CPointLight
        , CCollision
        , CSound
        , CPng
        , CHealth
        , CStamina
        , CIDLvl
        , CReference
        >;

using Manentity_type = ManEntity<ComponentList, TagList, 100>;
using Entity = Manentity_type::Entity;

