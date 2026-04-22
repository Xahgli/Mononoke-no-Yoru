#version 330 core
out vec4 FragColor;

in vec3 ourColor; 
in vec2 TexCoord;

uniform vec4 color;
uniform sampler2D ourTexture;
uniform bool useTexture;
uniform bool isFontTexture;

void main() 
{
    if (useTexture){
        
        if(isFontTexture){
            vec4 texColor = texture(ourTexture, TexCoord);
            FragColor = vec4(color.rgb * texColor.r, texColor.r);
        } else {
            FragColor = texture(ourTexture, TexCoord);
        }

    } else {
        FragColor = color;
    }
}
