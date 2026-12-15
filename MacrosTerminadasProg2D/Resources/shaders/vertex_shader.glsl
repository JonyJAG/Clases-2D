#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoord;

out vec2 TexCoord;

uniform mat4 mModel;
uniform mat4 mView;
uniform mat4 mProjection;

void main()
{
    gl_Position = mProjection * mView * mModel * vec4(aPos, 1.0f);
    TexCoord = aTexCoord;
}