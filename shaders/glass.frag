#version 450
#extension GL_ARB_separate_shader_objects : enable

layout(set = 0, binding = 0) uniform GlassUBO
{
    mat4 model;
    mat4 view;
    mat4 proj;
    vec4 color;
} glass;

layout(location = 0) in vec2 fragTexCoord;

layout(location = 0) out vec4 outColor;

layout(set = 0, binding = 1) uniform sampler2D texSampler;

void main()
{
    vec4 color = texture(texSampler, fragTexCoord);

    outColor = vec4(color.rgb * glass.color.rgb, glass.color.a);
}