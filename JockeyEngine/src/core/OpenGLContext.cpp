//
// Created by rostikq on 6/7/2026.
//

#include "OpenGLContext.h"

namespace JE {
    OpenGLContext::OpenGLContext() = default;

    OpenGLContext::~OpenGLContext() = default;

    bool OpenGLContext::Initialize(int width, int height, const char* title) {
        if (!glfwInit()) {
            std::cout << "[OpenGLContext] Failed to initialize GLFW" << std::endl;
            return false;
        }

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

        m_window = glfwCreateWindow(width, height, title, nullptr, nullptr);

        if (!m_window) {
            std::cout << "[OpenGLContext] Failed to create GLFW window" << std::endl;
            glfwTerminate();
            return false;
        }

        glfwMakeContextCurrent(m_window);
        glfwSwapInterval(0);

        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
            std::cout << "[OpenGLContext] Failed to initialize GLAD" << std::endl;
            return false;
        }

        std::cout << glGetString(GL_RENDERER) << '\n';
        std::cout << glGetString(GL_VENDOR) << '\n';

        glViewport(0, 0, width, height);
        glEnable(GL_DEPTH_TEST);

        ToggleWindow(false);
        m_initialized = true;
        return true;
    }

    void OpenGLContext::Terminate() {
        std::cout << "[OpenGLContext] Termination" << std::endl;
        glfwDestroyWindow(m_window);
        glfwTerminate();
    }

    void OpenGLContext::BeginFrame(float r, float g, float b, float a) {
        if (!m_initialized) return;
        glClearColor(r, g, b, a);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void OpenGLContext::EndFrame() {
        if (!m_initialized) return;
        glfwSwapBuffers(m_window);
    }

    void OpenGLContext::ToggleWindow(bool state) {
        if (state) glfwShowWindow(m_window);
        else glfwHideWindow(m_window);
    }
} // JE