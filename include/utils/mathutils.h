#ifndef MATHUTILS_H
#define MATHUTILS_H

struct Vector{
    float x;
    float y;
};
float slope(struct Vector a, struct Vector b);
unsigned int lineSteps(struct Vector a, struct Vector b);
struct Vector* differential(struct Vector a, struct Vector b);
struct Vector* lineIncrements(struct Vector a, struct Vector b);
#endif