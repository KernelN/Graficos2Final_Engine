#include "glew.h"
#include "glfw3.h"

#include "Input.h"

Input::Input() {
        _window = NULL;
        mousePosition = glm::vec3(1.0f);
        mouseDelta = glm::vec2(0.0f);
        _mouseLocked = false;
}
Input::Input(GLFWwindow* window) {
        _window = window;
        mousePosition = glm::vec3(1.0f);
        mouseDelta = glm::vec2(0.0f);
        _mouseLocked = false;
}
Input::~Input() {
	if (_window) _window = NULL;
}

void Input::SetWindow(GLFWwindow* window) {
	_window = window;
}

bool Input::GetKey(KeyCode key) {
	return glfwGetKey(_window, static_cast<int>(key)) == GLFW_PRESS;
}

bool Input::GetKeyUp(KeyCode key) {
	return glfwGetKey(_window, static_cast<int>(key)) == GLFW_RELEASE;
}

bool Input::GetMouseButton(MouseButtons mb) {
        return glfwGetMouseButton(_window, static_cast<int>(mb)) == GLFW_PRESS;
}

bool Input::GetMouseButtonUp(MouseButtons mb) {
        return glfwGetMouseButton(_window, static_cast<int>(mb)) == GLFW_RELEASE;
}

glm::vec2 Input::GetMousePosition2D() {
	double xPos, yPos;
	glfwGetCursorPos(_window, &xPos, &yPos);

	mousePosition = glm::vec3(xPos, yPos, 0.0f);

	return mousePosition;
}

glm::vec3 Input::GetMousePosition3D() {
        double xPos, yPos, zPos;
        zPos = 0;
        glfwGetCursorPos(_window, &xPos, &yPos);

        mousePosition = glm::vec3(xPos, yPos, zPos);

        return mousePosition;
}

glm::vec2 Input::GetMouseDelta() {
        double xPos, yPos;
        glfwGetCursorPos(_window, &xPos, &yPos);

        glm::vec2 currentPosition = glm::vec2(static_cast<float>(xPos), static_cast<float>(yPos));
        glm::vec2 lastPosition = glm::vec2(mousePosition.x, mousePosition.y);
        mouseDelta = currentPosition - lastPosition;
        mousePosition = glm::vec3(currentPosition, 0.0f);

        return mouseDelta;
}

void Input::SetMouseLock(bool shouldLock) {
        if (!_window) return;

        if (shouldLock)
        {
                glfwSetInputMode(_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
                // reset positions to avoid jump
                double xPos, yPos;
                glfwGetCursorPos(_window, &xPos, &yPos);
                mousePosition = glm::vec3(xPos, yPos, 0.0f);
                mouseDelta = glm::vec2(0.0f);
        }
        else
                glfwSetInputMode(_window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
                
        _mouseLocked = shouldLock;        
}

bool Input::IsMouseLocked() {
        return _mouseLocked;
}

void Input::UnloadWindow() {
        if (_window) _window = NULL;
}