#pragma once
#include <glm/vec3.hpp>
#include <array>
struct DecisionTree;
struct CIA{
    //DecisionTree dt{};
    DecisionTree* dt;
    
    //Pathfinding WayPoints
    static constexpr glm::vec3 invalid{};
    static constexpr uint8_t tot_patrol{11}; 
    std::array<glm::vec3, tot_patrol> targets; 
    float arrival_radius{1.f}; 
    uint8_t current{}; 


    //Steering
    float max_vel{0.005};
    static constexpr float velocity{1.f};
    static constexpr float ttarrive{0.5f};

};