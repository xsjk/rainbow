#version 330 core
out vec4 fC;
in vec3 wP;

uniform vec3 cP, sD; // cam pos, sun dir

vec3 h2r(float h) { // hue to rgb (S=1, L=0.5)
    return clamp(abs(mod(h * 6.0 + vec3(0.0, 4.0, 2.0), 6.0) - 3.0) - 1.0, 0.0, 1.0);
}

void main() {
    vec3 rd = normalize(wP - cP); // ray direction
    vec3 ad = -normalize(sD); // anti-solar direction
    float a = acos(dot(rd, ad)) * 57.3; // angle in degrees

    if (a < 39.5 || a > 42.5) discard;

    float t = clamp((a - 40.0) / 2.0, 0.0, 1.0); // lerp factor
    float m = 1.0; // edge mask

    if (a < 40.0) m = (a - 39.5) / 0.5;
    if (a > 42.0) m = (42.5 - a) / 0.5;

    fC = vec4(h2r(mix(0.75, 0.0, t)), m * 0.3);
}
