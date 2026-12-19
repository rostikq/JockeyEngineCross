//
// Created by rostikq on 6/5/2026.
//

#include <core/Engine.h>

#include "states/GameState.h"
#include "states/TestMenu.h"
#include "states/client/TestClientState.h"
#include "states/server/TestServerState.h"

int main(int argc, char **argv) {
    JE::Logger::StartLogging("jengine_session.log");


    char variant = 0;

    JE::Engine engine(1280, 720, "Resurrection");

    while (variant != '1' && variant != '2' && variant != '3' && variant != '4'
        && variant != '5') {
        std::cout << "Choose variant: 1 - client, 2 - server, 3 - server-client,\n"
                     "4 - test menu" << std::endl;
        std::cin >> variant;
    }

    switch (variant) {
        case '1': {
            auto clientState = std::make_shared<TestClientState>(engine);
            std::string address;
            std::cout << "Enter server address: ";
            std::cin >> address;
            engine.Init();
            engine.AddState(clientState);
            clientState->Connect(address);
            break;
        }
            case '2': {
            auto serverState = std::make_shared<TestServerState>(engine, 1488);
            engine.Init();
            engine.AddState(serverState);
            serverState->Initialize();
            break;
            }
            case '3': {
                auto serverState = std::make_shared<TestServerState>(engine, 1488);
                auto clientState = std::make_shared<TestClientState>(engine);
                engine.Init();
                engine.AddState(serverState);
                engine.AddState(clientState);
                serverState->Initialize();
                clientState->ConnectToLocalServer(serverState->CreateLocalClient());
            break;
            }
        case '4': {
            auto testMenu = std::make_shared<TestMenu>(engine);
            engine.Init();
            engine.AddState(testMenu);
        }
        case '5': {
            auto gameState = std::make_shared<GameState>(engine);
            engine.Init();
            engine.AddState(gameState);
        }
    }
    engine.Run();
    engine.Terminate();

    return 0;
}
