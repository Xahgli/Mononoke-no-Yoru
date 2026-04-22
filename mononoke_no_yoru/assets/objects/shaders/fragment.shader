#version 330 core

in vec3 ourColor; 
in vec3 Normal;
in vec2 TexCoords;
in vec3 FragPos;
in vec3 ViewPos;

out vec4 FragColor;

uniform vec4 color;
uniform sampler2D ourTexture;
uniform bool useTexture;
uniform bool isLightSource;

uniform vec3 viewPos;

struct Material {
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininess;
}; 
  
uniform Material material;

struct Light {
    vec3 position;
  
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;

    float constant;
    float linear;
    float quadratic;
};

#define NR_POINT_LIGHTS 32
uniform int numLights;
uniform Light lights[NR_POINT_LIGHTS];

vec3 CalcPointLight(Light light, vec3 normal, vec3 fragPos, vec3 viewDir);

void main()
{ 
    vec2 blockSize = vec2(2.0, 2.0); 
    vec2 snappedCoord = floor(gl_FragCoord.xy / blockSize) * blockSize;

    vec3 norm = normalize(Normal);
    vec3 viewDir = normalize(viewPos - FragPos);

    vec3 result = vec3(0.0f);
    for(int i = 0; i < numLights; i++)
        result += CalcPointLight(lights[i], norm, FragPos, viewDir);

    vec4 texColor;
    if (useTexture) {
        vec2 fakeRes = vec2(128.0, 128.0); 
        vec2 pixelatedUV = floor(TexCoords * fakeRes) / fakeRes;
        texColor = texture(ourTexture, pixelatedUV);
    } else {
        texColor = vec4(color.rgb, 1.0);
    }

    vec3 blockyColor = floor(result * 12.0) / 12.0; // fuerza a que cada canal tenga solo 8 niveles (ajustable)

    FragColor = vec4(blockyColor * texColor.rgb, texColor.a);
}

vec3 CalcPointLight(Light light, vec3 normal, vec3 fragPos, vec3 viewDir)
{
    // ambient shading
    vec3 ambient  = light.ambient  * material.ambient;

    // diffuse shading
    vec3 lightDir = normalize(light.position - fragPos);
    float diff = max(dot(normal, lightDir), 0.0);
    
    vec3 diffuse  = light.diffuse  * diff * material.diffuse;

    // specular shading
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    
    vec3 specular = light.specular * spec * material.specular;

    // attenuation
    float distance    = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * distance + 
  			     light.quadratic * (distance * distance));    

    ambient  *= attenuation;
    diffuse  *= attenuation;
    specular *= attenuation;
    return (ambient + diffuse + specular);
}

