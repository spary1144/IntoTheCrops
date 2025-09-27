#pragma once

#ifndef CAMERA_H
#define CAMERA_H

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>

#include "../man/utils/types.hpp"


// Defines several possible options for camera movement. Used as abstraction to stay away from window-system specific input methods
enum Camera_Movement {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT
};

// Default camera values
const float YAW         = -90.0f;
const float PITCH       =  0.0f;
const float SPEED       =  2.5f;
const float SENSITIVITY =  0.1f;
const float ZOOM        =  70.0f; //tambien FOV


// An abstract camera class that processes input and calculates the corresponding Euler Angles, Vectors and Matrices for use in OpenGL
class Camera
{
public:
    // camera Attributes
    bool movement;
    glm::vec3 Position;
    glm::vec3 Front; 
    glm::vec3 Up;
    glm::vec3 Right;
    glm::vec3 WorldUp;
    glm::vec3 LastPosition;
    //COLISION TESTS
    int w_;
    int s_;
    int a_;
    int d_;
    int last_q;
    int last_last_q;
    int pressed_q;
    int pressed_space;
    int last_pressed_space;
    bool colision = false;
    // euler Angles
    float Yaw;
    float Pitch;
    // camera options
    float MovementSpeed;
    float MouseSensitivity;
    float velocity;
    bool LanternIsHeld;
    //float Zoom;

