#version 450
#extension GL_ARB_separate_shader_objects : enable


layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec3 inNormal;
layout(location = 2) in vec2 inTexCoord;

layout(location = 0) out vec2 fragTexCoord;
layout(location = 1) out vec3 vNormal;
layout(location = 2) out vec3 vViewDir;

layout(set = 0, binding = 0) uniform GlassUBO
{
    mat4 model;
    mat4 view;
    mat4 proj;
    vec4 color;

    float ior;
	float thickness;
	float refractionStr;

    vec4 ambientColor;
} glass;


void main()
{
    gl_Position  = glass.proj * glass.view * glass.model * vec4(inPosition, 1.0);
    fragTexCoord = inTexCoord;

    mat3 normalMatrix = transpose(inverse(mat3(glass.model)));
    vNormal = normalize(normalMatrix * inNormal);

    vec3 cameraPosition = inverse(glass.view)[3].xyz;
    vec4 worldPosition = glass.model * vec4(inPosition, 1.0);
    vViewDir = normalize(cameraPosition - worldPosition.xyz);
}