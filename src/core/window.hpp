#pragma once

typedef struct GLFWwindow GLFWwindow;

ivec2 windowGetSize(GLFWwindow* window);
vec2 windowGetSizef(GLFWwindow* window);
vec2 windowGetCenter(GLFWwindow* window);
vec2 windowGetMousePos(GLFWwindow* window);
float windowGetAspectRatio(GLFWwindow* window);

