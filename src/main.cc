#include <cmath>
#include <glad/glad.h>

#include <GL/glext.h>
#include <GL/gl.h>
#include <cstddef>
#include <GLFW/glfw3.h>
#include <iostream>
#include "Camera.h"
#include "Image.h"
#include "CPU.h"
#include "Vector.h"

const char *vertexShaderSource = "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "layout (location = 1) in vec3 aColor;\n"
    "layout (location = 2) in vec2 aTexCoord;\n"

    "out vec3 ourColor;\n"
    "out vec2 TexCoord;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = vec4(aPos, 1.0);\n"
    "   ourColor = aColor;\n"
    "   TexCoord = aTexCoord;\n"
    "}\0";


const char *fragmentShaderSource = "#version 330 core\n"
    "out vec4 FragColor;\n"

    "in vec3 ourColor;\n"
    "in vec2 TexCoord;\n"
    "uniform sampler2D ourTexture;\n"
    "void main()\n"
    "{\n"
    "    FragColor = texture(ourTexture, vec2(TexCoord.x, 1 - TexCoord.y));\n"
    "    //FragColor = vec4(0.8, 0.0, 0.8, 0.5);\n"
    "}\0";

int width = 1000;
int height = 600;
bool firstMouse = true;
double lastX = width / 2.0, lastY = height/ 2.0;
double yaw = 0.0;
double pitch = 0.0;
Vector cameraFront;

void framebuffer_size_callback(GLFWwindow* window, int width, int height){
        glViewport(0, 0, width, height);
}

bool changed = false;
void processInput(GLFWwindow *window, Camera& cam)
{
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
    const float cameraSpeed = 1.0f; // adjust accordingly
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS){
        cam.pos += cameraSpeed * cameraFront;
        cam.cameraTarget += cameraSpeed * (-cam.cameraDirection);
        cam.update();
        changed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS){
        cam.pos += -cameraSpeed * cameraFront;
        cam.cameraTarget += -cameraSpeed * (-cam.cameraDirection);
        cam.update();
        changed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS){
        cam.pos += (-unit_vector(cross(cameraFront, cam.cameraUp)) * cameraSpeed);
        cam.cameraTarget += (-unit_vector(cross(cameraFront, cam.cameraUp)) * cameraSpeed);
        cam.update();
        changed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS){
        cam.pos += (unit_vector(cross(cameraFront, cam.cameraUp)) * cameraSpeed);
        cam.cameraTarget += (unit_vector(cross(cameraFront, cam.cameraUp)) * cameraSpeed);
        cam.update();
        changed = true;
    }
}
void mouse_callback(GLFWwindow* window, double xposIn, double yposIn){
    changed = true;
    float posX = static_cast<float>(xposIn);
    float posY = static_cast<float>(yposIn);
    if (firstMouse) // initially set to true
    {
        lastX = posX;
        lastY = posY;
        firstMouse = false;
    }
    float xoffset = posX - lastX;
    float yoffset = lastY - posY;
    lastX = posX;
    lastY = posY;

    const float sensitivity = 0.1f;
    xoffset *= sensitivity;
    yoffset *= sensitivity;
    yaw   += xoffset;
    pitch += yoffset;

    if(pitch > 89.0f)
      pitch =  89.0f;
    if(pitch < -89.0f)
      pitch = -89.0f;
    auto x = cos(yaw * M_PI/180) * cos(pitch*M_PI/180);
    auto y = sin(pitch*M_PI/180);
    auto z = sin(yaw*M_PI/180) * cos(pitch * M_PI/180);
    cameraFront = unit_vector(Vector(x, y, z));
}

int main(){
    auto aspect_ratio = 16.0 / 9.0;
    int width_i = 720; //max 1 sample per frame in move is 720
    int height_i= std::max(int(width_i/aspect_ratio),1);

    auto viewport_height = 2.0;
    auto viewport_width  = viewport_height * (double(width_i) / height_i);
    Camera Cam = Camera(Vector(0,0,0), 2, viewport_height, viewport_width, width_i, height_i, Vector(0, 0, -1));

    Image image1 = Image(width_i, height_i);
    gen_image(image1, Cam);

    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); //versions for opengl
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    GLFWwindow* window = glfwCreateWindow(width, height, "Ray Tracer", NULL, NULL);
    if (window == NULL){
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
        std::cout <<"No glad"<< std::endl;
        return -1;
    }
    glViewport(0, 0, width, height);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    unsigned int vertexShader;
    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    int  success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if(!success)
    {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }
    unsigned int fragmentShader;
    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader,1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);


    unsigned int shaderProgram;
    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    glUseProgram(shaderProgram);
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    glUseProgram(shaderProgram);
    float vertices[] = {
        // positions          // colors           // texture coords
         1.0f,  1.0f, 0.0f,   1.0f, 0.0f, 0.0f,   1.0f, 1.0f,   // top right
         1.0f,  -1.0f, 0.0f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f,   // bottom right
         -1.0f,  -1.0f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f,   // bottom left
         -1.0f,  1.0f, 0.0f,   1.0f, 1.0f, 0.0f,   0.0f, 1.0f    // top left
    };

    unsigned int indices[] = {
            0, 1, 3, // first triangle
            1, 2, 3  // second triangle
        };
    unsigned int VBO, EBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // color attribute
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    // texture coord attribute
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);


    unsigned int texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    // set the texture wrapping/filtering options (on the currently bound texture object)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    // load and generate the texture
    int width2 = image1.getWidth();
    int height2 = image1.getHeight();
    auto data = image1.data();
    if (data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_BGRA, width2, height2, 0, GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, NULL);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cout << "Failed to load texture" << std::endl;
    }

    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    while(!glfwWindowShouldClose(window)){
        processInput(window, Cam);
        if(changed){
            Cam.cameraTarget = Cam.pos + cameraFront;
            Cam.update();
            gen_image(image1, Cam);
        }

        glClearColor(0.9f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glBindTexture(GL_TEXTURE_2D, texture);
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, width2, height2, GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, image1.data());
        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glfwPollEvents();
        glfwSwapBuffers(window);
    }
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);

    glfwTerminate();
    return 0;

};
