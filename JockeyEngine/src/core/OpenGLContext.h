//
// Created by rostikq on 6/7/2026.
//

#ifndef JOCKEYENGINECROSS_WINDOWHANDLER_H
#define JOCKEYENGINECROSS_WINDOWHANDLER_H
#include <memory>

#include "glad/glad.h"
#include "GLFW/glfw3.h"
#include <JEngineDLL.h>

namespace JE {
    class JE_API OpenGLContext {
    private:
        GLFWwindow* m_window = nullptr;

        bool m_initialized = false;
    public:
        OpenGLContext();
        bool Initialize(int width, int height, const char* title);
        void Terminate();

        void BeginFrame(float r, float g, float b, float a);
        void EndFrame();
        void PollEvents() { glfwPollEvents(); }

        void SetViewportSize(int width, int height) {
            glViewport(0, 0, width, height);
        }

        void ToggleWindow(bool state);

        bool WindowShouldClose() { return glfwWindowShouldClose(m_window); }

        void ToggleMouseLock(bool lock) {
            glfwSetInputMode(m_window, GLFW_CURSOR, (lock ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL));
        }

        ~OpenGLContext();

        GLFWwindow* GetWindow() const { return m_window; }
    };
} // JE

#endif //JOCKEYENGINECROSS_WINDOWHANDLER_H