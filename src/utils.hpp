#pragma once

#include <glm/trigonometric.hpp>

namespace utils {

#define UTILS_PRINT_IVEC4(v) fprintf(stderr, "[%s] = [%d, %d, %d, %d]\n", #v, v.x, v.y, v.z, v.w);
#define UTILS_PRINT_IVEC3(v) fprintf(stderr, "[%s] = [%d, %d, %d]\n", #v, v.x, v.y, v.z);
#define UTILS_PRINT_IVEC2(v) fprintf(stderr, "[%s] = [%d, %d]\n", #v, v.x, v.y);
#define UTILS_PRINT_VEC4(v)  fprintf(stderr, "[%s] = [%.2f, %.2f, %.2f, %.2f]\n", #v, v.x, v.y, v.z, v.w);
#define UTILS_PRINT_VEC3(v)  fprintf(stderr, "[%s] = [%.2f, %.2f, %.2f]\n", #v, v.x, v.y, v.z);
#define UTILS_PRINT_VEC2(v)  fprintf(stderr, "[%s] = [%.2f, %.2f]\n", #v, v.x, v.y);

inline vec3 getDirectionYawPitchRad(float yaw, float pitch) {
  return {
    glm::cos(yaw) * glm::cos(pitch),
    glm::sin(pitch),
    glm::sin(yaw) * glm::cos(pitch)
  };
}

inline vec3 getDirectionYawPitchDeg(float yaw, float pitch) {
  return getDirectionYawPitchRad(glm::radians(yaw), glm::radians(pitch));
}

std::string readFile(const fspath& path);
void writeFile(const fspath& path, const char* data, size_t dataSize);

} // namespace utils

