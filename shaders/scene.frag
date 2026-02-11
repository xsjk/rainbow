#version 330 core
out vec4 fC;
in vec3 fP, n;

uniform vec3 ld, lc, oc, vp; // light dir, light color, obj color, view pos

void main() {
    vec3 nm = normalize(n);
    vec3 l = normalize(-ld);
    vec3 v = normalize(vp - fP);

    float d = max(dot(nm, l), 0.0); // diffuse
    float s = pow(max(dot(v, reflect(-l, nm)), 0.0), 32.0); // specular

    fC = vec4((0.2 + d + 0.5 * s) * lc * oc, 1.0); // ambient + diffuse + specular
}
