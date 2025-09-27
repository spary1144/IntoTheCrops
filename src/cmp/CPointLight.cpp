#include "CPointLight.hpp"

void CPointLight::setOff()
{
    ambientx  = 0.5;
    ambienty  = 0.5;
    ambientz  = 0.5;
    diffusex  = 1.0;
    diffusey  = 1.0;
    diffusez  = 1.0;
    specularx = 1.0;
    speculary = 1.0;
    specularz = 1.0;
    quadratic = 5.0;
    linear = 5.0;
    isOn = false;
}

void CPointLight::setOnLamp()
{
    ambientx  = 2.2;
    ambienty  = 2.2;
    ambientz  = 2.2;
    diffusex  = 0.9;
    diffusey  = 0.9;
    diffusez  = 0.9;
    specularx = 0.4;
    speculary = 0.4;
    specularz = 0.4;
    quadratic = 0.14;
    linear = 0.07;
    isOn=true;
}
