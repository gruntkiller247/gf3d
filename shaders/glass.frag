#version 450
#extension GL_ARB_separate_shader_objects : enable

layout(set = 0, binding = 0) uniform GlassUBO
{
    mat4 model;
    mat4 view;
    mat4 proj;
    vec4 color;

    float ior;
	float thickness;
	float refractionStr;
} glass;

layout(location = 0) in vec2 fragTexCoord;

layout(location = 0) out vec4 outColor;

layout(set = 0, binding = 1) uniform sampler2D texSampler;

layout(location = 1) in vec3 vNormal;
layout(location = 2) in vec3 vViewDir;

void main()
{   
    vec3 N = normalize(vNormal);
    vec3 V = normalize(vViewDir);
    vec3 R = reflect(-V, N);

    float NdotV = max(dot(normalize(vNormal), normalize(vViewDir)), 0.0);

    float iorMath = pow((glass.ior - 1.0) / (glass.ior + 1.0),2.0);
    float fresnel = iorMath + (1.0 - iorMath) * pow(1.0 - NdotV, 5.0);
    
    float alpha = mix(0.1, 0.9, fresnel);

    vec3 reflectedColor = vec3(0.9, 0.95, 1.0);
    vec4 color = texture(texSampler, fragTexCoord);

    reflectedColor = mix(color.rgb * glass.color.rgb, reflectedColor, fresnel);

    outColor = vec4(reflectedColor, glass.color.a * alpha);
}