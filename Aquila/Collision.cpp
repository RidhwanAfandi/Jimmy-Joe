#include "Collision.h"

bool CollisionIntersection_RectRect(const AABB& aabb1, const AEVec2& vel1, const AABB& aabb2, const AEVec2& vel2, float& firstTimeOfCollision)
{
    // checking for static collisions

    if (!(aabb1.min.x > aabb2.max.x || aabb2.min.x > aabb1.max.x || aabb1.max.y < aabb2.min.y || aabb2.max.y < aabb1.min.y))
    {
        return true;
    }

    // if no static collision check for dynamic collision
    AEVec2 vRel = { 0.0f, 0.0f };
    vRel.x = vel2.x - vel1.x;
    vRel.y = vel2.y - vel1.y;

    float tFirst = 0;
    float tLast = static_cast<float>(AEFrameRateControllerGetFrameTime());

    // working with x axis
    if (vRel.x < 0)
    {
        if (aabb1.min.x > aabb2.max.x)
        {
            return false; // No intersection and B is moving away
        }
        else if (aabb1.max.x < aabb2.min.x)
        {
            tFirst = (aabb1.max.x - aabb2.min.x) / vRel.x;
        }
    }
    else if (vRel.x > 0)
    {
        if (aabb1.min.x > aabb2.max.x)
        {
            tFirst = (std::max)((aabb1.min.x - aabb2.max.x) / vRel.x, tFirst);
        }
        else if (aabb1.max.x > aabb2.min.x)
        {
            tLast = (std::min)((aabb1.max.x - aabb2.min.x) / vRel.x, tLast);
        }
        else if (aabb1.max.x < aabb2.min.x)
        {
            return false; // No intersection and B is moving away
        }
    }
    else // vRel.x == 0 B is moving parallel to the opposite coordinates
    {
        if (aabb1.max.x < aabb2.min.x)
        {
            return false;
        }
        else if (aabb1.min.x > aabb2.max.x)
        {
            return false;
        }
    }

    // Working with y-axis
    if (vRel.y < 0)
    {
        if (aabb1.min.y > aabb2.max.y)
        {
            return false; // No intersection and B is moving down away from A
        }
        else if (aabb1.max.y < aabb2.min.y)
        {
            float newTFirst = (aabb1.max.y - aabb2.min.y) / vRel.y;
            if (newTFirst > tFirst)
            {
                tFirst = newTFirst;
            }
        }
    }
    else if (vRel.y > 0)
    {
        if (aabb1.max.y < aabb2.min.y)
        {
            return false; // No intersection and B is moving up away from A
        }
        else if (aabb1.min.y > aabb2.max.y)
        {
            float newTFirst = (aabb1.min.y - aabb2.max.y) / vRel.y;
            if (newTFirst > tFirst)
            {
                tFirst = newTFirst;
            }
        }
    }
    else // vRel.y == 0, B is moving parallel to the y-axis
    {
        if (aabb1.max.y < aabb2.min.y || aabb1.min.y > aabb2.max.y)
        {
            return false; // No overlap, so no collision is possible on the y-axis
        }
    }

    if (tFirst > tLast)
    {
        return false;
    }

    firstTimeOfCollision = tFirst;
    return true;
}