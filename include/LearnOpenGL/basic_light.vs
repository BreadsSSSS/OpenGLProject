#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;

out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoord;


uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    //把顶点坐标转为世界空间坐标，求每个像素点得位置，来让光照更好反射
    FragPos = vec3(model * vec4(aPos, 1.0));
    //Normal = aNormal;  
    Normal = mat3(transpose(inverse(model))) * aNormal;
    
    gl_Position = projection * view * vec4(FragPos, 1.0);
    TexCoord = aTexCoord;
}