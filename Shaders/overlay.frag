#version 330 core

in vec2 chTex;
out vec4 outCol;

uniform sampler2D uTex;
uniform float uAlpha;

void main()
{
    vec4 c = texture(uTex, chTex);
    outCol = vec4(c.rgb, c.a * uAlpha);
}
