//
// Created by user on 6/5/2026.
//

#ifndef JOCKEYENGINECROSS_ENGINE_H
#define JOCKEYENGINECROSS_ENGINE_H

#include "../JEngineDLL.h"

#include <glad/glad.h>
#include "GLFW/glfw3.h"
#include <glm/glm.hpp>

#include "State.h"
#include "WindowHandler.h"

#include "resource/DefaultShader.h"


namespace JE {

    class JE_API Engine {
    private:
        int m_width = 0, m_height = 0;
        std::string m_title;

        bool m_isInitialized = false;
        bool m_isRunning = false;

        std::unique_ptr<State> m_state;

        WindowHandler m_windowHandler;
    public:
        Engine(int width, int height, const char* title);
        ~Engine();

        void Run();
        void Init();
        void Terminate();
        void SetState(std::unique_ptr<State>&& state) {
            m_state = std::move(state);
        }
    };
}

#endif //JOCKEYENGINECROSS_ENGINE_H