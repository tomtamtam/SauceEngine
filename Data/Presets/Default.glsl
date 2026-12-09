#define vertex

#version 330 core

layout (location = 0) in vec3 a_Position;
layout (location = 1) in vec3 a_Normals;
layout (location = 2) in vec3 a_UV;

uniform mat4 u_Transform;
uniform mat4 u_Proj;
uniform mat4 u_View;

out vec4 v_Color;
out vec2 v_UV;

void main()
{
    v_UV = a_UV.xy;
    v_Color = vec4(0.5f + a_Normals.x / 2, 0.5f + a_Normals.y / 2, 0.5f + a_Normals.z / 2, 1.0f);
    gl_Position = u_Proj * u_View * u_Transform * vec4(a_Position, 1.0f);
}

#define fragment

version 330 core

in vec4 v_Color;
in vec2 v_UV;

uniform sampler2D u_Texture;

out vec4 FragColor;

void main()
{
    FragColor = texture(u_Texture, v_UV);;
}