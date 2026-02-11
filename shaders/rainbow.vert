#version 330 core
layout (location = 0) in vec3 aP;

uniform mat4 m, v, p; // model, view, projection
out vec3 wP; // world position

void main() {
    wP = vec3(m * vec4(aP, 1.0));
    gl_Position = p * v * vec4(wP, 1.0);
}
