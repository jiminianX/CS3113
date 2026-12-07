#version 330

// Lecture 10's vertex shader, plus the vertex colour so tints still work.

in vec3 vertexPosition;
in vec2 vertexTexCoord;
in vec4 vertexColor;

out vec2 fragTexCoord;
out vec2 fragPosition; // world position, for measuring distance to lights
out vec4 fragColor;

uniform mat4 mvp;

void main()
{
    fragTexCoord = vertexTexCoord;
    fragColor    = vertexColor;
    fragPosition = vertexPosition.xy;
    gl_Position  = mvp * vec4(vertexPosition, 1.0);
}
