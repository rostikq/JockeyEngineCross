//
// Created by user on 6/8/2026.
//

#include "GameState.h"

GameState::GameState(JE::Engine &engine) : JE::State(engine) {
    std::cout << "Resurrection GameState has constructed\n";
}

void GameState::Initialize() {
    std::cout << "Resurrection GameState has initialized\n";

    JE::State::Initialize();
}

void GameState::Update() {
    // TODO Realize game update
}
void GameState::Render() {
    // TODO Realize game render
}

GameState::~GameState() = default;
