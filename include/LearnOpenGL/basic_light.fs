#version 330 core
out vec4 FragColor;

in vec3 Normal;  
in vec3 FragPos;  
in vec2 TexCoord;
  
uniform vec3 lightPos; 
uniform vec3 lightColor;
uniform vec3 objectColor;

uniform vec3 viewPos;

struct Material{
    //vec3 ambient;//材质向量定义了在环境光照下这个表面反射的是什么颜色
    //vec3 diffuse;//材质向量定义了在漫反射光照下表面的颜色。漫反射颜色（和环境光照一样）也被设置为我们期望的物体颜色。
    //vec3 specular;//材质向量设置的是表面上镜面高光的颜色（或者甚至可能反映一个特定表面的颜色）。
    float shininess;//反光度,影响镜面高光的散射/半径。
    sampler2D diffuse;   // 漫反射贴图（同时也当作环境光颜色）
    sampler2D specular;
};

uniform Material material;

struct Light {
    vec3 position;
    vec3 direction;//定向光

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;

    float constant;//常数
    float linear;//一次项
    float quadratic;//二次项
    float cutOff;//切光角,给手电筒用的角度
    float outerCutOff;//外环，让边缘平滑过渡
};

uniform Light light;
uniform float texScale;

void main()
{
    vec3 lightDir = normalize(light.position - FragPos);
    vec2 uv = TexCoord * texScale;

    vec3 texColor  = vec3(texture(material.diffuse,  uv));
    vec3 specColor = vec3(texture(material.specular, uv));

    vec3 ambient = light.ambient * texColor;

    //设置手电筒（聚光）外的不可见度
    float theta = dot(lightDir,normalize(-light.direction));
    float epsilon = light.cutOff - light.outerCutOff;
    float intensity = clamp((theta - light.outerCutOff) / epsilon, 0.0, 1.0);

    // ambient环境光
    //float ambientStrength = 0.1;
    //float specularStrength = 0.5;//镜面强度
    //vec3 ambient = lightColor* 0.1 * material.ambient;
    //vec3 ambient  = light.ambient * material.ambient;
    //vec3 ambient = light.ambient * vec3(texture(material.diffuse, TexCoord));
    
    
  	
    // diffuse 漫反射
    vec3 norm = normalize(Normal);//法向量
    //vec3 lightDir = normalize(lightPos - FragPos);
    //vec3 lightDir = normalize(-light.direction);
    
    float diff = max(dot(norm, lightDir), 0.0);
    //vec3 diffuse = diff * lightColor;
    //vec3 diffuse = lightColor*(diff*material.diffuse);
    //vec3 diffuse  = light.diffuse * (diff * material.diffuse);
    //vec3 diffuse  = light.diffuse * diff *vec3(texture(material.diffuse,TexCoord));
    vec3 diffuse = light.diffuse * diff * texColor * intensity;

    //镜面反射
    vec3 viewDir = normalize(viewPos-FragPos);
    vec3 reflectDir = reflect(-lightDir,norm);//反射      
    //float spec = pow(max(dot(viewDir,reflectDir),0.0),32);//反射强度
    float spec = pow(max(dot(viewDir,reflectDir),0.0),material.shininess);
    //vec3 specular = lightColor * (spec * material.specular);//镜面反射颜色
    //vec3 specular = light.specular * (spec * material.specular);
    //vec3 specular = light.specular * spec * vec3(texture(material.specular, TexCoord));
     vec3 specular = light.specular * spec * specColor * intensity;


    float dist = length(light.position - FragPos);
    float attenuation = 1.0 / (light.constant + light.linear * dist + light.quadratic * dist * dist);//光照衰减
    ambient  *= attenuation; 
    diffuse  *= attenuation;
    specular *= attenuation;

    //vec3 result = (ambient + diffuse + specular) * objectColor;
    vec3 result = (ambient + diffuse + specular);
    FragColor = vec4(result, 1.0);

    //vec3 result = (ambient + diffuse + specular) * objectColor;
    //vec3 result = (ambient + diffuse + specular);
    //FragColor = vec4(result, 1.0);
} 