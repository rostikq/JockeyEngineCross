//
// Created by rostikq on 6/8/2026.
//

#ifndef JOCKEYENGINECROSS_GAMESTATE_H
#define JOCKEYENGINECROSS_GAMESTATE_H
#include "../game/input/IControllable.h"
#include "core/State.h"
#include "resource/Shader.h"
#include "ui/Canvas.h"
#include "world/World.h"
#include "world/Camera.h"
#include "world/Entity.h"

#include "../game/input/PlayerInput.h"
#include "core/physics/PhysicsSystem.h"
#include "world/AudioListener.h"
#include "world/AudioSource.h"


class GameState final: public JE::State, public JE::IListener{
private:
    JE::World m_world;
    JE::Canvas m_canvas;

    double m_elapsedTime = 0;

    JE::Camera m_camera;

    JE::EventManager& m_eventManager;

    std::weak_ptr<IControllable> m_controller;
    PlayerInput m_input;

    std::shared_ptr<JE::AudioListener> m_audioListener;

    std::shared_ptr<JE::AudioSource> m_audioSource;

    std::weak_ptr<JE::Entity> m_box;
    std::weak_ptr<JE::Entity> m_box2;

    JPH::BodyID m_boxId;

    JE::PhysicsSystem m_physicsSystem;

public:
    GameState(JE::Engine& engine);
    ~GameState() override;

    void Initialize() override;
    void Update(double deltaTime) override;
    void Render() override;

    void OnEvent(const JE::Event &event) override;
};


#endif //JOCKEYENGINECROSS_GAMESTATE_H