    // constructor with vectors
    Camera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f), float yaw = YAW, float pitch = PITCH) : Front(glm::vec3(0.0f, 0.0f, -1.0f)), MovementSpeed(SPEED), MouseSensitivity(SENSITIVITY)
    {
        velocity=0;
        a_ = 0;
        d_ = 0;
        w_ = 0;
        s_ = 0;
        pressed_space =last_pressed_space= 0;
        last_last_q =last_q=pressed_q=0;
        movement = false;
        Position = position;
        WorldUp = up;
        Yaw = yaw;
        Pitch = pitch;
        LastPosition = glm::vec3(0, 0, 0);
        LanternIsHeld = false;
        updateCameraVectors();
    }
    // constructor with scalar values
    Camera(float posX, float posY, float posZ, float upX, float upY, float upZ, float yaw, float pitch) : Front(glm::vec3(0.0f, 0.0f, -1.0f)), MovementSpeed(SPEED), MouseSensitivity(SENSITIVITY)
    {
        velocity = 0;
        a_ = 0;
        d_ = 0;
        s_=0;
        w_=0;
        pressed_space =last_pressed_space= 0;
        last_last_q =last_q=pressed_q=0;
        LastPosition = glm::vec3(0, 0, 0);
        movement = false;
        Position = glm::vec3(posX, posY, posZ);
        WorldUp = glm::vec3(upX, upY, upZ);
        Yaw = yaw;
        Pitch = pitch;
        LanternIsHeld = false;
        updateCameraVectors();
    }

    // returns the view matrix calculated using Euler Angles and the LookAt Matrix
    glm::mat4 GetViewMatrix()
    {
        return glm::lookAt(Position, Position + Front, Up);
    }
    glm::mat4 GetProjectionMatrix(){
        return glm::perspective(glm::radians(ZOOM), 800.0f/600.0f, 0.1f, 100.0f);
    }

    void ProcessKeyboardDouble(Camera_Movement direction,Camera_Movement direction2, float deltaTime, CPhysics& phy,  CCollision& c, CPhysics& candil_light_physics){
        LastPosition = Position;
        movement = false;
        velocity = 0.024;
        if(colision == false)
            LastPosition = Position;
            
        if (direction == FORWARD && direction2 == LEFT){
            movement = true;
            Position += Front * velocity;
            Position -= Right * velocity;
        }
        if (direction == FORWARD && direction2 == RIGHT){
            movement = true;
            Position += Front * velocity;
            Position += Right * velocity;
        }
        if (direction == BACKWARD && direction2 == LEFT){
            movement = true;
            Position -= Front * velocity;
            Position -= Right * velocity;
        }
        if (direction == BACKWARD && direction2 == RIGHT){
            movement = true;
            Position -= Front * velocity;
            Position += Right * velocity;
        }

        if(direction == FORWARD && direction2 == FORWARD){
            if(!colision){
                movement = true; 
                velocity += 0.01;
                Position += Front * velocity;  
            }
        }
        
        Position.y = 1.5f;

        phy.x = Position.x;
        phy.y = Position.y;
        phy.z = Position.z;
        //candil_light_physics.x = Position.x;
        //candil_light_physics.y = Position.y;
        //candil_light_physics.z = Position.z;
        if(LanternIsHeld)
        {
            candil_light_physics.x = Position.x;
            candil_light_physics.y = Position.y;
            candil_light_physics.z = Position.z;
        }

    
    }

    // processes input received from any keyboard-like input system. Accepts input parameter in the form of camera defined ENUM (to abstract it from windowing systems)
    void ProcessKeyboard(Camera_Movement direction, float deltaTime, CPhysics& phy,  CCollision& c, CPhysics& candil_light_physics)
    {
        movement = false;
        //float velocity = MovementSpeed * deltaTime;
        velocity = 0.037;
        //velocity *= 6;
        if(colision == false){
            LastPosition = Position;   
        }
        //std::cout << " VELOCITY MOV: " << velocity <<" \n"; 
        if (direction == FORWARD){ 
            movement = true;
            Position += Front * velocity;
        }
        if (direction == BACKWARD){ 
            movement = true;
            Position -= Front * velocity;
        }
        if (direction == LEFT){ 
            movement = true;
            Position -= Right * velocity;
        }
        if (direction == RIGHT){ 
            movement = true;
            Position += Right * velocity;
        }

        //Position = glm::vec3(phy.x, phy.y, phy.z);

        Position.y = 1.5f;
        phy.x = Position.x;
        phy.y = Position.y;
        phy.z = Position.z;
        if(LanternIsHeld)
        {
            candil_light_physics.x = Position.x;
            candil_light_physics.y = Position.y;
            candil_light_physics.z = Position.z;
        }
    //
    }

    // processes input received from a mouse input system. Expects the offset value in both the x and y direction.
    void ProcessMouseMovement(float xoffset, float yoffset, GLboolean constrainPitch = true)
    {
        xoffset *= MouseSensitivity;
        yoffset *= MouseSensitivity;

        Yaw   += xoffset;
        Pitch += yoffset;

        // make sure that when pitch is out of bounds, screen doesn't get flipped
        if (constrainPitch)
        {
            if (Pitch > 89.0f)
                Pitch = 89.0f;
            if (Pitch < -89.0f)
                Pitch = -89.0f;
        }

        // update Front, Right and Up Vectors using the updated Euler angles
        updateCameraVectors();
    }

    float getVelocity(){
        return velocity;
    }

    // processes input received from a mouse scroll-wheel event. Only requires input on the vertical wheel-axis
   /* void ProcessMouseScroll(float yoffset)
    {
        Zoom -= (float)yoffset;
        if (Zoom < 1.0f)
            Zoom = 1.0f;
        if (Zoom > 45.0f)
            Zoom = 45.0f; 
    } */

private:
    // calculates the front vector from the Camera's (updated) Euler Angles
    void updateCameraVectors()
    {
        // calculate the new Front vector
        glm::vec3 front;
        front.x = cos(glm::radians(Yaw)) * cos(glm::radians(Pitch));
        front.y = sin(glm::radians(Pitch));
        front.z = sin(glm::radians(Yaw)) * cos(glm::radians(Pitch));
        Front = glm::normalize(front);
        // also re-calculate the Right and Up vector
        Right = glm::normalize(glm::cross(Front, WorldUp));  // normalize the vectors, because their length gets closer to 0 the more you look up or down which results in slower movement.
        Up    = glm::normalize(glm::cross(Right, Front));
    }
};
#endif

