#version 330 core
out vec4 fC;
in vec3 rD;

uniform vec3 sD;

void main() {
    vec3 d = normalize(rD);
    vec3 s = normalize(-sD);

    float c = dot(d, s);
    float sm = pow(max(c, 0.0), 500.0); // sun disk
    float gm = pow(max(c, 0.0), 20.0); // glow mask

    vec3 sky = mix(vec3(0.4, 0.6, 0.9), vec3(0.1, 0.4, 0.8), max(d.y, 0.0));
    fC = vec4(sky + vec3(0.3, 0.2, 0.1) * (sm * 2.0 + gm * 0.5), 1.0);
}
