#include "Bala.h"
#include <cmath>

Bala::Bala(b2World* world, b2Vec2 position, float angleInDegrees) {
    width = 30.0f;
    height = 30.0f;
    color = YELLOW;

    // 1. Definición del cuerpo dinámico
    b2BodyDef bodyDef;
    bodyDef.type = b2_dynamicBody;
    bodyDef.position = position;
    bodyDef.angle = -angleInDegrees * DEG2RAD;

    body = world->CreateBody(&bodyDef);

    // 2. Forma geométrica del proyectil (Caja)
    b2PolygonShape shape;
    shape.SetAsBox(width / 2.0f, height / 2.0f);

    // 3. Propiedades físicas del proyectil
    b2FixtureDef fixtureDef;
    fixtureDef.shape = &shape;
    fixtureDef.density = 1.2f;      // Masa calculada a partir de la densidad
    fixtureDef.friction = 0.4f;     // Rozamiento al deslizarse
    fixtureDef.restitution = 0.35f; // Capacidad de rebote

    body->CreateFixture(&fixtureDef);
}

Bala::~Bala() {
    if (body) {
        body->GetWorld()->DestroyBody(body);
    }
}

void Bala::Draw() {
    b2Vec2 pos = body->GetPosition();
    float angle = body->GetAngle() * RAD2DEG;

    Rectangle rect = { pos.x, pos.y, width, height };
    Vector2 origin = { width / 2.0f, height / 2.0f };

    DrawRectanglePro(rect, origin, -angle, color);
    DrawRectangleLinesEx(rect, 2, ORANGE);
}