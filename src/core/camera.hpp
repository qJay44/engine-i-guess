#pragma once

struct Camera {
  vec3 position{10.f, 10.f, 10.f};
  vec3 up{0.f, 1.f, 0.f};
  vec2 sensitivity{2.f, 2.f};
  float yaw = glm::radians(-120.f);
  float pitch = glm::radians(-30.f);
  float speed = 10.f;
  float speedMult = 2.f;

  vec3 orientation = utils::getDirectionYawPitchRad(yaw, pitch);

  mat4 proj;
  mat4 view;
  mat4 pv;
  mat4 pvInv;

  void moveCallback(vec2 mousePos, vec2 windowSize);
  void setPerspectiveProjection(float fov, float aspectRatio, float near, float far);
  void update();
};

