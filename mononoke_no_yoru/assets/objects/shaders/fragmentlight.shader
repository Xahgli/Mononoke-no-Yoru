#version 330 core
out vec4 FragColor;

uniform vec4 color;
uniform bool useTexture;

void main()
{
    if(!useTexture)
        FragColor = color;
    else
        FragColor = vec4(1.0, 0.0, 1.0, 1.0);
}

// #version 330 core

// in vec2 TexCoords;

// out vec4 FragColor;

// uniform sampler2D ourTexture;
// uniform bool useTexture;
// uniform vec4 color;

// void main()
// {
//     if (useTexture) {
//         vec4 texColor = texture(ourTexture, TexCoords);
//         FragColor = texColor;
//     } else {
//         FragColor = color;
//     }
// }

// #version 330 core

// out vec4 FragColor;

// void main()
// {
//     FragColor = vec4(1.0, 0.0, 1.0, 1.0); // Magenta puro
// }
