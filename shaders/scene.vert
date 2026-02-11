#version 330 core
layout (location = 0) in vec3 aP;
layout (location = 1) in vec3 aN;

out vec3 fP, n; // frag pos, normal
uniform mat4 m, v, p; // model, view, projection

void main() {
    fP = vec3(m * vec4(aP, 1.0));
    n = mat3(transpose(inverse(m))) * aN;
    gl_Position = p * v * vec4(fP, 1.0);
}
