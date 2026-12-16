#ifndef ENTITY2D_H_INCLUDED
#define ENTITY2D_H_INCLUDED

#include <string>
#include "Definitions.h"

namespace GGE
{

// Lightweight 2D game state, kept separate from 3D transforms.
class Entity2D
{
public:
    explicit Entity2D(const std::string& name = "Entity2D")
        : position{0.0f, 0.0f}, previousPosition{0.0f, 0.0f},
          nextPosition{0.0f, 0.0f}, dimension{0.0f, 0.0f},
          rotation(0.0f), name(name)
    {
    }

    Vector2* getPosition() { return &position; }
    const Vector2* getPosition() const { return &position; }
    Vector2* getDimension() { return &dimension; }
    const Vector2* getDimension() const { return &dimension; }
    Vector2* getPreviousPosition() { return &previousPosition; }
    Vector2* getNextPosition() { return &nextPosition; }
    float getRotation() const { return rotation; }

    void setPosition(float x, float y) { position = Vector2{x, y}; }
    void setDimension(float x, float y) { dimension = Vector2{x, y}; }
    void setRotation(float value) { rotation = value; }
    void setPreviousPosition(float x, float y) { previousPosition = Vector2{x, y}; }
    void setNextPosition(float x, float y) { nextPosition = Vector2{x, y}; }
    const std::string& getName() const { return name; }

private:
    Vector2 position;
    Vector2 previousPosition;
    Vector2 nextPosition;
    Vector2 dimension;
    float rotation;
    std::string name;
};

}

#endif // ENTITY2D_H_INCLUDED
