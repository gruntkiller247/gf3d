#version 450
#extension GL_ARB_separate_shader_objects : enable

layout(binding = 1) uniform sampler2D texSampler;

layout(binding = 0) uniform UniformBufferObject
{
    mat4 model;
    mat4 view;
    mat4 proj;
    vec4 color;

    vec4 ambientColor;
    vec3 sunPos;
} ubo;

layout(location = 0) in vec2 inUV;
layout(location = 1) in vec4 inNormal;
layout(location = 2) in vec4 inColorMod;
layout(location = 3) in vec3 inWorldPos;

layout(location = 0) out vec4 outColor;


void main()
{
    vec4 texColor = texture(texSampler, inUV);

    vec3 ambient = ubo.ambientColor.rgb * ubo.ambientColor.a;
    vec3 normal = normalize(inNormal.xyz);
    vec3 lightDir = normalize(ubo.sunPos - inWorldPos);
    
    float diffuseStrength = max(dot(normal, lightDir), 0.0);
    vec3 diffuse = vec3(diffuseStrength);
    vec3 lighting = ambient + diffuse;

    vec3 litColor = texColor.rgb * lighting;
    
    outColor = vec4(litColor,texColor.a) * inColorMod;

    //DO MATH FOR NORMALS
    //outColor = texColor * inColorMod;
}
