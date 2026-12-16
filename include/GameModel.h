#ifndef GAMEMODEL_H_INCLUDED
#define GAMEMODEL_H_INCLUDED

#include "Model.h"
#include "Entity3D.h"
#include "InputSystem.h"

namespace GGE
{

    class GameModel : public Model
    {
        public:
            GameModel();
            ~GameModel();
            void step(float deltaTime);
            void finishModel();
            void initModel();
            inline Entity3D* getPlayer() { return &player; }
            void interpolate(float alpha);
            void checkCollision();
            void setTouchControls(bool left, bool right, bool jump);

        protected:
            Entity3D player;
            bool touchLeft;
            bool touchRight;
            bool touchJump;
            bool jumpWasDown;
            bool jumping;
            float floorHeight;
            float turnAngle;

    };

}

#endif // GAMEMODEL_H_INCLUDED
