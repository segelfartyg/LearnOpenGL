#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <math.h>
#include <iostream>
#include "shader.h"

// Callback function to handle window resizing
void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
    glViewport(0, 0, width, height);
}

// Process input (ESC to close)
void processInput(GLFWwindow *window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, 1);
}
// gcc -I. glad.c main.c -o test -lglfw -lGL -lwayland-client -lwayland-cursor -lwayland-egl -lm
int main(void)
{


    // Initialize GLFW
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Create window
    GLFWwindow *window = glfwCreateWindow(800, 600, "LearnOpenGL", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window\n" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    // Register resize callback
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // Initialize GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        printf("Failed to initialize GLAD\n");
        return -1;
    }

    // Set the viewport
    glViewport(0, 0, 800, 600);

    // FIRST CONFIGURATION
    float vertices[] = {
        -0.1f, -0.1f, 0.0f,
        0.1f, -0.1f, 0.0f,
        -0.0f, 0.1f, 0.0f};
    unsigned int VAO, VBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);

    // SECOND CONFIGURATION
    float vertices2[] = {
        -0.4f, -0.5f, 0.0f,
        -0.2f, -0.5f, 0.0f,
        -0.3f, -0.3f, 0.0f};
    unsigned int VAO2, VBO2;
    glGenVertexArrays(1, &VAO2);
    glGenBuffers(1, &VBO2);
    glBindVertexArray(VAO2);
    glBindBuffer(GL_ARRAY_BUFFER, VBO2);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices2), vertices2, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);

    Shader ourShader("vertex.glsl", "fragment.glsl");
    while (!glfwWindowShouldClose(window))
    {
        // Input
        processInput(window);

        // Rendering commands
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f); // Dark teal background
        glClear(GL_COLOR_BUFFER_BIT);

        // glUseProgram(shaderProgram);
        ourShader.use();
        // update the uniform color
        float timeValue = glfwGetTime();
        float greenValue = sin(timeValue) / 4.0f + 0.5f;
    
        //int vertexColorLocation = glGetUniformLocation(shaderProgram, "ourColor");
        //int vertexOffsetLocation = glGetUniformLocation(shaderProgram, "horisontalOffset");
        //glUniform4f(vertexColorLocation, 1.0f, greenValue, 0.0f, 1.0f);
        
        float xValue = sin(timeValue) / 14.0f + 0.5f;
      //float xValue = 2.0f;
        ourShader.setGreenValue("ourColor", greenValue);
        ourShader.setFloat("horisontalOffset", xValue);

       // glUniform1f(vertexOffsetLocation, xValue);

        glBindVertexArray(VAO2);
        glDrawArrays(GL_TRIANGLES, 0, 3);


        // glUseProgram(shaderProgram2);
       // glUniform4f(vertexColorLocation, 1.0f, 1.0f, 0.0f, 1.0f);
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        // Swap buffers and poll events
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    // Cleanup
    glfwTerminate();
    return 0;
}

