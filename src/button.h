#pragma once
#include "raylib.h"

class Button{
    private:
        Vector2 position;
        bool isClicked;        
        Color color;
    public:
        Button();
        void setPosition(Vector2 pos);
        void setClicked(bool val);
        void drawSelf();
        void setColor(Color color);
        Vector2 getPosition() const;
};