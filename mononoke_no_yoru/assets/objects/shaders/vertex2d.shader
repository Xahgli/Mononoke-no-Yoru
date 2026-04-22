#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 2) in vec2 aTexCoord;

uniform mat4 model;
uniform mat4 projection;
uniform mat4 view;

out vec2 TexCoord;
out vec3 ourColor;

uniform vec4 color;

void main() 
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    ourColor = color.rgb;
    TexCoord = aTexCoord;
}