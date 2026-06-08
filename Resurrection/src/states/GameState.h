//
// Created by user on 6/8/2026.
//

#ifndef JOCKEYENGINECROSS_GAMESTATE_H
#define JOCKEYENGINECROSS_GAMESTATE_H
#include "core/State.h"


class GameState final: public JE::State{
public:
    GameState(JE::Engine& engine);
    ~GameState() override;

    void Initialize() override;
    void Update() override;
    void Render() override;
};


#endif //JOCKEYENGINECROSS_GAMESTATE_H