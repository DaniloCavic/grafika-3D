#version 330 core

in vec3 chNormal;
in vec2 chTex;
out vec4 outCol;

uniform vec4 uColor;

void main()
{
    // privremeno sencenje da se strane kvadra razlikuju, dok se ne doda svetlo
    vec3 n = normalize(chNormal);
    float shade = 0.7 + 0.3 * dot(n, normalize(vec3(0.3, 0.8, 0.5)));
    outCol = vec4(uColor.rgb * shade, uColor.a);
}
