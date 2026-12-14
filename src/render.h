#ifndef RENDER_H
#define RENDER_H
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
#include "Scene.h"
#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl3.h"
//#include "imgui/imgui_impl_opengl3_loader.h" --> segment fault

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

int width_window = 1800;
int height_window = 1000;
bool firstMouse = true;
double lastX = width_window / 2.0, lastY = height_window/ 2.0;
double yaw = -90;
double pitch = 0.0;
Vector cameraFront = Vector(0,0,-1);
bool changed = false;
bool free_mouse = false;
bool right_click = false;
bool in_panel = false;
void framebuffer_size_callback(GLFWwindow* window, int width, int height){
        glViewport(0, 0, width, height);
}

void processInput(GLFWwindow *window, Scene& current)
{
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
    const float cameraSpeed = 1.0f; // adjust accordingly
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS){
        current.Cam.pos += cameraSpeed * cameraFront;
        current.Cam.cameraTarget += cameraSpeed * (current.Cam.cameraDirection);
        current.Cam.update();
        changed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS){
        current.Cam.pos += -cameraSpeed * cameraFront;
        current.Cam.cameraTarget += -cameraSpeed * (-current.Cam.cameraDirection);
        current.Cam.update();
        changed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS){
        current.Cam.pos += (-unit_vector(cross(cameraFront, current.Cam.cameraUp)) * cameraSpeed);
        current.Cam.cameraTarget += (-unit_vector(cross(cameraFront, current.Cam.cameraUp)) * cameraSpeed);
        current.Cam.update();
        changed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS){
        current.Cam.pos += (unit_vector(cross(cameraFront, current.Cam.cameraUp)) * cameraSpeed);
        current.Cam.cameraTarget += (unit_vector(cross(cameraFront, current.Cam.cameraUp)) * cameraSpeed);
        current.Cam.update();
        changed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS){
        current.Cam.pos += cameraSpeed * Vector(0,1,0);
        current.Cam.update();
        changed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS){
        current.Cam.pos += -cameraSpeed * Vector(0,1,0);
        current.Cam.update();
        changed = true;
    }
    if((glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) && (current.getSelected())){
        current.getSelected()->sumPos(Vector(1.0, 0.0, 0.0) * cameraSpeed);
        changed = true;
    }
    if((glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) && (current.getSelected())){
        current.getSelected()->sumPos(-Vector(1.0, 0.0, 0.0) * cameraSpeed);
        changed = true;
    }
    if((glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) && (current.getSelected())){
        current.getSelected()->sumPos(-Vector(0.0, 0.0, 1.0) * cameraSpeed);
        changed = true;
    }
    if((glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) && (current.getSelected())){
        current.getSelected()->sumPos(Vector(0.0, 0.0, 1.0) * cameraSpeed);
        changed = true;
    }
    if((glfwGetKey(window, GLFW_KEY_PAGE_UP) == GLFW_PRESS) && (current.getSelected())){
        current.getSelected()->sumPos(Vector(0.0, 1.0, 0.0) * cameraSpeed);
        changed = true;
    }
    if((glfwGetKey(window, GLFW_KEY_PAGE_DOWN) == GLFW_PRESS) && (current.getSelected())){
        current.getSelected()->sumPos(-Vector(0.0, 1.0, 1.0) * cameraSpeed);
        changed = true;
    }
}
void mouse_callback(GLFWwindow* window, double xposIn, double yposIn){
    if (free_mouse){
        return;
    }
    changed = true;
    float posX = static_cast<float>(xposIn);
    float posY = static_cast<float>(yposIn);
    if (firstMouse) 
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

void mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{
    if (button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_PRESS){

        if(glfwGetInputMode(window, GLFW_CURSOR) == GLFW_CURSOR_NORMAL){
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
            free_mouse = false;
        }else{
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
            free_mouse = true;
            firstMouse = true;
        }
    }
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS){
        if(free_mouse && !(in_panel)){
            right_click = true;
        }
    }
}

int render(Scene& current_scene){
    Image image1 = Image(current_scene.Cam.image_width, current_scene.Cam.image_height);
    gen_image(image1, current_scene, 1);

    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); //versions for opengl
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    GLFWwindow* window = glfwCreateWindow(width_window, height_window, "Ray Tracer", NULL, NULL);
    if (window == NULL){
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
        std::cout <<"No glad"<< std::endl;
        return -1;
    }
    glViewport(0, 0, width_window, height_window);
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
    auto data = image1.data();
    if (data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_BGRA, image1.width, image1.height, 0, GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, NULL);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cout << "Failed to load texture" << std::endl;
    }

    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    int samples = 1;

    float deltaTime = 0.0f;	// Time between current frame and last frame
    float lastFrame = 0.0f;
    //ImGUI
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
    ImGui::StyleColorsDark();
    auto lights = current_scene.getLights();
    std::shared_ptr<Hittable> selected_ = nullptr;

    while(!glfwWindowShouldClose(window)){
        selected_ = current_scene.getSelected();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        ImGui::SetNextWindowPos(ImVec2(0, 0));

        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        processInput(window, current_scene);
        if(changed){
            lastFrame = currentFrame;
            current_scene.Cam.cameraTarget = current_scene.Cam.pos + cameraFront;
            samples = 1;
            current_scene.Cam.update();
            gen_image(image1, current_scene, samples);
        }else{
            if(samples < 20 && deltaTime >= 1){
                lastFrame = currentFrame;
                samples += 5;
                gen_image(image1, current_scene, samples);
            }
        }
        if(right_click){
            double xpos, ypos;
            glfwGetCursorPos(window, &xpos, &ypos);
            auto u = xpos/width_window;
            auto v = ypos / height_window;
            current_scene.search(u, v);
            selected_ = current_scene.getSelected();
        }
        right_click= false;
        changed = false;

        glClearColor(0.9f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glBindTexture(GL_TEXTURE_2D, texture);
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, image1.width, image1.height, GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, image1.data());
        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        ImGui::Begin("Menu");
        if (selected_){
            float translation[] = {selected_->getCenter().getX(), selected_->getCenter().getY(), selected_->getCenter().getZ()};
            float rotation[] = {selected_->getRotation_u(), selected_->getRotation_v()};
            if (ImGui::DragFloat3("position", translation, 0.05f)){
                selected_->setPos(Vector(translation[0], translation[1], translation[2]));
                changed = true;
            }
            if(ImGui::SliderFloat2("rotation", rotation, 0,2* M_PI)){
                selected_->rotate(rotation[0], rotation[1]);
                changed = true;
            }
            if(ImGui::Button("Reset rotation")){
                selected_->reset_rotation();
                changed = true;
            }

        }
        if(io.WantCaptureMouse){
            in_panel = true;
        }else{
            in_panel = false;
        }
        ImGui::ListBoxHeader("Items");
        for(auto item: current_scene.list.hittables){
            ImGui::PushID(item.get());
            const char* item_name = item->name.empty()? "No name" : item->name.c_str();
            if(ImGui::Selectable(item_name, selected_ == item)){
                current_scene.select(item);
            }
            ImGui::PopID();
        }
        ImGui::ListBoxFooter();
        ImGui::End();
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwPollEvents();
        glfwSwapBuffers(window);
    }
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwTerminate();
    return 0;

};
#endif