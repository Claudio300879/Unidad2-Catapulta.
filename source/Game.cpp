#include "Game.h"
#include "Bala.h"
#include <cmath>

Game::Game() : anguloMavix(45.0f), anguloRotacionBala(0.0f), proyectilCargado(nullptr), estadoJuego(0) {
    InitWindow(screenWidth, screenHeight, "Mavix - Catapulta");
    SetTargetFPS(60);
    InitPhysics();

    SpawnProyectilEnSuelo();
}

Game::~Game() {
    if (proyectilCargado) {
        delete proyectilCargado;
    }
    for (auto p : projectiles) {
        delete p;
    }
    projectiles.clear();
    delete world;
    CloseWindow();
}

void Game::InitPhysics() {
    b2Vec2 gravity(0.0f, 40.0f);
    world = new b2World(gravity);

    // 1. Configuración del Suelo
    b2BodyDef groundDef;
    groundDef.type = b2_staticBody;
    groundDef.position.Set(screenWidth / 2.0f, screenHeight - 20.0f);
    groundBody = world->CreateBody(&groundDef);

    b2PolygonShape groundShape;
    groundShape.SetAsBox(screenWidth / 2.0f, 20.0f);

    b2FixtureDef groundFixture;
    groundFixture.shape = &groundShape;
    groundFixture.friction = 0.6f;
    groundFixture.restitution = 0.3f;
    groundBody->CreateFixture(&groundFixture);

    // 2. Paredes de rebote (Izquierda, Derecha y Techo)
    b2BodyDef wallLeftDef;
    wallLeftDef.type = b2_staticBody;
    wallLeftDef.position.Set(-10.0f, screenHeight / 2.0f);
    b2Body* wallLeft = world->CreateBody(&wallLeftDef);
    b2PolygonShape wallLeftShape;
    wallLeftShape.SetAsBox(10.0f, screenHeight / 2.0f);
    wallLeft->CreateFixture(&wallLeftShape, 0.0f);

    b2BodyDef wallRightDef;
    wallRightDef.type = b2_staticBody;
    wallRightDef.position.Set(screenWidth + 10.0f, screenHeight / 2.0f);
    b2Body* wallRight = world->CreateBody(&wallRightDef);
    b2PolygonShape wallRightShape;
    wallRightShape.SetAsBox(10.0f, screenHeight / 2.0f);
    wallRight->CreateFixture(&wallRightShape, 0.0f);

    b2BodyDef ceilingDef;
    ceilingDef.type = b2_staticBody;
    ceilingDef.position.Set(screenWidth / 2.0f, -10.0f);
    b2Body* ceiling = world->CreateBody(&ceilingDef);
    b2PolygonShape ceilingShape;
    ceilingShape.SetAsBox(screenWidth / 2.0f, 10.0f);
    ceiling->CreateFixture(&ceilingShape, 0.0f);
}

void Game::SpawnProyectilEnSuelo() {
    // Ajustado para que aparezca casi pegado a la base de la catapulta
    b2Vec2 posicionSuelo(300.0f, screenHeight - 55.0f);
    anguloRotacionBala = 0.0f;

    proyectilCargado = new Bala(world, posicionSuelo, anguloRotacionBala);
    estadoJuego = 0;
}

