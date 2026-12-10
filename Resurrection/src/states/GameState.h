//
// Created by rostikq on 6/8/2026.
//

#ifndef JOCKEYENGINECROSS_GAMESTATE_H
#define JOCKEYENGINECROSS_GAMESTATE_H
#include "../game/input/IControllable.h"
#include "core/State.h"
#include "resource/Shader.h"


#include "../game/input/PlayerInput.h"
#include "core/EventManager.h"
#include "core/physics/PhysicsSystem.h"
#include "networking/ClientImpl.h"
#include "networking/ServerImpl.h"
#include "world/World.h"
#include "world/WorldRenderer.h"


class GameState final: public JE::State, public JE::IListener{
private:

    double m_elapsedTime = 0;

    JE::EventManager& m_eventManager;

    PlayerInput m_input;

    std::weak_ptr<JE::TransformComponent> m_cameraTransform;

    JE::World m_world;
    JE::WorldRenderer m_worldRenderer;

    JE::ServerImpl m_server;

public:
    GameState(JE::Engine& engine);
    ~GameState() override;

    void Initialize() override;
    void Update(double deltaTime) override;
    void Render() override;

    void OnEvent(const JE::Event &event) override;
};


#endif //JOCKEYENGINECROSS_GAMESTATE_H