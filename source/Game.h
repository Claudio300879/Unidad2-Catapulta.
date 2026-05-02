#pragma once
#include "raylib.h"
#include "box2d.h"
#include "Bala.h"
#include <vector>

class Game {
private:
    const int screenWidth = 800;
    const int screenHeight = 450;

    const Color fondo = { 30, 30, 45, 255 };
    const Color sueloColor = { 34, 139, 34, 255 };

    float anguloMavix;         // Dirección de tiro de la catapulta
    float anguloRotacionBala;  // Ángulo de rotación del proyectil en el suelo

    b2World* world;
    b2Body* groundBody;

    std::vector<Bala*> projectiles;

    Bala* proyectilCargado;
    int estadoJuego;        // 0 = En el suelo rotando, 1 = En la catapulta listo para lanzar

    void InitPhysics();
    void SpawnProyectilEnSuelo();
    void HandleInput();
    void Update();
    void Draw();

public:
    Game();
    ~Game();

    void Run();
};