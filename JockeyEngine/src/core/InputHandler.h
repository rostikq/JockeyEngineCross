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

        double m_windowX = 640.0f;
        double m_windowY = 480.0f;

        double m_lastMouseX = -1.0f;
        double m_lastMouseY = -1.0f;

        static void ViewportChangeCallback(GLFWwindow* window, int width, int height);
        static void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
        static void CursorPosCallback(GLFWwindow* window, double xpos, double ypos);
        static void MouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
    public:
        InputHandler() = default;
        ~InputHandler() = default;

        void Initialize(GLFWwindow* window, EventManager* eventManager);
    };
}
