#define STB_IMAGE_IMPLEMENTATION
using namespace std;
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <LearnOpenGL/shader_s.h>
#include <stb_image.h>


#include <direct.h>
#define NOMINMAX
#include <windows.h>

bool firstMouse = true;
float yaw = -90.0f;	//左右转头， 因为 yaw 为 0.0 时方向向量指向右侧，所以我们初始时稍微向左旋转。
float pitch = 0.0f;//抬头低头
float lastX = 800.0f / 2.0;
float lastY = 600.0 / 2.0;
float fov = 45.0f;//缩放视野

float deltaTime = 0.0f;	// time between current frame and last frame
float lastFrame = 0.0f;

glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
glm::vec3 worldUp(0.0f, 1.0f, 0.0f);

unsigned int loadTexture(const char* path)
{
	unsigned int id;
	glGenTextures(1, &id);
	int w, h, ch;
	unsigned char* data = stbi_load(path, &w, &h, &ch, 0);
	if (data)
	{
		GLenum format = (ch == 1) ? GL_RED : (ch == 3) ? GL_RGB : GL_RGBA;
		glBindTexture(GL_TEXTURE_2D, id);
		glTexImage2D(GL_TEXTURE_2D, 0, format, w, h, 0, format, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	}
	else std::cout << "Failed to load texture: " << path << std::endl;
	stbi_image_free(data);
	return id;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) //自定义的窗口大小回调函数
{
	glViewport(0, 0, width, height);
}

void processInput(GLFWwindow* window, glm::vec3& cameraPos)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
	{
		glfwSetWindowShouldClose(window, true);
	}

	float cameraSpeed = 7.5f * deltaTime;

	// 摄像机右方向
	glm::vec3 cameraRight =
		glm::normalize(glm::cross(cameraFront, worldUp));

	// 用于计算移动方向
	glm::vec3 moveDirection(0.0f);

	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
		moveDirection += cameraFront;

	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
		moveDirection -= cameraFront;

	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
		moveDirection -= cameraRight;

	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
		moveDirection += cameraRight;

	// 空格向上，左Ctrl向下
	if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
		moveDirection += worldUp;

	if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
		moveDirection -= worldUp;

	// 防止斜向移动速度变快
	if (glm::length(moveDirection) > 0.0f)
	{
		moveDirection = glm::normalize(moveDirection);
		cameraPos += moveDirection * cameraSpeed;
	}
}


void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
	if (firstMouse)
	{
		lastX = xpos;
		lastY = ypos;
		firstMouse = false;
	}

	float xoffset = xpos - lastX;
	float yoffset = lastY - ypos;

	lastX = xpos;
	lastY = ypos;

	float sensitivity = 0.05f;

	xoffset *= sensitivity;
	yoffset *= sensitivity;

	yaw += xoffset;
	pitch += yoffset;

	// 限制上下旋转角度
	pitch = glm::clamp(pitch, -89.0f, 89.0f);

	// 根据 yaw 和 pitch 重新计算 Front
	glm::vec3 front;

	front.x = cos(glm::radians(yaw)) *
		cos(glm::radians(pitch));

	front.y = sin(glm::radians(pitch));

	front.z = sin(glm::radians(yaw)) *
		cos(glm::radians(pitch));

	cameraFront = glm::normalize(front);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
	fov -= (float)yoffset;

	fov = glm::clamp(fov, 1.0f, 45.0f);
}



const char* vertexShaderSource = "#version 330 core\n"//将顶点着色器源码写入字符串
"layout (location = 0) in vec3 aPos;\n"
"layout (location = 1) in vec3 aColor;\n"
"out vec3 ourColor;\n"
"void main()\n"
"{\n"
"   gl_Position = vec4(aPos, 1.0);\n"
"   ourColor = aColor;\n"
"}\0";

const char* fragmentShaderSource = "#version 330 core\n"
"out vec4 FragColor;\n"
"in vec3 ourColor;\n"
//"in vec4 vertexColor;\n"
//"uniform vec4 ourColor;\n"
"void main()\n"
"{\n"
"   FragColor = vec4(ourColor, 1.0);\n"
"}\n\0";

