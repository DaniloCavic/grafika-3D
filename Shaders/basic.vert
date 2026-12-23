#version 330 core

layout(location = 0) in vec3 inPos;
layout(location = 1) in vec3 inNormal;
layout(location = 2) in vec2 inTex;

uniform mat4 uM; // lokalne koordinate -> svet
uniform mat4 uV; // svet -> prostor kamere
uniform mat4 uP; // prostor kamere -> projekcija

out vec3 chNormal;
out vec2 chTex;

void main()
{
    gl_Position = uP * uV * uM * vec4(inPos, 1.0);
    // normale ne smeju da se mnoze samo sa uM kad skaliranje nije isto po svim osama
    chNormal = mat3(transpose(inverse(uM))) * inNormal;
    chTex = inTex;
}
