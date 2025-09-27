//g++ main.cpp glad.c -ldl -lglfw && ./a.out 

#pragma once
#include <glm/glm.hpp> //acordaos de trizen GLM 
#include "shader.h"
#include "model.h"
#include "camera.h"
//VARIABLES GLOBALES 
// settings


struct EngineGL
{
    struct Character {
    unsigned int TextureID; // ID handle of the glyph texture
    glm::ivec2   Size;      // Size of glyph
    glm::ivec2   Bearing;   // Offset from baseline to left/top of glyph
    unsigned int Advance;   // Horizontal offset to advance to next glyph
    };


    float deltaTime;	// Time between current frame and last frame

    unsigned int skyboxVAO, skyboxVBO, cubemapTexture;

    unsigned int characterVAO, characterVBO;
    std::unordered_map<GLchar, Character> Characters;

    Shader shader;
    Shader shaderPlayer;
    Shader Guishader;
    Shader instanceshader;
    Shader lightcubeshader;
    Shader skyboxshader;
    Shader textshader;
    Model plano;
    Model inventario;
    Model transition;
    Model death;
    Model instance;
    Model candilBar;
    Model candilResource;
    Camera camera;
    unsigned int SRC_WIDTH;
    unsigned int SRC_HEIGHT;

    glm::mat4* modelMatrices;


        /// Holds all state information relevant to a character as loaded using FreeType

    EngineGL();

    ~EngineGL();
    
    int ProcessInstanceTXT(const char * myfile,Model model, EngineGL &GL);

    void initshaders();
    void initskybox();
    int initFreetype();
    void renderText(std::string text, float x, float y, float scale, glm::vec3 color);
    void renderMultipleText(std::vector<std::string> texts);
};


struct framebuffer //offscreen rendering aka post procesado, funciona en otro buffer de memoria no en el framebuffer main de ventana
{
    bool isTheCurrentMain;
    unsigned int fbo;
    unsigned int rbo;
    unsigned int quadVAO;
    unsigned int textureColorBuffer;
    Shader framebuffershader;
    framebuffer();

    void changeFramebuffer();


    void clearbuffer();

};

struct GLFWwindow;
GLFWwindow* startEngine();

void initRaton(GLFWwindow* window);

unsigned int loadCubemap();

void UpdateOpenGL(GLFWwindow* window, EngineGL& GL, framebuffer frameB);

void UpdateShaderPlayer(EngineGL& GL);






void renderLights(GLFWwindow* window, EngineGL& GL);

void renderGui(EngineGL& GL);

void renderinstances(EngineGL& GL, Manentity_type& man_e);

void renderFramebuffer(framebuffer frameB);

void renderskybox(EngineGL& GL);

void afterRenderUpdatesOpenGL(GLFWwindow* window);


void closeOpenGL();


void framebuffer_size_callback(GLFWwindow* window, int width, int height);

void mouse_callback(GLFWwindow* window, double posx, double posy);
