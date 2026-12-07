#version 330

// Lecture 10's lighting shader: one light (on the hero) that fades with
// distance. minBrightness is how much of the area stays visible far from it.

uniform sampler2D texture0;
uniform vec2  lightPosition;
uniform float minBrightness;

in vec2 fragTexCoord;
in vec2 fragPosition;
in vec4 fragColor;

out vec4 finalColor;

// Adjustable attenuation parameters
const float LINEAR_TERM    = 0.00003; // linear term
const float QUADRATIC_TERM = 0.00003; // quadratic term

float attenuate(float distance, float linearTerm, float quadraticTerm)
{
    float attenuation = 1.0 / (1.0 +
                               linearTerm * distance +
                               quadraticTerm * distance * distance);

    return max(attenuation, minBrightness);
}

void main()
{
    float distance   = distance(lightPosition, fragPosition);
    float brightness = attenuate(distance, LINEAR_TERM, QUADRATIC_TERM);
    vec4  color      = texture(texture0, fragTexCoord) * fragColor; // fragColor: the sprite's tint
    finalColor = vec4(color.rgb * brightness, color.a);
}
