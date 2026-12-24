#include <GLFW/glfw3.h>
#include "system/Events.h"
#include <functional>



void EventManager::subscribe(EventType type, std::function<bool(const Event&)> callback) {
    getEventListeners()[type].push_back(callback);
}

void EventManager::clearAllListeners() {
    getEventListeners().clear();
}


void EventManager::dispatch(Event &ev) {
    const EventType eventType = ev.type;
    const auto listeners = getEventListeners();
    const auto iter = listeners.find(eventType);

    if (iter == listeners.end()) return;
    for (auto func : iter->second) {
        if (func(ev)) break;
    }

    return;
}

void EventManager::mouseButtonCallback(GLFWwindow* window, int button, int action, int /*mods*/) {
    Event ev{};

    double xpos = 0, ypos = 0;
    glfwGetCursorPos(window, &xpos, &ypos);
    ev.mouseButton = { button, xpos, ypos };

    if (action == GLFW_PRESS) {
        ev.type = EventType::MousePressed;
    } else if (action == GLFW_RELEASE) {
        ev.type = EventType::MouseReleased;
    } else {
        return;
    }
    dispatch(ev);
};

// All callbacks
void EventManager::keyCallback(GLFWwindow*, int key, int /*scancode*/, int action, int /*mods*/){
    if (key == GLFW_KEY_UNKNOWN) return;

    Event ev{};
    ev.key = { key };

    if (action == GLFW_PRESS) {
        ev.type = EventType::KeyPressed;
    } else if (action == GLFW_REPEAT) {
        ev.type = EventType::KeyRepeated;
    } else if (action == GLFW_RELEASE) {
        ev.type = EventType::KeyReleased;
    } else {
        return;
    }
    dispatch(ev);
};

void EventManager::charCallback(GLFWwindow*, unsigned int codepoint){
    Event ev{};
    ev.type = EventType::CharInput;
    ev.charInput = { codepoint };
    dispatch(ev);
};

void EventManager::windowResizeCallback(GLFWwindow*, int width, int height){
    Event ev{};
    ev.type = EventType::WindowResize;
    ev.resize = { static_cast<unsigned>(width), static_cast<unsigned>(height)};
    dispatch(ev);
};

void EventManager::framebufferSizeCallback(GLFWwindow*, int width, int height){
    Event ev{};
    ev.type = EventType::FramebufferResize;
    ev.resize = { static_cast<unsigned>(width), static_cast<unsigned>(height)};
    dispatch(ev);
};
void EventManager::contentScaleCallback(GLFWwindow*, float xscale, float yscale){
    Event ev{};
    ev.type = EventType::ContentScale;
    ev.vec2 = { static_cast<double>(xscale), static_cast<double>(yscale) };
    dispatch(ev);
};
void EventManager::windowCloseCallback(GLFWwindow*){
    Event ev{};
    ev.type = EventType::WindowClose;
    dispatch(ev);
};

void EventManager::cursorPosCallback(GLFWwindow*, double xpos, double ypos){
    Event ev{};
    ev.type = EventType::MouseMove;
    ev.vec2 = { xpos, ypos };
    dispatch(ev);
};

void EventManager::cursorScrollCallback(GLFWwindow*, double xoffset, double yoffset){
    Event ev{};
    ev.type = EventType::MouseScroll;
    ev.vec2 = { xoffset, yoffset };
    dispatch(ev);
};
