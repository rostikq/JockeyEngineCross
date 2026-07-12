//
// Created by rostikq on 6/5/2026.
//

#include <core/Engine.h>

#include "states/GameState.h"

int main() {
    JE::Engine engine(1280, 720, "Resurrection");
    auto gameState = std::make_unique<GameState>(engine);
    engine.SetState(std::unique_ptr<JE::State>(std::move(gameState)));
    engine.Init();
    engine.Run();
    engine.Terminate();

    return 0;
}
