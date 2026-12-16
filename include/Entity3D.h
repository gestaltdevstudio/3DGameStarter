#ifndef ENTITY3D_H_INCLUDED
#define ENTITY3D_H_INCLUDED

#include <string>
#include "Definitions.h"

namespace GGE
{

// Game-side transform and motion state for a 3D object. Drawables may hold a
// non-owning reference to this entity and read its interpolated transform.
class Entity3D
{
public:
    explicit Entity3D(const std::string& name = "Entity3D")
        : position(0.0f, 0.0f, 0.0f),
          previousPosition(0.0f, 0.0f, 0.0f),
          nextPosition(0.0f, 0.0f, 0.0f),
          size(1.0f, 1.0f, 1.0f),
          velocity(0.0f, 0.0f, 0.0f),
          orientation(0.0f, 0.0f, 0.0f, 1.0f),
          name(name)
    {
    }

    Vector3* getPosition() { return &position; }
    const Vector3* getPosition() const { return &position; }
    Vector3* getPreviousPosition() { return &previousPosition; }
    Vector3* getNextPosition() { return &nextPosition; }
    Vector3* getSize() { return &size; }
    const Vector3* getSize() const { return &size; }
    Vector3* getVelocity() { return &velocity; }
    const Vector3* getVelocity() const { return &velocity; }
    Quaternion* getOrientation() { return &orientation; }
    const Quaternion* getOrientation() const { return &orientation; }

    void setPosition(float x, float y, float z)
    {
        position = Vector3(x, y, z);
        previousPosition = nextPosition = position;
    }
    void setPosition(const Vector3& value) { setPosition(value.x, value.y, value.z); }
    void setInterpolatedPosition(float x, float y, float z)
    {
        position = Vector3(x, y, z);
    }
    void setPreviousPosition(float x, float y, float z)
    {
        previousPosition = Vector3(x, y, z);
    }
    void setNextPosition(float x, float y, float z)
    {
        nextPosition = Vector3(x, y, z);
    }
    void setSize(float x, float y, float z) { size = Vector3(x, y, z); }
    void setVelocity(float x, float y, float z) { velocity = Vector3(x, y, z); }
    void setOrientation(float x, float y, float z, float w)
    {
        orientation = Quaternion(x, y, z, w);
    }
    const std::string& getName() const { return name; }

private:
    Vector3 position;
    Vector3 previousPosition;
    Vector3 nextPosition;
    Vector3 size;
    Vector3 velocity;
    Quaternion orientation;
    std::string name;
};

}

#endif // ENTITY3D_H_INCLUDED