void Game::HandleInput() {
    if (estadoJuego == 0) {
        // --- ESTADO 0: ROTAR EL PROYECTIL EN EL SUELO ---
        if (IsKeyDown(KEY_LEFT))  anguloRotacionBala += 3.0f;
        if (IsKeyDown(KEY_RIGHT)) anguloRotacionBala -= 3.0f;

        if (anguloRotacionBala >= 360.0f) anguloRotacionBala -= 360.0f;
        if (anguloRotacionBala < 0.0f)    anguloRotacionBala += 360.0f;

        if (proyectilCargado != nullptr) {
            b2Vec2 posActual = proyectilCargado->GetBody()->GetPosition();
            proyectilCargado->GetBody()->SetTransform(posActual, -anguloRotacionBala * DEG2RAD);
        }

        // Tecla C: Cargar en la catapulta
        if (IsKeyPressed(KEY_C)) {
            estadoJuego = 1;
        }
    }
    else if (estadoJuego == 1) {
        // --- ESTADO 1: APUNTAR LA CATAPULTA ---
        if (IsKeyDown(KEY_LEFT))  anguloMavix += 2.0f;
        if (IsKeyDown(KEY_RIGHT)) anguloMavix -= 2.0f;

        if (anguloMavix > 180.0f) anguloMavix = 180.0f;
        if (anguloMavix < 0.0f)   anguloMavix = 0.0f;

        // Lanzar con ESPACIO
        if (IsKeyPressed(KEY_SPACE)) {
            float radianes = anguloMavix * DEG2RAD;

            float fuerzaImpulso = 350000.0f;
            b2Vec2 direccionImpulso(
                cosf(radianes) * fuerzaImpulso,
                -sinf(radianes) * fuerzaImpulso
            );

            proyectilCargado->GetBody()->ApplyLinearImpulseToCenter(direccionImpulso, true);

            projectiles.push_back(proyectilCargado);
            proyectilCargado = nullptr;

            SpawnProyectilEnSuelo();
        }
    }
}

void Game::Update() {
    HandleInput();

    if (estadoJuego == 1 && proyectilCargado != nullptr) {
        float radianes = anguloMavix * DEG2RAD;
        Vector2 centroCatapulta = { 350.0f, (float)screenHeight - 100.0f };

        b2Vec2 posPunta(
            centroCatapulta.x + cosf(radianes) * 70.0f,
            centroCatapulta.y - sinf(radianes) * 70.0f
        );

        proyectilCargado->GetBody()->SetTransform(posPunta, -anguloRotacionBala * DEG2RAD);
        proyectilCargado->GetBody()->SetLinearVelocity(b2Vec2(0.0f, 0.0f));
        proyectilCargado->GetBody()->SetAngularVelocity(0.0f);
    }

    world->Step(1.0f / 60.0f, 8, 3);
}

void Game::Draw() {
    BeginDrawing();
    ClearBackground(fondo);

    // 1. Suelo visual
    DrawRectangle(0, screenHeight - 40, screenWidth, 40, sueloColor);

    // 2. Proyectil actual
    if (proyectilCargado != nullptr) {
        proyectilCargado->Draw();
    }

    // 3. Proyectiles ya lanzados
    for (const auto& p : projectiles) {
        p->Draw();
    }

    // 4. Textos de interfaz dinámica
    DrawText("SISTEMA FISICO DE LANZAMIENTO", 20, 20, 24, YELLOW);
    if (estadoJuego == 0) {
        DrawText("[FLECHAS] Rotar Cuadrado  --  [C] Cargar en Catapulta", 20, 55, 18, GREEN);
        DrawText(TextFormat("Rotacion: %.0f deg", anguloRotacionBala), 20, 80, 16, RAYWHITE);
    }
    else {
        DrawText("[FLECHAS] Apuntar Catapulta  --  [ESPACIO] Lanzar", 20, 55, 18, RED);
        DrawText(TextFormat("Angulo Catapulta: %.0f deg", anguloMavix), 20, 80, 16, RAYWHITE);
    }

    // 5. Dibujo visual de la Catapulta
    Vector2 centroCatapulta = { 350.0f, (float)screenHeight - 100.0f };
    Vector2 puntoDestino = {
        centroCatapulta.x + cosf(anguloMavix * DEG2RAD) * 70.0f,
        centroCatapulta.y - sinf(anguloMavix * DEG2RAD) * 70.0f
    };

    DrawLineEx({ centroCatapulta.x, (float)screenHeight - 40.0f }, centroCatapulta, 8.0f, BROWN);
    DrawLineEx(centroCatapulta, puntoDestino, 4.0f, RED);
    DrawCircleV(centroCatapulta, 8, DARKGRAY);

    EndDrawing();
}

void Game::Run() {
    while (!WindowShouldClose()) {
        Update();
        Draw();
    }
}