const char* fragmentShaderSource2 = "#version 330 core\n"
"out vec4 FragColor;\n"
"void main()\n"
"{\n"
"   FragColor = vec4(0.2f, 0.5f, 1.0f, 1.0f);\n"   // 蓝色
"}\n\0";

int main() {

	SetConsoleOutputCP(CP_UTF8);
	/*-----------------------------------------------------------------------------------------------------------*/
	glfwInit();//初始化GLFW
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);//定义使用OpenGL版本为3.3 主版本号
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);//定义使用OpenGL版本为3.3 次版本号
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);//定义使用核心模式
	/*-----------------------------------------------------------------------------------------------------------*/
	GLFWwindow* window = glfwCreateWindow(800, 600, "LearnOpenGL", NULL, NULL);//用glfw（图形库）创建一个窗口对象
	if (window == NULL)
	{
		std::cout << "Failed to create GLFW window" << endl;
		glfwTerminate();//终止GLFW
		return -1;
	}
	glfwMakeContextCurrent(window);//将窗口的上下文设置为当前线程的主上下文
	/*-----------------------------------------------------------------------------------------------------------*/
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) //初始化GLAD，用于管理OpenGL的函数指针，用GLAD加载系统相关的OpenGL函数地址
	{
		std::cout << "Failed to initialize GLAD" << endl;
		return -1;
	}
	/*-----------------------------------------------------------------------------------------------------------*/
	glViewport(0, 0, 800, 600);//设置视口大小，视口是OpenGL渲染的区域，前两个参数是视口左下角的坐标，后两个参数是视口的宽度，
	//视口的大小应该与窗口的大小一致，这样渲染的图像才不会被拉伸或压缩，视口和窗口不是同的概念，视口是OpenGL渲染的区域，而窗口是操作系统提供的一个可视化界面，窗口可以包含多个视口
	char buffer[256];
	_getcwd(buffer, sizeof(buffer));
	std::cout << "当前工作目录: " << buffer << std::endl;

	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);//注册窗口大小回调函数
	Shader ourShader("include/LearnOpenGL/shader.vs", "include/LearnOpenGL/shader.fs");

	/*在学习此节之前，建议将这三个单词先记下来：

	顶点数组对象：Vertex Array Object，VAO
	顶点缓冲对象：Vertex Buffer Object，VBO
	元素缓冲对象：Element Buffer Object，EBO 或 索引缓冲对象 Index Buffer Object，IBO*/

	float vertices[] = {
		// positions          // normals           // texture coords
	-0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 0.0f,
	 0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 0.0f,
	 0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 1.0f,
	 0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 1.0f,
	-0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 1.0f,
	-0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 0.0f,

	-0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   0.0f, 0.0f,
	 0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   1.0f, 0.0f,
	 0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   1.0f, 1.0f,
	 0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   1.0f, 1.0f,
	-0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   0.0f, 1.0f,
	-0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   0.0f, 0.0f,

	-0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
	-0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
	-0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
	-0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
	-0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
	-0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 0.0f,

	 0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
	 0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
	 0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
	 0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f,

	-0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 1.0f,
	 0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
	 0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
	-0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 0.0f,
	-0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 1.0f,

	-0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 1.0f,
	 0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 1.0f,
	 0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 0.0f,
	 0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 0.0f,
	-0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 0.0f,
	-0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 1.0f

	/*// 位置              // 颜色               //纹理坐标
		 0.5f,  0.5f, 0.0f,    1.0f, 0.0f, 0.0f,	1.0f,1.0f,	// 右上
		 0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,		1.0f,0.0f,	// 右下
		 -0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f, // 左下
		 -0.5f,  0.5f, 0.0f,   1.0f, 1.0f, 0.0f,   0.0f, 1.0f  // 左上 */
	};

	float vertices2[] = {
		 0.5f, -0.5f, 0.0f,  // 顶点1：右下角
		 0.5f,  0.5f, 0.0f,  // 顶点2：右上角
		-0.5f,  0.5f, 0.0f   // 顶点3：左上角
	};

	unsigned int indices[] =
	{
		0, 1, 3, // first triangle
		1, 2, 3  // second triangle
	};

	float texCooders[] = {
		0.0f,0.0f,
		1.0f,0.0f,
		0.5f,1.0f
	};

	/*unsigned int EBO;//元素缓冲对象
	unsigned int VAO;//顶点数组对象
	unsigned int VBO;//顶点缓冲对象
	unsigned int VBO2;//顶点缓冲对象2
	unsigned int VAO2;//顶点数组对象2

	glGenVertexArrays(1, &VAO);//生产一个顶点数组对象；
	glGenVertexArrays(1, &VAO2);//生产一个顶点数组对象2
	glGenBuffers(1, &EBO);//生成一个元素缓冲对象
	glGenBuffers(1, &VBO);//生成一个顶点缓冲对象

	glBindVertexArray(VAO);//绑定顶点数组对象，绑定之后，后续的顶点属性配置和缓冲区对象的绑定都会储存在这个VAO中
	glBindBuffer(GL_ARRAY_BUFFER, VBO);//绑定顶点缓冲对象,gl_array_buffer是顶点缓冲对象的缓冲类型，VBO是顶点缓冲对象的ID
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);//把顶点数据复制到缓冲的内存中，GL_STATIC_DRAW是一个使用模式，表示数据不会或几乎不会改变
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);//绑定元素缓冲对象，gl_element_array_buffer是元素缓冲对象的缓冲类型，EBO是元素缓冲对象的ID
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);//把索引数据复制到缓冲的内存中，GL_STATIC_DRAW是一个使用模式，表示数据不会或几乎不会改变
	//第一个是layout(location =0),第二个是vector3顶点属性大小，第三个是数据类型，第四个是是否标准化
	//第五个是步长，由3个float组成，第六个是偏移量
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);//解析顶点数据，设置顶点属性指针
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));//解析顶点数据，设置顶点属性指针
	glEnableVertexAttribArray(1);

	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);

	glGenBuffers(1, &VBO2);//生成一个顶点缓冲对象2
	glBindVertexArray(VAO2);//绑定顶点数组对象2
	glBindBuffer(GL_ARRAY_BUFFER, VBO2);//绑定顶点缓冲对象2
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices2), vertices2, GL_STATIC_DRAW);//把顶点数据复制到缓冲的内存中，GL_STATIC_DRAW是一个使用模式，表示数据不会或几乎不会改变
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);//解析顶点数据，设置顶点属性指针
	glEnableVertexAttribArray(0);


	unsigned int vertexShader;//顶点着色器对象
	vertexShader = glCreateShader(GL_VERTEX_SHADER);//创建一个顶点着色器对象
	glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);//把顶点着色器源码附加到着色器对象上
	glCompileShader(vertexShader);//编译顶点着色器

	//检测glCompileShader是否编译成功
	int success;
	char infoLog[512];
	glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);

	if (!success)
	{
		glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
	}

	unsigned int fragmentShader;//创建一个片段着色器对象
	fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);//向OpenGL申请一个着色器对象
	glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);//把源码附加到着色器对象上
	glCompileShader(fragmentShader);//编译着色器对象

	unsigned int fragmentShader2;//创建一个片段着色器对象2
	fragmentShader2 = glCreateShader(GL_FRAGMENT_SHADER);//向OpenGL申请一个着色器对象
	glShaderSource(fragmentShader2, 1, &fragmentShaderSource2, NULL);
	glCompileShader(fragmentShader2);//编译着色器对象


	unsigned int shaderProgram;//创建着色器程序
	shaderProgram = glCreateProgram();
	glAttachShader(shaderProgram, vertexShader);//附加着色器对象
	glAttachShader(shaderProgram, fragmentShader);//附加着色器对象
	glLinkProgram(shaderProgram);//连接着色器对象

	unsigned int shaderProgram2;//创建着色器程序2
	shaderProgram2 = glCreateProgram();
	glAttachShader(shaderProgram2, vertexShader);//附加着色器对象
	glAttachShader(shaderProgram2, fragmentShader2);//附加着色器对象
	glLinkProgram(shaderProgram2);//连接着色器对象

	//检测链接着色器程序是否编译成功
	glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
	if (!success)
	{
		glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::PROGRAM::COMPILATION_FAILED\n" << infoLog << std::endl;
	}


	//启用顶点属性
	/*
	//0. 复制顶点数组到缓冲中供OpenGL使用
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
	// 1. 设置顶点属性指针
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	// 2. 当我们渲染一个物体时要使用着色器程序
	glUseProgram(shaderProgram);
	//3.绘制物体
	//someOpenGLFunctionThatDrawsOurTriangle();


	//glUseProgram(shaderProgram);//调用着色器程序
	glDeleteShader(vertexShader);//连接完成以后不需要之前的着色器
	glDeleteShader(fragmentShader);
	glDeleteShader(fragmentShader2);

	//glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);//绑定元素缓冲对象
	//glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);//绘制图形，使用索引缓冲对象绘制两个三角形组成的矩形

	int nrAttributes;
	glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &nrAttributes);//获取最大顶点属性数量
	std::cout << "最大顶点属性数量: " << nrAttributes << endl;
	*/

	/*---------------------------------------------------------------------------------*/

	int wide, height, nrChannels;//长、宽、颜色通道的个数；
	stbi_set_flip_vertically_on_load(true);//反转图片
	unsigned char* data = stbi_load("include/container.jpg", &wide, &height, &nrChannels, 0);//长宽通过图片本身的数据反馈
	unsigned int texture1;
	unsigned int texture2;

	glGenTextures(1, &texture1);//生成纹理1
	//glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, texture1);//绑定纹理目标
	if (data)
	{
		//第一个参数为当前纹理目标，第二个为纹理级别，第三个为纹理储存格式，第七第八为原图格式和数据类型，最后为图像
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, wide, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else
	{
		std::cout << "Failed to load texture" << std::endl;
	}


	//纹理过滤方式
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	//float borderColor[] = { 1.0f ,1.0f,0.0f,1.0f };
	//glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);
	//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	data = stbi_load("include/awesomeface.png", &wide, &height, &nrChannels, 0);
	glGenTextures(1, &texture2);//生成纹理2
	//glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, texture2);
	if (data)
	{
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, wide, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else
	{
		std::cout << "Failed to load texture" << std::endl;
	}
	ourShader.use();
	ourShader.setInt("texture1", 0);
	ourShader.setInt("texture2", 1);

	stbi_image_free(data);

	/*局部空间 --模型矩阵--> 世界空间 --观察矩阵--> 观察空间
		--投影矩阵--> 裁剪空间 --透视除法/视口变换--> 屏幕空间*/

	glm::mat4 view = glm::mat4(1.0f);;//创建观察矩阵
	view = glm::translate(view, glm::vec3(0, 0, -3.0f));
	glm::mat4 projection = glm::mat4(1.0f);;//创建投影矩阵
	projection = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);//垂直的视野张角，高宽比避免画面被拉伸

	glm::vec3 cubePositions[] = {
  glm::vec3(0.0f,  0.0f,  0.0f),
  glm::vec3(2.0f,  5.0f, -15.0f),
  glm::vec3(-1.5f, -2.2f, -2.5f),
  glm::vec3(-3.8f, -2.0f, -12.3f),
  glm::vec3(2.4f, -0.4f, -3.5f),
  glm::vec3(-1.7f,  3.0f, -7.5f),
  glm::vec3(1.3f, -2.0f, -2.5f),
  glm::vec3(1.5f,  2.0f, -2.5f),
  glm::vec3(1.5f,  0.2f, -1.5f),
  glm::vec3(-1.3f,  1.0f, -1.5f)
	};

	glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 3.0f);

	glm::vec3 cameraTarget = glm::vec3(0.0f, 0.0f, 0.0f);

	glm::vec3 cameraDirection = glm::normalize(cameraPos - cameraTarget);

	glm::vec3 up = glm::vec3(0, 1, 0);//取一个Y轴来和摄像机朝向的Z轴做平面夹角获得X轴
	glm::vec3 cameraRight = glm::normalize(glm::cross(up, cameraDirection));//取得右轴，normalize固定长度，取方向不需要长度
	glm::vec3 cameraUP = glm::cross(cameraDirection, cameraRight);//通过叉积X轴和Z轴垂直的取Y轴


	// 注册鼠标移动回调
	glfwSetCursorPosCallback(window, mouse_callback);

	// 注册鼠标滚轮回调
	glfwSetScrollCallback(window, scroll_callback);


	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);//捕捉鼠标并隐藏


	/*-------------------------------光照-------------------------------------------------------*/
	glm::vec3 coral(1.0f, 0.5f, 0.31f);//定义一个珊瑚红颜色
	glm::vec3 lightColor(1.0f, 1.0f, 1.0f);//光照颜色
	glm::vec3 toyColor(1.0f, 0.5f, 0.31f);//反射颜色
	glm::vec3 result = lightColor * toyColor;//反射结果

	Shader lightingShader("include/LearnOpenGL/basic_light.vs", "include/LearnOpenGL/basic_light.fs");
	Shader lightCubeShader("include/LearnOpenGL/light_cube.vs", "include/LearnOpenGL/light_cube.fs");

	unsigned int VBO, cubeVAO;
	glGenVertexArrays(1, &cubeVAO);
	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
	glBindVertexArray(cubeVAO);
	// position attribute
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	// normal attribute
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);
	//材质坐标
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);


	// second, configure the light's VAO (VBO stays the same; the vertices are the same for the light object which is also a 3D cube)
	unsigned int lightCubeVAO;
	glGenVertexArrays(1, &lightCubeVAO);
	glBindVertexArray(lightCubeVAO);
	// we only need to bind to the VBO (to link it with glVertexAttribPointer), no need to fill it; the VBO's data already contains all we need (it's already bound, but we do it again for educational purposes)
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glm::vec3 lightPos(1.2f, 1.0f, 1.0f);



	//int wide, height, nrChannels;//长、宽、颜色通道的个数；
	//stbi_set_flip_vertically_on_load(true);//反转图片
	unsigned char* map = stbi_load("include/container2.png", &wide, &height, &nrChannels, 0);//长宽通过图片本身的数据反馈
	unsigned int diffuseMap;

	glGenTextures(1, &diffuseMap);//生成纹理
	//glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, diffuseMap);//绑定纹理目标
	if (map)
	{
		GLenum format = (nrChannels == 4) ? GL_RGBA : GL_RGB;
		glTexImage2D(GL_TEXTURE_2D, 0, format, wide, height, 0, format, GL_UNSIGNED_BYTE, map);
		glGenerateMipmap(GL_TEXTURE_2D);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	}
	else
	{
		std::cout << "Failed to load texture" << std::endl;
	}
	stbi_image_free(map);



	unsigned char* specular = stbi_load("include/container2_specular.png", &wide, &height, &nrChannels, 0);//长宽通过图片本身的数据反馈
	unsigned int specularMap;
	glGenTextures(1, &specularMap);//生成纹理
	//glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, specularMap);//绑定纹理目标
	if (specular)
	{
		GLenum format = (nrChannels == 4) ? GL_RGBA : GL_RGB;
		glTexImage2D(GL_TEXTURE_2D, 0, format, wide, height, 0, format, GL_UNSIGNED_BYTE, specular);
		glGenerateMipmap(GL_TEXTURE_2D);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	}
	else
	{
		std::cout << "Failed to load texture" << std::endl;
	}
	stbi_image_free(specular);

	unsigned int floorDiffuse = loadTexture("include/floor_checker.png");
	unsigned int floorSpecular = loadTexture("include/black.png");


	/*---------------------------------循环渲染----------------------------------------------------------*/
	glEnable(GL_DEPTH_TEST);//开启Z-buffer缓冲；自动进行深度测试舍弃不必要的像素
	while (!glfwWindowShouldClose(window))//循环渲染
	{
		float currentFrame = glfwGetTime();
		deltaTime = currentFrame - lastFrame;
		lastFrame = currentFrame;




		processInput(window, cameraPos);//处理输入
		// 1. 先清屏（颜色 + 深度）
		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// 2. 每帧更新 view / projection
		view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
		projection = glm::perspective(glm::radians(fov), 800.0f / 600.0f, 0.1f, 100.0f);
		lightingShader.use();
		//lightingShader.setVec3("light.direction", -0.2f, -1.0f, -0.3f);	//改成太阳光（平行光）
		lightingShader.setFloat("light.constant", 1.0f);//设置光线远了以后光照变弱
		//lightingShader.setVec3("light.position", lightPos);
		lightingShader.setVec3("light.position", cameraPos);//手电筒
		lightingShader.setVec3("light.direction", cameraFront);//手电筒
		lightingShader.setFloat("light.cutOff", glm::cos(glm::radians(12.5f)));//这是聚光灯（Spotlight）的参数，设置的是聚光灯的照射范围边界。
		lightingShader.setFloat("light.outerCutOff", glm::cos(glm::radians(17.5f)));//外环平滑过渡角度

		lightingShader.setFloat("light.linear", 0.09f);
		lightingShader.setFloat("light.quadratic", 0.032f);
		lightingShader.setInt("material.diffuse", 0);
		lightingShader.setInt("material.specular", 1);
		lightingShader.setVec3("lightPos", lightPos);
		lightingShader.setVec3("objectColor", toyColor);
		lightingShader.setVec3("lightColor", lightColor);
		lightingShader.setVec3("viewPos", cameraPos);
		lightingShader.setMat4("projection", projection);
		lightingShader.setMat4("view", view);
		lightingShader.setFloat("texScale", 1.0f);
		//lightingShader.setVec3("material.ambient", 1.0f, 0.5f, 0.31f);
		//lightingShader.setVec3("material.diffuse", 1.0f, 0.5f, 0.31f);//环境光和漫反射被纹理替换
		//lightingShader.setVec3("material.specular", 0.5f, 0.5f, 0.5f);//被纹理替换
		lightingShader.setFloat("material.shininess", 32.0f);
		//lightingShader.setVec3("light.ambient", 0.2f, 0.2f, 0.2f);
		//lightingShader.setVec3("light.diffuse", 0.5f, 0.5f, 0.5f); // 将光照调暗了一些以搭配场景
		lightingShader.setVec3("light.specular", 1.0f, 1.0f, 1.0f);
		glm::mat4 model = glm::mat4(1.0f);//创建模型矩阵
		//model = glm::rotate(model, (float)glfwGetTime(), glm::vec3(0.5f, 1.0f, 0.0f));
		lightingShader.setMat4("model", model);

		lightingShader.setVec3("light.ambient",
			glm::vec3(0.03f, 0.03f, 0.03f));

		lightingShader.setVec3("light.diffuse",
			glm::vec3(0.8f, 0.8f, 0.8f));

		lightingShader.setVec3("light.specular",
			glm::vec3(1.0f, 1.0f, 1.0f));

		

		//glm::vec3 lightColor;//随时间改变反射光
		//lightColor.x = sin(glfwGetTime() * 2.0f);
		//lightColor.y = sin(glfwGetTime() * 0.7f);
		//lightColor.z = sin(glfwGetTime() * 1.3f);

		glm::vec3 diffuseColor = lightColor * glm::vec3(0.7f); // 降低影响
		glm::vec3 ambientColor = diffuseColor * glm::vec3(0.4f); // 很低的影响

		lightingShader.setVec3("light.ambient", ambientColor);
		lightingShader.setVec3("light.diffuse", diffuseColor);


		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, diffuseMap);//先绑定材质再画图

		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, specularMap);

		glBindVertexArray(cubeVAO);
		//glDrawArrays(GL_TRIANGLES, 0, 36);

		for (unsigned int i = 0; i < 10; i++)
		{
			glm::mat4 model = glm::mat4(1.0f);
			model = glm::translate(model, cubePositions[i]);
			float angle = 20.0f * i;
			model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
			lightingShader.setMat4("model", model);

			glDrawArrays(GL_TRIANGLES, 0, 36);
		}

		glm::mat4 groundModel = glm::mat4(1.0f);
		lightingShader.setFloat("texScale", 15.0f);
		groundModel = glm::translate(groundModel, glm::vec3(0.0f, -3.0f, -5.0f));
		groundModel = glm::scale(groundModel, glm::vec3(30.0f, 0.4f, 30.0f));
		lightingShader.setMat4("model", groundModel);
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, floorDiffuse);
		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, floorSpecular);
		glDrawArrays(GL_TRIANGLES, 0, 36);

		//改成太阳光之后不需要灯泡也行
		//lightPos.x = 1.0f + sin(glfwGetTime()) * 2.0f;
		//lightPos.y = sin(glfwGetTime() / 2.0f) * 1.0f;
		lightCubeShader.use();
		float t = (float)glfwGetTime();
		lightPos = glm::vec3(sin(t) * 5.0f, 1.5f + sin(t * 0.5f), cos(t) * 5.0f - 5.0f);
		lightCubeShader.setMat4("projection", projection);
		lightCubeShader.setMat4("view", view);
		model = glm::mat4(1.0f);
		model = glm::translate(model, lightPos);
		model = glm::scale(model, glm::vec3(0.2f)); // a smaller cube
		lightCubeShader.setMat4("model", model);
		glBindVertexArray(lightCubeVAO);
		glDrawArrays(GL_TRIANGLES, 0, 36);



		//更新观察矩阵
		/*view = glm::lookAt(
			cameraPos,
			cameraFront + cameraPos,
			cameraUp
		);

		//更新投影矩阵
		projection = glm::perspective(
			glm::radians(fov),
			800.0f / 600.0f,
			0.1f,
			100.0f
		);

		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);//设置清空屏幕所用的颜色，这是一个状态设置函数，设置了之后，后续的glClear函数都会使用这个颜色来清空屏幕
		glClear(GL_COLOR_BUFFER_BIT);//清空屏幕的颜色缓冲区，使用glClearColor设置的颜色来清空
		ourShader.use();
		glBindVertexArray(VAO);//调用配置
		*/

		//glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);//每次渲染前清除深度缓冲
		//glUseProgram(shaderProgram);//调用着色器程序
		//glm::mat4 model = glm::mat4(1.0f);//创建模型矩阵
		//model = glm::rotate(model, glm::radians(-45.0f), glm::vec3(1.0f, 0.0f, 0.0f));//旋转弧度，绕X轴旋转
		//float timeValue = glfwGetTime();//获取时间
		//float greenValue = (sin(timeValue) / 2.0f) + 0.5f;//计算绿色值
		//int vertexColorLocation = glGetUniformLocation(shaderProgram, "ourColor");//获取uniform变量的位置
		//glUseProgram(shaderProgram);//使用着色器程序
		//第一个参数是uniform变量的位置，第二个参数是uniform变量的类型，第三个参数是uniform变量的值
		//float offset = 0.5f;
		//float timeValue = glfwGetTime();
		//float locationValue = (sin(timeValue) / 2.0f);
		//ourShader.setFloat("xoffset", locationValue);
		//float yoff = (cos(timeValue) / 2.0f);
		//ourShader.setFloat("yoffset", yoff);
		//ourShader.setFloat("time", timeValue);

		/*unsigned int modelLoc = glGetUniformLocation(ourShader.ID, "model");
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		unsigned int viewLoc = glGetUniformLocation(ourShader.ID, "view");
		glUniformMatrix4fv(viewLoc, 1, GL_FALSE, &view[0][0]);*/


		//ourShader.setMat4("view", view);
		//ourShader.setMat4("projection", projection);

		//glm::vec4 vec(1.0f, 0.0f, 0.0f, 1.0f);
		//平移
		//glm::mat4 trans = glm::mat4(1.0f);//0.9.9以上版本需要矩阵初始化
		//glm::mat4 trans; 古早版本可以不初始化
		//trans = glm::translate(trans, glm::vec3(1.0f, 1.0f, 0.0f));
		//vec = trans * vec;
		//trans = glm::rotate(trans, glm::radians(90.0f), glm::vec3(0.0, 0.0, 1.0f));
		/*trans = glm::scale(trans, glm::vec3(0.5, 0.5, 0.5));
		trans = glm::translate(trans, glm::vec3(1, -1.0f, 0.0f));
		trans = glm::rotate(trans, (float)glfwGetTime(), glm::vec3(1.0f, 0.0f, 0.0f));
		trans = glm::rotate(trans, (float)glfwGetTime(), glm::vec3(0.0f, 0.0f, 1.0f));

		unsigned int transformLoc = glGetUniformLocation(ourShader.ID, "transform");
		glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(trans));*/
		//model = glm::rotate(model, (float)glfwGetTime() * glm::radians(50.0f), glm::vec3(1.0f, 0.3f, 0.5f));
		//glDrawArrays(GL_TRIANGLES, 0, 36);
		//ourShader.setMat4("model", model);
		//glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

		/*-----------second box--------------*/
		/*trans = glm::mat4(1.0f);
		trans = glm::translate(trans, glm::vec3(-0.5f, 0.5f, 0.0f));
		float scaleAmount = static_cast<float>(sin(glfwGetTime()));
		trans = glm::scale(trans, glm::vec3(scaleAmount, scaleAmount, scaleAmount));
		transformLoc = glGetUniformLocation(ourShader.ID, "transform");
		glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(trans));*/

		/*float radius = 10.0f;
		float camX = sin(glfwGetTime()) * radius;
		float camZ = cos(glfwGetTime()) * radius;

		view = glm::lookAt(glm::vec3(camX, 0.0, camZ), glm::vec3(0.0, 0.0, 0.0), glm::vec3(0.0, 1.0, 0.0));*/


		/*for (unsigned int i = 0; i < 10; i++)
		{

			glm::mat4 model = glm::mat4(1.0f);
			model = glm::translate(model, cubePositions[i]);
			float angle = 20.0f * i;
			model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
			if (i == 0 || i % 3 == 0)
			{
				model = glm::rotate(model, (float)glfwGetTime() * glm::radians(50.0f), glm::vec3(1.0f, 0.3f, 0.5f));
			}
			ourShader.setMat4("model", model);

			glDrawArrays(GL_TRIANGLES, 0, 36);


		}

		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, texture1);//绑定纹理目标

		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, texture2);//绑定纹理目标
		//glBindTexture(GL_TEXTURE_2D, texture);*/

		//glDrawArrays(GL_TRIANGLES,0,3);//绘图
		//glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);//绘制图形，使用索引缓冲对象绘制两个三角形组成的矩形
		//glBindVertexArray(0);//解绑VAO

		//glUseProgram(shaderProgram2);//调用着色器程序2
		//glBindVertexArray(VAO2);//调用配置
		//glDrawArrays(GL_TRIANGLES, 0, 3);//绘图

		

		glfwSwapBuffers(window);//缓冲区交换，在渲染循环中，先绘制到后台缓冲区，然后交换到前台显示
		glfwPollEvents();//检查有没有触发什么事件（键盘输入、鼠标移动等）

	}

	glDeleteVertexArrays(1, &cubeVAO);
	glDeleteVertexArrays(1, &lightCubeVAO);
	glDeleteBuffers(1, &VBO);


	glfwTerminate();//终止GLFW
	return 0;
}