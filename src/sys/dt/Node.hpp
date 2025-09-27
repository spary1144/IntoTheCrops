#pragma once

#include "../../man/utils/types.hpp"
struct Node {  // This class represents each node in the decision tree.

	virtual void run(Manentity_type& EM, Entity& e) noexcept = 0;

	virtual ~Node() noexcept = default;

	float distance(int x1, int y1, int x2, int y2) noexcept{ return std::sqrt(std::pow(x2 - x1, 2) + std::pow(y2 - y1, 2) * 1.0);}
	float length(int x1, int z1, int x2, int z2) noexcept { return std::sqrt(x1*z1 + x2*z2); };
};