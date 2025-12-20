#pragma once

#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera
{
public:

    Camera() = delete;
    Camera(glm::vec3 start_position = glm::vec3(0.0f, 0.0f, 0.0f));

    glm::mat4 GetViewMatrix() const;

    void ProcessMouseMovement(float xoffset, float yoffset);
    
    void ProcessKeyboard(glm::vec3 direction, float deltaTime);

private:

    glm::vec3 position;
    glm::vec3 front;
    glm::vec3 up;
    glm::vec3 right;
    glm::vec3 world_up;

    float fov;              /// field of view in degrees
    float yaw;              /// Left/Right rotation
    float pitch;            /// Up/Down rotation

    float movement_speed;
    float mouse_sensitivity;

    void updateCameraVectors();
};