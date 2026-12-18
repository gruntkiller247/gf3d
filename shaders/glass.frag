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

    vec4 ambientColor;
} glass;

layout(location = 0) in vec2 fragTexCoord;

layout(location = 0) out vec4 outColor;

layout(set = 0, binding = 1) uniform sampler2D texSampler;

layout(location = 1) in vec3 vNormal;
layout(location = 2) in vec3 vViewDir;

vec3 sunEnvironment(vec3 dir)
{
    vec3 sunDir = normalize(vec3(0.5, 0.8, 0.3));

    // How directly we are looking toward the sun
    float sun = max(dot(normalize(dir), sunDir), 0.0);

    // Sun disc
    float sunDisc = pow(sun, 256.0);

    // Sun glow
    float sunGlow = pow(sun, 16.0);

    vec3 skyColor = vec3(0.25, 0.4, 0.7);
    vec3 sunColor = vec3(1.0, 0.85, 0.6);

    return skyColor + sunColor * sunGlow * 0.5
                     + sunColor * sunDisc * 2.0;
}

void main()
{   
    vec3 N = normalize(vNormal);
    vec3 V = normalize(vViewDir);
    
    //I have the IOR
    float chromatic = 0.02;

    vec3 Tr = refract(-V,N,1.0 / (glass.ior - chromatic));
    vec3 Tg = refract(-V,N,1.0 /glass.ior);
    vec3 Tb = refract(-V,N,1.0 / (glass.ior + chromatic));

    //Note - TODO Link this with the real sun in the level later! Stole from Tutorial.

    float sun1 = pow(max(dot(Tr, normalize(vec3(0.5, 0.8, 0.3))), 0.0), 64.0);
    float sun2 = pow(max(dot(Tg, normalize(vec3(0.5, 0.8, 0.3))), 0.0), 64.0);
    float sun3 = pow(max(dot(Tb, normalize(vec3(0.5, 0.8, 0.3))), 0.0), 64.0);

    vec3 temp = vec3(1.5,1.2,0.9);
    vec3 red = temp * sun1;
    vec3 green = temp * sun2;
    vec3 blue = temp * sun3;

    vec3 refrColor = vec3(red.r, green.g, blue.b);

    float NdotV = max(dot(N,V), 0.0);

    float iorMath = pow((glass.ior - 1.0) / (glass.ior + 1.0),2.0);
    float fresnel = iorMath + (1.0 - iorMath) * pow(1.0 - NdotV, 5.0);
    float alpha = mix(0.1, 0.9, fresnel);

    vec3 R = reflect(-V, N);
    vec3 reflColor = temp * pow(max(dot(R, normalize(vec3(0.5, 0.8, 0.3))), 0.0), 64.0);
    
    vec3 col = mix(reflColor * glass.color.rgb, reflColor,fresnel);

    outColor = vec4(reflColor * alpha, glass.color.a * glass.ambientColor);
}

