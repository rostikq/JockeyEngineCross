//
// Created by user on 6/5/2026.
//

#include "Engine.h"

#include <iostream>

#include "ResourceManager.h"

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


    ResourceManager::GetInstance();
    JE::Default::LoadDefaultShaders();
}

void JE::Engine::Terminate() {
    std::cout << "[Engine] Termination" << std::endl;
    m_windowHandler.Terminate();
}

JE::Engine::~Engine() {
}

void JE::Engine::Run() {
    if (!m_isInitialized) {
        std::cout << "[Engine] Engine is not initialized to RUN!" << std::endl;
        return;
    }

    m_isRunning = true;

    while (!m_windowHandler.WindowShouldClose() && m_isRunning) {
        m_windowHandler.PollEvents();
        m_windowHandler.BeginFrame(0.1f, 0.1f, 0.1f, 1.0f);
        if (m_state != nullptr) {
            if (!m_state->IsInitialized()) m_state->Initialize();
            m_state->Update();
            m_state->Render();
        }
        m_windowHandler.EndFrame();
    }
}
