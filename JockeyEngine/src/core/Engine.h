//
// Created by rostikq on 6/5/2026.
//

#ifndef JOCKEYENGINECROSS_ENGINE_H
#define JOCKEYENGINECROSS_ENGINE_H

#include "../JEngineDLL.h"

#include <glad/glad.h>
#include "GLFW/glfw3.h"
#include <glm/glm.hpp>

#include "AudioSystem.h"
#include "InputHandler.h"
#include "State.h"
#include "Timer.h"
#include "OpenGLContext.h"

#include "resource/DefaultShader.h"


namespace JE {

    class JE_API Engine : public IListener {
    private:
        int m_width = 0, m_height = 0;
        std::string m_title;

        bool m_isInitialized = false;
        bool m_isRunning = false;
        bool m_mouseLocked = true;

        std::unique_ptr<State> m_state;

        InputHandler m_inputHandler;
        EventManager m_eventManager;
        ResourceManager* m_resourceManager = nullptr;
        AudioSystem* m_audioSystem = nullptr;

        Timer m_timer;

        float m_elapsedTime = 0.0f;

        OpenGLContext m_windowHandler;
    public:
        Engine(int width, int height, const char* title);
        ~Engine();

        void Run();
        void Init();
        void Terminate();
        void SetState(std::unique_ptr<State>&& state) {
            m_state = std::move(state);
        }

        EventManager& GetEventManager() { return m_eventManager; }

        void OnEvent(const Event& event) override;
    };
}

#endif //JOCKEYENGINECROSS_ENGINE_H