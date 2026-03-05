#ifndef MESH_H
#define MESH_H

#include <glad/glad.h>
#include <glm/vec3.hpp>
#include <vector>

struct MESH{
    unsigned int VAO, VBO;
    std::vector<glm::vec3> vertices;

  MESH(std::vector<glm::vec3> verts): vertices(verts){
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    
    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size()*sizeof(glm::vec3), vertices.data(), GL_STATIC_DRAW);


    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 2*sizeof(glm::vec3), (void*)0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 2*sizeof(glm::vec3), (void*) sizeof(glm::vec3));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
  }

  unsigned int *vaoPtr(){
    return &VAO;
  }

  void use(){
    glBindVertexArray(VAO);
  }
};

#endif
