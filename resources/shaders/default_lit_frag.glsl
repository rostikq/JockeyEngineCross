#version 460 core

in vec3 vWorldPos;
in vec3 vNormal;
in vec2 vUV;
in vec4 vLightSpacePos;
in mat3 vTNB;

uniform sampler2D uTexture;
uniform sampler2D uNormalMap;
uniform sampler2D uShadowMap;

uniform bool uUseNormalMap = true;

// Direction the light is shining *towards*.
uniform vec3 uLightDirection = normalize(vec3(-0.5, -1.0, -0.3));
uniform vec3 uLightColor = vec3(0.9765, 0.7176, 0.4235);
uniform vec3 uAmbientColor = vec3(0.3843, 0.4118, 0.5961);

out vec4 FragColor;

float calculateShadow(vec4 lightSpacePos)
{
    vec3 ndc = lightSpacePos.xyz / lightSpacePos.w;

    if (ndc.x < -1.0 || ndc.x > 1.0 ||
        ndc.y < -1.0 || ndc.y > 1.0 ||
        ndc.z < -1.0 || ndc.z > 1.0)
    {
        return 1.0;
    }

    vec2 shadowMapUV = ndc.xy * 0.5 + 0.5;

    float closestDepth = texture(uShadowMap, shadowMapUV).r;
    float currentDepth = ndc.z * 0.5 + 0.5;

    float bias = 0.0002;

    return currentDepth - bias > closestDepth
        ? 0.0
        : 1.0;
}

void main()
{
    vec3 albedo = texture(uTexture, vUV).rgb;
    float alpha = texture(uTexture, vUV).a;

    vec3 wNormal = normalize(vNormal);

    if (uUseNormalMap)
    {
        vec3 normalMap = texture(uNormalMap, vUV).rgb;
        normalMap = normalMap * 2.0 - 1.0;

        normalMap = normalize(normalMap);

        mat3 TNB = vTNB;
        vec3 worldNormal = normalize(TNB * normalMap);
        wNormal = worldNormal;
    }
    vec3 normal = wNormal;

    // Light comes from the opposite direction.
    float NdotL = max(dot(normal, -normalize(uLightDirection)), 0.0);

    vec3 ambient = uAmbientColor * albedo;
    vec3 diffuse = NdotL * uLightColor * albedo;

    float shadow = (alpha < 0.1) ? 1.0 : calculateShadow(vLightSpacePos);

    FragColor = vec4(ambient + diffuse * shadow, alpha);
}