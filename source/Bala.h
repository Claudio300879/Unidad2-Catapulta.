#pragma once
#include "raylib.h"
#include "box2d.h"

class Bala {
private:
    b2Body* body;
    float width;
    float height;
    Color color;

public:
    Bala(b2World* world, b2Vec2 position, float angleInDegrees);
    ~Bala();

    void Draw();
    b2Body* GetBody() const { return body; }
};