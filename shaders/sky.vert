#version 330 core
layout (location = 0) in vec3 aP;

out vec3 rD; // ray direction
uniform mat4 v, p; // view, projection

void main() {
    rD = aP;
    gl_Position = (p * mat4(mat3(v)) * vec4(aP, 1.0)).xyww; // infinite depth
}
