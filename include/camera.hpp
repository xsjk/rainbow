#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

enum CamMove { FORWARD, BACKWARD, LEFT, RIGHT, UP, DOWN };

class Camera {
public:
    glm::vec3 Position, Front{0,0,-1}, Up, Right, WorldUp;
    float Yaw{-90}, Pitch{0}, Speed{2.5}, Sensitivity{0.1}, Zoom{45};

    Camera(glm::vec3 pos = {0,0,3}, glm::vec3 up = {0,1,0}) : Position(pos), WorldUp(up) { update(); }

    glm::mat4 GetViewMatrix() { return glm::lookAt(Position, Position + Front, Up); }

    void ProcessKeyboard(CamMove dir, float dt) {
        float v = Speed * dt;
        if (dir == FORWARD) Position += Front * v;
        if (dir == BACKWARD) Position -= Front * v;
        if (dir == LEFT) Position -= Right * v;
        if (dir == RIGHT) Position += Right * v;
        if (dir == UP)  Position += WorldUp * v;
        if (dir == DOWN) Position -= WorldUp * v;
    }

    void ProcessMouseMovement(float xoff, float yoff) {
        Yaw += xoff * Sensitivity; Pitch += yoff * Sensitivity;
        Pitch = glm::clamp(Pitch, -89.f, 89.f);
        update();
    }

    void ProcessMouseScroll(float yoff) { Zoom = glm::clamp(Zoom - yoff, 1.f, 60.f); }

private:
    void update() {
        Front = glm::vec3{
            cos(glm::radians(Yaw)) * cos(glm::radians(Pitch)),
            sin(glm::radians(Pitch)),
            sin(glm::radians(Yaw)) * cos(glm::radians(Pitch))
        };
        Right = glm::normalize(glm::cross(Front, WorldUp));
        Up    = glm::normalize(glm::cross(Right, Front));
    }
};
