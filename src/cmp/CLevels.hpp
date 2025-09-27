#pragma once
#include <array>
#include <vector>
#include <cstdint>
struct CLevels
{   //??????????????????????????????????????????????
    std::vector<int> lvl_1_objects_status{};
    //std::array<int, 10> lvl_1_objects_status{0,0,0,0,0,0,0,0,0,0}; 
    //[0] -> first text first way ------
    //[1] -> second text second way -----
    //[2] -> door
    //[3] -> third text grave yard -----
    //[4] -> key
    //[5] -> burnable
    //[6] -> fourth text going to level 2 ------
    //[7] -> fiveth text going to level 2 ------

    std::array<int, 1> lvl_2_objects_status{0};
};
