#ifndef SPRITE_H_INCLUDED
#define SPRITE_H_INCLUDED

#include "Drawable2D.h"
#include "Entity2D.h"
#include "Animation.h"

namespace GGE
{

    class Sprite : public Drawable2D
    {
        public:
            Sprite();
            virtual ~Sprite();
            inline void setCurrentAnimationName(std::string _animationName, AnimationPlayMode _playMode) { currentAnimationName = _animationName; playMode = _playMode; }
            inline std::string getCurrentAnimationName() { return currentAnimationName; }
            inline Animation* getCurrentAnimation() { return animations.at(currentAnimationName); };
            inline void addAnimation(std::string animationName, Animation *animation) { animations.insert(std::make_pair(animationName, animation)); }
            inline AnimationPlayMode getAnimationPlayMode() { return playMode; }
            inline void setEntity(Entity2D *_entity) { entity = _entity; }
            inline Entity2D* getEntity() { return entity; }

        protected:
            Entity2D *entity;
            std::map<std::string, Animation*> animations;
            std::string currentAnimationName;
            AnimationPlayMode playMode;

    };

}

#endif // SPRITE_H_INCLUDED
