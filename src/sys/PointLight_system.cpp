#include "PointLight_system.hpp"

#include "../engine/teosinteEngine.hpp"





void PointLight_System::update(Manentity_type& EM,EngineGL& GL){
	auto update_one_entity = [&](Entity& e, CPhysics& cPhy, CPointLight& CPointLight){
	GL.shader.use();
    
	GL.shader.setVec3("pointLights[" + std::to_string(CPointLight.id-1) + "].position", cPhy.x,cPhy.y,cPhy.z);
    GL.shader.setVec3("pointLights[" + std::to_string(CPointLight.id-1) + "].ambient", CPointLight.ambientx, CPointLight.ambienty, CPointLight.ambientx);
    GL.shader.setVec3("pointLights[" + std::to_string(CPointLight.id-1) + "].diffuse", CPointLight.diffusex, CPointLight.diffusey, CPointLight.diffusex);
    GL.shader.setVec3("pointLights[" + std::to_string(CPointLight.id-1) + "].specular", CPointLight.specularx, CPointLight.speculary, CPointLight.specularx);
    GL.shader.setFloat("pointLights[" + std::to_string(CPointLight.id-1) + "].constant", CPointLight.constant);
    GL.shader.setFloat("pointLights[" + std::to_string(CPointLight.id-1) + "].linear", CPointLight.linear);
    GL.shader.setFloat("pointLights[" + std::to_string(CPointLight.id-1) + "].quadratic", CPointLight.quadratic);

    GL.shaderPlayer.use();

    GL.shaderPlayer.setVec3("pointLights[" + std::to_string(CPointLight.id-1) + "].position", 0, 0, 0);
    GL.shaderPlayer.setVec3("pointLights[" + std::to_string(CPointLight.id-1) + "].ambient", CPointLight.ambientx, CPointLight.ambienty, CPointLight.ambientx);
    GL.shaderPlayer.setVec3("pointLights[" + std::to_string(CPointLight.id-1) + "].diffuse", CPointLight.diffusex, CPointLight.diffusey, CPointLight.diffusex);
    GL.shaderPlayer.setVec3("pointLights[" + std::to_string(CPointLight.id-1) + "].specular", CPointLight.specularx, CPointLight.speculary, CPointLight.specularx);
    GL.shaderPlayer.setFloat("pointLights[" + std::to_string(CPointLight.id-1) + "].constant", CPointLight.constant);
    GL.shaderPlayer.setFloat("pointLights[" + std::to_string(CPointLight.id-1) + "].linear", CPointLight.linear);
    GL.shaderPlayer.setFloat("pointLights[" + std::to_string(CPointLight.id-1) + "].quadratic", CPointLight.quadratic);

    };
	EM.foreach<SYSCMPs, SYSTAGs>(update_one_entity);
};