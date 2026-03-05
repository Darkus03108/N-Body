#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <math.h>
#include <glm/glm.hpp>
#include <glm/vec3.hpp>
#include "primitives.h"

#define W_WIDTH 800
#define W_HEIGHT 800

float deltaTime = 0.0f;
float lastFrame = 0.0f;

constexpr double pow10(int exp) {
    float result = 1.0;
    if (exp >= 0)
        for (int i = 0; i < exp; ++i) result *= 10.0;
    else
        for (int i = 0; i > exp; --i) result /= 10.0;
    return result;
}

constexpr double sci_expr(float n, int exp){
  return n * pow10(exp);
}

constexpr double G = sci_expr(6.672, 11);

GLFWwindow *initializeGLFW();
void framebuffer_size_callback(GLFWwindow*, int, int);

struct Vector2i{
  int x, y;
};

struct Vector2f{
  float x, y;
};

struct colorRGB{
  int r, g, b;
};

struct PARTICLE{
  int posX, posY;
  int mass, radius;
  int r, g, b;
  float velX, velY;

  CIRCLE circle;
  
  CIRCLE buildCircle(int x, int y, int radius, int r, int g, int b){
    return CIRCLE(x, y, radius, r, g, b);
  }

  PARTICLE(Vector2i position, Vector2f velocity, colorRGB color, int mass, int radius):posX(position.x), posY(position.y), mass(mass), radius(radius), r(color.r), g(color.g), b(color.b), velX(velocity.x), velY(velocity.y), circle(buildCircle(position.x, position.y, radius, color.r, color.g, color.b)){}

  void updatePosition(Vector2i *position, Vector2f velocity){


  }
  void draw(){
    circle.draw();
  }

};

int main(){

    GLFWwindow *window = initializeGLFW();
  
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    
    Vector2f rest = {0, 0};
    colorRGB white = {0xff, 0xff, 0xff};
    colorRGB red = {0xff, 0, 0};
    colorRGB green = {0, 0xff, 0};
    colorRGB blue = {0, 0, 0xff};

    PARTICLE a = {Vector2i{-50, 50}, rest, white, 50, 10};
    PARTICLE b = {Vector2i{50, 50}, rest, red, 10, 5};

    while(!glfwWindowShouldClose(window)){
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        
        a.draw();
        b.draw();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glfwTerminate();
    return 0;
}

GLFWwindow *initializeGLFW(){
    if(!glfwInit()){
        std::cerr << "Failed to initialize glfw lol" << std::endl ;
        exit(EXIT_FAILURE);
    }

    GLFWwindow *window = glfwCreateWindow(W_WIDTH, W_HEIGHT, "YAYYY IT Ran!", NULL, NULL);
    if(!window){
        std::cerr << "Failed to create window lol"<< std::endl;
        glfwTerminate();
        exit(EXIT_FAILURE);

    }

    glfwMakeContextCurrent(window);

    if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
        std::cerr << "Failed to initialize glad"<< std::endl;
        exit(EXIT_FAILURE);
    }

    return window;
}

void framebuffer_size_callback(GLFWwindow *window, int width, int height){
  glViewport(0,0,width, height);
}
