#pragma once
#include <cstdint>

struct CPointLight {
  
  //  glm::vec3 ambient {}, diffuse{}, specular{};
  float ambientx{}, ambienty{}, ambientz{};
  float diffusex{}, diffusey{}, diffusez{};
  float specularx{}, speculary{}, specularz{};
  float constant{}, linear{}, quadratic{};
  
  std::size_t id {nextID2++};
  void setOff();
  void setOnLamp();
  bool isOn;
  private:
    inline static std::size_t nextID2 { 1 };
};