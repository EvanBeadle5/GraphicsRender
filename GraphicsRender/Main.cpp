#include "LibraryHooks.h"

float vertices[] = {
		-0.5f, -0.5f, 0.0f,
		0.5f, -0.5f, 0.0f,
		0.0f, 0.5f, 0.0f
};

const char* vertexShaderSource = "#version 330 core\n"
								"layout (location = 0) in vec3 aPos;"
								"\n void main()\n"
								" {\n"
								" gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
								" }\0";

const char* FragmentShaderSource = "#version 330 core\n"
									"out vec4 FragColor;\n"
									"void main()\n"
									"{\n"
										"FragColor = vec4(0.8f, 0.4f, 0.55f, 1.0f);\n"
									"}\0";

int success;
char infoLog[512];

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);
}

void ProcessInput(GLFWwindow* window)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
	{
		glfwSetWindowShouldClose(window, true);
	}
}

int main()
{
	if (!glfwInit())
	{
		std::cerr << "Failed to initialize GLFW\n";
		return -1;
	}
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(800, 600, "Test Window", nullptr, nullptr);
	if (!window)
	{
		std::cerr << "Failed to create OpenGL window";
		glfwTerminate();
		return -1;
	}

	glfwMakeContextCurrent(window);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cerr << "Failed to load GLAD";
		return -1;
	}

	//generate buffer object
	unsigned int VBO;
	glGenBuffers(1, &VBO);
	
	//bind VBO to Array Buffer
	glBindBuffer(GL_ARRAY_BUFFER, VBO);

	//copy defined vertex data into the new bound buffers memory
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);


	//Vertex shader
	unsigned int vertexShader;
	//create vertex shader object
	vertexShader = glCreateShader(GL_VERTEX_SHADER);
	//pass the shadersource code into the vertex shader. Arg1 = shader object to compile to. Arg2 = how many strings are being passed. Arg3 = the source. Arg4 = .
	glShaderSource(vertexShader, 1, &vertexShaderSource, nullptr);
	//compile shader AT RUNTIME
	glCompileShader(vertexShader);

	//check for success of compilation
	glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
		std::cout << "ERROR, VERTEX SHADER FAILED TO COMPILE\n LOG: " << infoLog << std::endl;
	}


	//Fragment Shader
	unsigned int FragmentShader;
	FragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(FragmentShader, 1, &FragmentShaderSource, nullptr);
	glCompileShader(FragmentShader);

	glGetShaderiv(FragmentShader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(FragmentShader, 512, NULL, infoLog);
		std::cout << "ERROR, FRAGMENT SHADER FAILED TO COMPILE\n LOG: " << infoLog << std::endl;
	}


	//shader program
	unsigned int ShaderProgram;
	ShaderProgram = glCreateProgram();
	glAttachShader(ShaderProgram, vertexShader);
	glAttachShader(ShaderProgram, FragmentShader);
	glLinkProgram(ShaderProgram);
	glGetProgramiv(ShaderProgram, GL_LINK_STATUS, &success);
	if (!success)
	{
		glGetProgramInfoLog(ShaderProgram, 512, NULL, infoLog);
		std::cout << "ERROR, SHADER PROGRAM FAILED TO COMPILE\n LOG: " << infoLog << std::endl;
	}

	//shader objects are linked, now able to delete them
	glDeleteShader(vertexShader);
	glDeleteShader(FragmentShader);
	

	//interpret vertex data
	//Arg1 = vertex attribute to configure (location = 0). Arg2 = vec3 so 3 values. Arg3 = data type. Arg4 = should the data be normalized (ours is already normalized)
	//Arg5 = stride: how far away each next set of data is.. if vec4 of type float would be 4 * sizeof(float)
	//arg6 = offset
		//glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	//enable by giving the vertex attribute location
		//glEnableVertexAttribArray(0);

	unsigned int VAO;
	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	


	//rendering loop
	while (!glfwWindowShouldClose(window))
	{
		ProcessInput(window);

		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		//activate program
		glUseProgram(ShaderProgram);
		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES, 0, 3);

		//swap front and back buffers and poll IO events
		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glfwTerminate();
	return 0;
}