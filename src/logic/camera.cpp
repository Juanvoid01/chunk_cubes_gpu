#include "camera.hpp"
#include <cmath>

Camera::Camera(glm::vec3 start_position)
    : position(start_position),
      world_up(glm::vec3(0.0f, 1.0f, 0.0f)),
      yaw(-90.0f),   // Pointing towards -Z by default
      pitch(0.0f),
      movement_speed(5.0f),
      mouse_sensitivity(0.1f),
      fov(45.0f) 
{
    updateCameraVectors();
}

glm::mat4 Camera::GetViewMatrix() const {
    return glm::lookAt(position, position + front, up);
}

void Camera::ProcessKeyboard(glm::vec3 direction, float deltaTime) {

    const float velocity = movement_speed * deltaTime;
    
    if (direction.x > 0) position += front * velocity; // W
    if (direction.x < 0) position -= front * velocity; // S
    if (direction.y > 0) position -= right * velocity; // A
    if (direction.y < 0) position += right * velocity; // D
}

void Camera::ProcessMouseMovement(float xoffset, float yoffset) {
    xoffset *= mouse_sensitivity;
    yoffset *= mouse_sensitivity;

    yaw   += xoffset;
    pitch += yoffset;

    // Constraint: Prevent screen flip when looking straight up/down
    if (pitch > 89.0f)  pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;

    updateCameraVectors();
}

void Camera::updateCameraVectors() {
    // Calculate the new Front vector using Spherical Coordinates

    const float new_front_x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    const float new_front_y = sin(glm::radians(pitch));
    const float new_front_z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    
    front = glm::normalize(glm::vec3{new_front_x, new_front_y, new_front_z});
    
    // Also re-calculate the Right and Up vector
    // normalize the vectors, because their length gets closer to 0 the more you look up or down which results in slower movement.
    right = glm::normalize(glm::cross(front, world_up));  
    up    = glm::normalize(glm::cross(right, front));
}