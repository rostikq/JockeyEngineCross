//
// Created by rostikq on 6/5/2026.
//

#include "Engine.h"

#include <iostream>
#include <steam/steamnetworkingsockets.h>

#include "Logger.h"
#include "ResourceManager.h"
#include "events/sysEvents/KeyChangedEvent.h"
#include "events/sysEvents/ViewportChangedEvent.h"
#include "resource/DefaultModel.h"
#include "resource/DefaultTexture.h"

JE::Engine::Engine(int width, int height, const char *title) :
m_width(width), m_height(height), m_title(title) {
    std::cout << "Engine created with window " << title << " " << width << "x" << height << std::endl;
}

void JE::Engine::Init() {
    std::cout << "[Engine] Initialization" << std::endl;

    if (m_windowHandler.Initialize(m_width, m_height, m_title.c_str())) {
        m_isInitialized = true;
    } else {
        std::cout << "[Engine] Failed to initialize engine" << std::endl;
    }


    Logger::StartLogging("JEsession.log");

    m_inputHandler.Initialize(m_windowHandler.GetWindow(), &m_eventManager);


    m_eventManager.AddListener(this);

    SteamDatagramErrMsg errorMessage;
    if (!GameNetworkingSockets_Init(nullptr, errorMessage)) {
        Logger::Error("[Engine] SteamNetworkingSockets_Init failed: ", errorMessage);
        return;
    }
    Logger::Info("[Engine] SteamNetworkingSockets_Init succeeded");


    m_resourceManager =  &ResourceManager::GetInstance();
    m_audioSystem = &AudioSystem::Get();
    JE::Default::LoadDefaultShaders();
    Default::LoadDefaultTextures();
    Default::LoadDefaultModels();
    Logger::Info("Jockey Engine initialized");
}

void JE::Engine::Terminate() {
    Logger::Info("[Engine] Termination");
    Logger::Info("[Engine] Engine has been running for ", m_elapsedTime, " seconds!");

    m_eventManager.RemoveListener(this);

    m_windowHandler.Terminate();
    Logger::TerminateLogging();
}

JE::Engine::~Engine() {
}

void JE::Engine::Run() {
    if (!m_isInitialized) {
        std::cout << "[Engine] Engine is not initialized to RUN!" << std::endl;
        return;
    }

    m_isRunning = true;

    double deltaTime = 0.0f;

    while (!m_windowHandler.WindowShouldClose() && m_isRunning) {
        m_timer.Start();

        deltaTime = m_timer.GetElapsedTime();
        m_elapsedTime += deltaTime;

        m_windowHandler.PollEvents();
        m_eventManager.DispatchAllEvents();

        m_windowHandler.BeginFrame(0.1f, 0.1f, 0.1f, 1.0f);

        if (!m_states.empty()) {
            for (auto& state : m_states) {
                if (!state->IsInitialized()) state->Initialize();
                state->Update(deltaTime);
                state->Render();
            }
        }
        m_windowHandler.EndFrame();

        m_timer.Stop();
    }
}

void JE::Engine::OnEvent(const Event& event) {

    if (event.GetType() == EventType::VIEWPORT_CHANGE_EVENT) {
        const auto* vcEvent =  static_cast<const ViewportChangedEvent*>(&event);
        m_windowHandler.SetViewportSize(vcEvent->width, vcEvent->height);
        Logger::Info("[Engine] Viewport changed");
    }
    if (event.GetType() == EventType::KEY_CHANGE_EVENT) {
        const auto* keyEvent = static_cast<const KeyChangedEvent*>(&event);
        if (keyEvent->Action == GLFW_PRESS && keyEvent->Key == GLFW_KEY_ESCAPE) {
            m_mouseLocked = !m_mouseLocked;
            m_windowHandler.ToggleMouseLock(m_mouseLocked);
        }
    }
}
