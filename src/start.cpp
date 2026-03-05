#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <math.h>
#include <glm/glm.hpp>
#include <glm/vec3.hpp>
#include <vector>

using namespace std;


vector<glm::vec3> circleVertices;

string readFile(const char *path)
{
    ifstream file(path);
    if (!file.is_open())
    {
        cerr << "The file at " << "\'"<< path <<"\'" << " didn't open.";
    }
    stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

void drawCircle(float radius){
    
    int vertexCount = 36;
    int triangleCount = vertexCount - 2; 
    float theta = 2 * M_PI / vertexCount;

    vector<glm::vec3> temp;
    for (int i = 0; i < vertexCount; i++){
        float x = radius * cos(i * theta);
        float y = radius * sin(i * theta);
        float z = 0.0f;
        temp.push_back(glm::vec3(x, y, z));
    }

    for(int i = 0; i < triangleCount; i++){
        circleVertices.push_back(temp[0]);
        circleVertices.push_back(temp[i + 1]);
        circleVertices.push_back(temp[i + 2]);
    }
   
    
}

int main()
{

    if (!glfwInit())
    {
        cerr << "Failed to initialize glfw";
        exit(EXIT_FAILURE);
    }

    int width = 800;
    int height = 600;

    GLFWwindow *window = glfwCreateWindow(width, height, "Opengl window", NULL, NULL);
    if (!window)
    {
        cerr << "Failed to create window";
        glfwTerminate();
        exit(EXIT_FAILURE);
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        cerr << "Failed to initialize glad";
        exit(EXIT_FAILURE);
    }

    glViewport(0, 0, width, height);

    drawCircle(0.5);
    char errInfo[512];
    unsigned int vao, vbo, vertexShader, fragmentShader, shaderProgram;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, circleVertices.size() * sizeof(glm::vec3), &circleVertices[0], GL_STATIC_DRAW);

    string vertexShaderSourceString = readFile("src/shaders/vertex.glsl");
    const char *vertexShaderSource = vertexShaderSourceString.c_str();


    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    int compileVertexShaderSuccess;
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &compileVertexShaderSuccess);
    if (!compileVertexShaderSuccess)
    {
        glGetShaderInfoLog(vertexShader, 512, NULL, errInfo);
        cerr << "Oops vertex shader compiling fucked up! L0L " << errInfo << "\n";
    }

    string fragmentShaderSourceString = readFile("src/shaders/fragment.glsl");
    const char *fragmentShaderSource = fragmentShaderSourceString.c_str();


    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    int compileFragmentShaderSuccess;
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &compileFragmentShaderSuccess);
    if (!compileFragmentShaderSuccess)
    {
        glGetShaderInfoLog(fragmentShader, 512, NULL, errInfo);
        cerr << "Oops fragment shader compilation fucked up!! L0L " << errInfo << "\n";
    }

    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    int linkProgramSuccess;
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &linkProgramSuccess);
    if (linkProgramSuccess != GL_TRUE)
    {
        glGetProgramInfoLog(shaderProgram, 512, NULL, errInfo);
        cerr << "Oops! Linking program to shaders failed. Tough Luck. " << errInfo;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), NULL);
    glEnableVertexAttribArray(0);

    while (!glfwWindowShouldClose(window))
    {
        glClear(GL_COLOR_BUFFER_BIT);
        glUseProgram(shaderProgram);
        glBindVertexArray(vao);
        glDrawArrays(GL_TRIANGLE_FAN, 0, circleVertices.size());
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glfwTerminate();
    return 0;
}
