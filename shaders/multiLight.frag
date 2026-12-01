#version 330

#define MAX_LIGHTS 16

#define POINT_LIGHT 0
#define DIRECTIONAL_LIGHT 1
#define SPOT_LIGHT 2

#define FALLOFF_HARD 0
#define FALLOFF_LINEAR 1
#define FALLOFF_SMOOTH 2
#define FALLOFF_FOCUS 3

in vec3 vertexColor;
in vec3 worldPosition;
in vec3 worldNormal;
in vec2 vertexUV;

out vec4 FragColor;

struct Material {
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininess;
};

struct Light {
    int type;

    vec3 position;
    vec3 direction;
    vec3 color;

    float intensity;

    float constant;
    float linear;
    float quadratic;

    float innerCutoff;
    float outerCutoff;

    int falloff;
    bool enabled;
};

uniform Material material;

uniform Light lights[MAX_LIGHTS];
uniform int numberOfLights = 0;

uniform vec3 ambientLight;
uniform vec3 viewPosition;

uniform sampler2D textureUnitID;
uniform bool hasTexture = false;

float calculateAttenuation(Light light, float distance) {
    float coef = light.constant + light.linear * distance
               + light.quadratic * distance * distance;

    return 1.0 / coef;
}

float calculateSpotFalloff(Light light, vec3 L) {
    float theta = dot(-L, normalize(light.direction));

    if (light.falloff == FALLOFF_HARD) {
        return theta > light.outerCutoff ? 1.0 : 0.0;
    }

    if (light.falloff == FALLOFF_LINEAR) {
        return clamp(
            (theta - light.outerCutoff) / 1.0 - light.outerCutoff, 0.0, 1.0
        );
    }

    if (light.falloff == FALLOFF_SMOOTH) {
        return smoothstep(light.outerCutoff, light.innerCutoff, theta);
    }

    float t = clamp(
        (theta - light.outerCutoff)
            / max(light.innerCutoff - light.outerCutoff, 0.00001),
        0.0,
        1.0
    );

    return pow(t, 3.0);
}

vec3 calculateLight(Light light, vec3 N, vec3 V, vec3 v_color) {
    if (!light.enabled) {
        return vec3(0.0);
    }

    vec3 L;
    float attenuation = 1.0;
    float cone = 1.0;

    if (light.type == DIRECTIONAL_LIGHT) {
        L = normalize(-light.direction);
    } else {
        vec3 delta = light.position - worldPosition;
        float distance = length(delta);

        if (distance < 0.00001) {
            return vec3(0.0);
        }

        L = delta / distance;

        attenuation = calculateAttenuation(light, distance);

        if (light.type == SPOT_LIGHT) {
            cone = calculateSpotFalloff(light, L);
        }
    }

    if (cone <= 0.0) {
        return vec3(0.0);
    }

    float diff = max(dot(N, L), 0.0);

    if (diff <= 0.0) {
        return vec3(0.0);
    }

    vec3 R = normalize(reflect(-L, N));

    float spec = pow(max(dot(V, R), 0.0), max(material.shininess, 1.0));

    vec3 diffuse = diff * material.diffuse * v_color;

    vec3 specular = spec * material.specular;

    return light.color * light.intensity * attenuation * cone
         * (diffuse + specular);
}

void main() {
    vec3 N = normalize(worldNormal);
    vec3 V = normalize(viewPosition - worldPosition);

    vec3 v_color = vec3(1.0);

    if (!hasTexture) {
        v_color = vertexColor;
    }

    if (hasTexture) {
        v_color = texture(textureUnitID, vertexUV).rgb;
    }

    vec3 result = ambientLight * material.ambient * v_color;

    for (int i = 0; i < numberOfLights; ++i) {
        result += calculateLight(lights[i], N, V, v_color);
    }

    FragColor = vec4(result, 1.0);
}
