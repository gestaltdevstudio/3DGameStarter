#include "../include/GameModel.h"

#include <algorithm>

#if defined(GGE_DESKTOP)
#include "../include/OS_GLFW.h"
#endif

namespace GGE
{

GameModel::GameModel()
    : player("Player"), touchLeft(false), touchRight(false), touchJump(false),
      jumpWasDown(false), jumping(false), floorHeight(0.0f), turnAngle(0.0f)
{
}

GameModel::~GameModel()
{
}

void GameModel::initModel()
{
    player.setSize(1.5f, 1.5f, 1.5f);
    player.setPosition(0.0f, player.getSize()->y * 0.5f, 0.0f);
    player.setVelocity(0.0f, 0.0f, 0.0f);
    floorHeight = 0.0f;
    touchLeft = touchRight = touchJump = false;
    jumpWasDown = jumping = false;
    turnAngle = 0.0f;
}

void GameModel::setTouchControls(bool left, bool right, bool jump)
{
    touchLeft = left;
    touchRight = right;
    touchJump = jump;
}

void GameModel::step(float deltaTime)
{
    if (deltaTime <= 0.0f)
        return;

    InputSystem* input = InputSystem::getInstance();
    float direction = 0.0f;
    if (touchLeft || input->isKeyDown(GGE_LEFT) || input->isKeyDown(GGE_A))
        direction -= 1.0f;
    if (touchRight || input->isKeyDown(GGE_RIGHT) || input->isKeyDown(GGE_D))
        direction += 1.0f;

    bool jumpDown = touchJump || input->isKeyDown(GGE_UP)
                 || input->isKeyDown(GGE_SPACE) || input->isKeyDown(GGE_W);

#if defined(GGE_DESKTOP)
    JoystickState joystickState;
    if (OS::getInstance()->getJoystickState(0, &joystickState))
    {
        const JoystickMap map = OS::getInstance()->getJoystickMap(0);
        if (map.axisX >= 0 && map.axisX < 6)
        {
            const float axis = joystickState.axes[map.axisX];
            if (axis < -0.2f)
                direction = std::min(direction, axis);
            else if (axis > 0.2f)
                direction = std::max(direction, axis);
        }
        if (map.jump >= 0 && map.jump < 15)
            jumpDown = jumpDown || joystickState.buttons[map.jump] == GLFW_PRESS;
    }
#endif

    direction = std::max(-1.0f, std::min(1.0f, direction));

    const float acceleration = 18.0f;
    const float friction = 12.0f;
    const float maximumSpeed = 4.0f;
    const float gravity = 18.0f;
    const float jumpSpeed = 7.0f;

    Vector3* velocity = player.getVelocity();
    const Vector3* next = player.getNextPosition();
    const float groundY = floorHeight + player.getSize()->y * 0.5f;
    const bool onGround = next->y <= groundY + 0.001f && velocity->y <= 0.0f;

    if (direction != 0.0f)
    {
        velocity->x += direction * acceleration * deltaTime;
        velocity->x = std::max(-maximumSpeed, std::min(maximumSpeed, velocity->x));
    }
    else
    {
        const float damping = std::max(0.0f, 1.0f - friction * deltaTime);
        velocity->x *= damping;
        if (std::abs(velocity->x) < 0.01f)
            velocity->x = 0.0f;
    }

    if (jumpDown && !jumpWasDown && onGround)
    {
        velocity->y = jumpSpeed;
        jumping = true;
    }
    jumpWasDown = jumpDown;

    velocity->y -= gravity * deltaTime;

    const Vector3 previous = *player.getNextPosition();
    player.setPreviousPosition(previous.x, previous.y, previous.z);
    float nextX = previous.x + velocity->x * deltaTime;
    float nextY = previous.y + velocity->y * deltaTime;
    const float nextZ = previous.z;

    if (nextY <= groundY)
    {
        nextY = groundY;
        velocity->y = 0.0f;
        jumping = false;
    }

    player.setNextPosition(nextX, nextY, nextZ);

    // Keep the sample object animated while all transform state remains model-owned.
    turnAngle += deltaTime * 45.0f;
    player.setOrientation(0.0f, 1.0f, 0.0f, glm::radians(turnAngle));
}

void GameModel::interpolate(float alpha)
{
    const Vector3* previous = player.getPreviousPosition();
    const Vector3* next = player.getNextPosition();
    alpha = std::max(0.0f, std::min(1.0f, alpha));

    player.setInterpolatedPosition(
        previous->x * (1.0f - alpha) + next->x * alpha,
        previous->y * (1.0f - alpha) + next->y * alpha,
        previous->z * (1.0f - alpha) + next->z * alpha);
}

void GameModel::checkCollision()
{
    const float groundY = floorHeight + player.getSize()->y * 0.5f;
    Vector3* position = player.getPosition();
    if (position->y < groundY)
    {
        player.setInterpolatedPosition(position->x, groundY, position->z);
        if (player.getVelocity()->y < 0.0f)
            player.getVelocity()->y = 0.0f;
        jumping = false;
    }
}

void GameModel::finishModel()
{
    // Entity3D is a value owned by this model.
}

}
