#include "window.hpp"

#include <GLFW/glfw3.h>

ivec2 windowGetSize(GLFWwindow* window) {
  assert(window);
  ivec2 res;
  glfwGetWindowSize(window, &res.x, &res.y);
  return res;
}

vec2 windowGetSizef(GLFWwindow* window) {
  return vec2(windowGetSize(window));
}

vec2 windowGetCenter(GLFWwindow* window) {
  return windowGetSizef(window) * 0.5f;
}

vec2 windowGetMousePos(GLFWwindow* window) {
  assert(window);
  double x, y;
  glfwGetCursorPos(window, &x, &y);

  return vec2(x, y);
}

float windowGetAspectRatio(GLFWwindow* window) {
  vec2 winSize = windowGetSizef(window);
  return winSize.x / winSize.y;
}

