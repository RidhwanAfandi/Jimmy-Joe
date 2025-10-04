#pragma once

#include <algorithm> 
#include <cmath>     

#include "AEEngine.h"
#include "GameObjectManager.h"



bool CollisionIntersection_RectRect(const AABB& aabb1,            //Input
	const AEVec2& vel1,           //Input 
	const AABB& aabb2,            //Input 
	const AEVec2& vel2,           //Input
	float& firstTimeOfCollision); //Output: the calculated value of tFirst, must be returned here