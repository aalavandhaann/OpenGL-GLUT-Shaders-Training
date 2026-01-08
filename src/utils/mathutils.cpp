#include <algorithm>
#include "utils/mathutils.h"

struct Vector* differential(struct Vector a, struct Vector b){
    struct Vector* diff;
    diff->x = b.x - a.x;
    diff->y = b.y - a.y;

    return diff;
}

float slope(struct Vector a, struct Vector b){
    return (b.y - a.y) / (b.x - a.x);
}

unsigned int lineSteps(struct Vector a, struct Vector b){
    struct Vector* delta = differential(a, b);
    return (unsigned int) std::max(std::abs(delta->x), std::abs(delta->y));
}

struct Vector* lineIncrements(struct Vector a, struct Vector b){
    float steps = lineSteps(a, b);
    struct Vector* delta = differential(a, b);
    struct Vector* result;

    result->x = delta->x / steps; 
    result->y = delta->y / steps;

    return result;
}