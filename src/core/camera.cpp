#include "camera.hpp"
#include "glm/ext/matrix_clip_space.hpp"
#include "glm/ext/matrix_transform.hpp"

void Camera::moveCallback(vec2 mousePos, vec2 windowSize) {
  static bool firstMove = true;

  if (firstMove) {
    mousePos.x = windowSize.x * 0.5f;
    mousePos.y = windowSize.y * 0.5f;
    firstMove = false;
  }

  vec2 windowCenter = windowSize * 0.5f;
  vec2 distFromCenter = mousePos - windowCenter;

  vec2 delta = sensitivity * (distFromCenter - windowCenter);
  yaw += delta.x;
  pitch += -delta.y;

  yaw = fmod(yaw, 2.f * PI);
  pitch = glm::clamp(pitch, -PI_2 + 0.1f, PI_2 - 0.1f);

  orientation = utils::getDirectionYawPitchRad(yaw, pitch);
}

void Camera::setPerspectiveProjection(float fov, float aspectRatio, float near, float far) {
  proj = glm::perspective(fov, aspectRatio, near, far);
}

void Camera::update() {
  vec3 lookPos = position + orientation;

  view = glm::lookAt(position, lookPos, up);
  pv = proj * view;
  pvInv = glm::inverse(pv);
}

