//
// Created by rostikq on 7/5/2026.
//

#include "InputHandler.h"

#include "Logger.h"
#include "events/sysEvents/ViewportChangedEvent.h"

#define castToIh(ptr) static_cast<InputHandler*>(ptr)

namespace JE {
    void InputHandler::Initialize(GLFWwindow *window, EventManager *eventManager) {
        m_window = window;
        m_eventManager = eventManager;

        glfwSetWindowUserPointer(m_window, this);
        glfwSetFramebufferSizeCallback(m_window, ViewportChangeCallback);

        Logger::Log("[InputHandler] initialized successfully");
    }

    void InputHandler::ViewportChangeCallback(GLFWwindow *window, int width, int height) {
        auto handler = castToIh(glfwGetWindowUserPointer(window));

        auto event = std::make_shared<ViewportChangedEvent>();
        event->width = width;
        event->height = height;

        handler->m_eventManager->PendEvent(event);



    }
}
