#ifndef PRIMITIVES_H
#define PRIMITIVES_H

#include <vector>
#include <glm/glm.hpp>
#include <glm/vec3.hpp>
#include <math.h>
#include <glad/glad.h>

#include "shader.h"
#include "mesh.h"

typedef std::vector<glm::vec3> VERTICES;

struct CIRCLE{
    float cx, cy, radius;
    float r, g, b;
    VERTICES vertices;

    SHADER shader;
    MESH mesh;

    VERTICES buildVertices(float cx, float cy, float radius, float r, float g, float b){

      float cz = 0.0f;

      vertices.emplace_back(glm::vec3(cx, cy, cz));
    vertices.emplace_back(glm::vec3(r, g, b));

      int nSides = 64;
      float theta = 2.0f * M_PI / ((float)nSides);

      for(int i = 0; i <= nSides; i++){
        float x = cx + (radius * cosf(i*theta));
        float y = cy + (radius * sinf(i*theta));
        
        vertices.emplace_back(glm::vec3(x, y, cz));
        vertices.emplace_back(glm::vec3(r, g, b));
      }
      return vertices;
    }

    CIRCLE(int centerX, int centerY, int RADIUS, int R, int G, int B): 
    cx(centerX), 
    cy(centerY), 
    radius(RADIUS), 
    r(R), 
    g(G), 
    b(B), 
    shader("src/shaders/vertex.glsl", "src/shaders/fragment.glsl"),
    mesh(buildVertices(centerX/100.0f, centerY/100.0f, radius/100.0f, R/255.0f, G/255.0f, B/255.0f)){}


  void draw(){
    shader.use();
    mesh.use();
    glDrawArrays(GL_TRIANGLE_FAN, 0, vertices.size()/2);
  }
};
#endif
