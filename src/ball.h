#pragma once
#include "raylib.h"

class Ball{
    private:
        // Circle attributes for raylib draw function
        Vector2 position; // position of center
        float radius;
        // velocity
        Vector2 velocity;
        // mass
        float mass;
        // color 
        Color color;
    public:
        Ball();
        Ball(float x, float y, float radius);
        Ball(Vector2 pos, float radius);
        void setPosition(Vector2 pos);
        void setPosition(float x, float y);
        void setRadius(float radius);
        void setVelocity(float x, float y);
        void setVelocity(Vector2 velocity);
        void setMass(float mass);
        Vector2 getPosition() const;
        Vector2 getVelocity() const;
        float getRadius() const;
        float getMass() const;
        void setColor(Color color);
        void drawSelf();
        float getKineticEnergy() const;
};