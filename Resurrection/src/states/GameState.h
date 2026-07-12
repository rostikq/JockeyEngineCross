//
// Created by rostikq on 6/8/2026.
//

#ifndef JOCKEYENGINECROSS_GAMESTATE_H
#define JOCKEYENGINECROSS_GAMESTATE_H
#include "core/State.h"
#include "resource/Shader.h"
#include "world/World.h"
#include "world/Camera.h"
#include "world/Entity.h"


class GameState final: public JE::State{
private:
    JE::World m_world;

    JE::Camera* m_camera = nullptr;

public:
    GameState(JE::Engine& engine);
    ~GameState() override;

    void Initialize() override;
    void Update() override;
    void Render() override;
};


#endif //JOCKEYENGINECROSS_GAMESTATE_H