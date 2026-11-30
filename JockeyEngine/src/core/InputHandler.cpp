//
// Created by rostikq on 7/5/2026.
//

#include "InputHandler.h"

#include "Logger.h"
#include "events/sysEvents/CursorPosCallback.h"
#include "events/sysEvents/KeyChangedEvent.h"
#include "events/sysEvents/MouseButtonChangedEvent.h"
#include "events/sysEvents/ViewportChangedEvent.h"

#define castToIh(ptr) static_cast<InputHandler*>(ptr)

namespace JE {
    void InputHandler::Initialize(GLFWwindow *window, EventManager *eventManager) {
        m_window = window;
        m_eventManager = eventManager;

        glfwSetWindowUserPointer(m_window, this);
        glfwSetFramebufferSizeCallback(m_window, ViewportChangeCallback);
        glfwSetKeyCallback(m_window, KeyCallback);
        glfwSetCursorPosCallback(m_window, CursorPosCallback);
        glfwSetMouseButtonCallback(m_window, MouseButtonCallback);

        Logger::Info("[InputHandler] initialized successfully");
    }

    void InputHandler::ViewportChangeCallback(GLFWwindow *window, int width, int height) {
        auto handler = castToIh(glfwGetWindowUserPointer(window));

        auto event = std::make_shared<ViewportChangedEvent>();
        event->width = width;
        event->height = height;

        handler->m_eventManager->PendEvent(event);
    }

    void InputHandler::KeyCallback(GLFWwindow *window, int key, int scancode, int action, int mods) {
        auto handler = castToIh(glfwGetWindowUserPointer(window));

        auto event = std::make_shared<KeyChangedEvent>();
        event->Key = key;
        event->Scancode = scancode;
        event->Action = action;
        event->Mods = mods;

        handler->m_eventManager->PendEvent(event);
    }

    void InputHandler::CursorPosCallback(GLFWwindow *window, double xpos, double ypos) {
        auto ihptr = castToIh(glfwGetWindowUserPointer(window));

        double deltaX = 0, deltaY = 0;

        if (ihptr->m_lastMouseX != -1.0f && ihptr->m_lastMouseY != -1.0f) {
            deltaX = xpos - ihptr->m_lastMouseX;
            deltaY = ypos - ihptr->m_lastMouseY;
        }
        ihptr->m_lastMouseX = xpos;
        ihptr->m_lastMouseY = ypos;

        double normDeltaX = 0, normDeltaY = 0;
        normDeltaX = deltaX / ihptr->m_windowX;
        normDeltaY = deltaY / ihptr->m_windowY;

        auto event = std::make_shared<JE::CursorPosCallback>();
        event->deltaX   = normDeltaX;
        event->deltaY   = normDeltaY;
        event->newX = xpos;
        event->newY = ypos;

        ihptr->m_eventManager->PendEvent(event);

    }

    void InputHandler::MouseButtonCallback(GLFWwindow *window, int button, int action, int mods) {
        auto ihptr = castToIh(glfwGetWindowUserPointer(window));


        std::shared_ptr<MouseButtonChangedEvent> event = std::make_shared<MouseButtonChangedEvent>(button, action, mods);

        ihptr->m_eventManager->PendEvent(event);

    }
}
