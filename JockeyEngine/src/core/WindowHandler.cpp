//
// Created by rostikq on 6/7/2026.
//

#include "WindowHandler.h"

namespace JE {
    WindowHandler::WindowHandler() = default;

    WindowHandler::~WindowHandler() = default;

    bool WindowHandler::Initialize(int width, int height, const char* title) {
        if (!glfwInit()) {
            std::cout << "[WindowHandler] Failed to initialize GLFW" << std::endl;
            return false;
        }

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

        m_window = glfwCreateWindow(width, height, title, nullptr, nullptr);

        if (!m_window) {
            std::cout << "[WindowHandler] Failed to create GLFW window" << std::endl;
            glfwTerminate();
            return false;
        }

        glfwMakeContextCurrent(m_window);
        glfwSwapInterval(0);

        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
            std::cout << "[WindowHandler] Failed to initialize GLAD" << std::endl;
            return false;
        }

        std::cout << glGetString(GL_RENDERER) << '\n';
        std::cout << glGetString(GL_VENDOR) << '\n';

        glViewport(0, 0, width, height);
        glEnable(GL_DEPTH_TEST);
        m_initialized = true;
        return true;
    }

    void WindowHandler::Terminate() {
        std::cout << "[WindowHandler] Termination" << std::endl;
        glfwDestroyWindow(m_window);
        glfwTerminate();
    }

    void WindowHandler::BeginFrame(float r, float g, float b, float a) {
        if (!m_initialized) return;
        glClearColor(r, g, b, a);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void WindowHandler::EndFrame() {
        if (!m_initialized) return;
        glfwSwapBuffers(m_window);
    }
} // JE