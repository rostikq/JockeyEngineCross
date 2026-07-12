#pragma once
//
// Created by rostikq on 7/5/2026.
//

#include <GLFW/glfw3.h>

#include "EventManager.h"

namespace JE {
    class InputHandler final {
    private:
        GLFWwindow* m_window = nullptr;
        EventManager *m_eventManager = nullptr;

        static void ViewportChangeCallback(GLFWwindow* window, int width, int height);
    public:
        InputHandler() = default;
        ~InputHandler() = default;

        void Initialize(GLFWwindow* window, EventManager* eventManager);
    };
}
