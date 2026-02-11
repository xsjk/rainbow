#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "shader.hpp"
#include "camera.hpp"

constexpr uint32_t SCR_W = 1280, SCR_H = 720;
Camera cam({0, 0, 3});

void resize_callback(GLFWwindow* w, int width, int height) { 
    glViewport(0, 0, width, height); 
}
void mouse_callback(GLFWwindow* w, double x, double y) {
    static float lastX = SCR_W / 2, lastY = SCR_H / 2;
    static bool firstMouse = true;
    if (firstMouse) { lastX = x; lastY = y; firstMouse = false; }
    cam.ProcessMouseMovement(x - lastX, lastY - y);
    lastX = x; lastY = y;
}
void scroll_callback(GLFWwindow* w, double x, double y) { 
    cam.ProcessMouseScroll(y); 
}

uint32_t genVAO(float* v, size_t vSize, uint32_t* i, size_t iSize, bool hasNormals = true) { // buffer helper
    uint32_t VAO, VBO, EBO;
    glGenVertexArrays(1, &VAO); 
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vSize, v, GL_STATIC_DRAW);
    if (i) { // index buffer
        glGenBuffers(1, &EBO);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, iSize, i, GL_STATIC_DRAW);
    }
    int stride = hasNormals ? 6 : 3;
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    if (hasNormals) {
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);
    }
    return VAO;
}

int main() try {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    auto* w = glfwCreateWindow(SCR_W, SCR_H, "Rainbow", NULL, NULL);
    if (!w) throw std::runtime_error("Failed to create GLFW window");
    glfwMakeContextCurrent(w);
    glfwSetFramebufferSizeCallback(w, resize_callback);
    glfwSetCursorPosCallback(w, mouse_callback);
    glfwSetScrollCallback(w, scroll_callback);
    glfwSetInputMode(w, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) 
        throw std::runtime_error("Failed to initialize GLAD");

    Shader shR("shaders/rainbow.vert", "shaders/rainbow.frag"),
           shS("shaders/scene.vert", "shaders/scene.frag"),
           shK("shaders/sky.vert", "shaders/sky.frag");

    float cubeV[] = {
        -0.5,-0.5,-0.5, 0,0,-1,  0.5,-0.5,-0.5, 0,0,-1,  0.5, 0.5,-0.5, 0,0,-1, -0.5, 0.5,-0.5, 0,0,-1, // back
        -0.5,-0.5, 0.5, 0,0, 1,  0.5,-0.5, 0.5, 0,0, 1,  0.5, 0.5, 0.5, 0,0, 1, -0.5, 0.5, 0.5, 0,0, 1, // front
        -0.5, 0.5, 0.5,-1,0, 0, -0.5, 0.5,-0.5,-1,0, 0, -0.5,-0.5,-0.5,-1,0, 0, -0.5,-0.5, 0.5,-1,0, 0, // left
         0.5, 0.5, 0.5, 1,0, 0,  0.5, 0.5,-0.5, 1,0, 0,  0.5,-0.5,-0.5, 1,0, 0,  0.5,-0.5, 0.5, 1,0, 0, // right
        -0.5,-0.5,-0.5, 0,-1,0,  0.5,-0.5,-0.5, 0,-1,0,  0.5,-0.5, 0.5, 0,-1,0, -0.5,-0.5, 0.5, 0,-1,0, // bottom
        -0.5, 0.5,-0.5, 0, 1,0,  0.5, 0.5,-0.5, 0, 1,0,  0.5, 0.5, 0.5, 0, 1,0, -0.5, 0.5, 0.5, 0, 1,0  // top
    };
    uint32_t cubeI[] = { 0,1,2,0,2,3, 4,5,6,4,6,7, 8,9,10,8,10,11, 12,13,14,12,14,15, 16,17,18,16,18,19, 20,21,22,20,22,23 };
    uint32_t wireI[] = { 0,1,1,2,2,3,3,0, 4,5,5,6,6,7,7,4, 0,4,1,5,2,6,3,7 };
    float planeV[] = { -10,-0.5,-10, 0,1,0, 10,-0.5,-10, 0,1,0, 10,-0.5, 10, 0,1,0, -10,-0.5, 10, 0,1,0 };
    uint32_t planeI[] = { 0,1,2, 0,2,3 };

    uint32_t vaoC = genVAO(cubeV, sizeof(cubeV), cubeI, sizeof(cubeI)),
             vaoW = genVAO(cubeV, sizeof(cubeV), wireI, sizeof(wireI)),
             vaoP = genVAO(planeV, sizeof(planeV), planeI, sizeof(planeI));

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    constexpr auto I = glm::mat4(1);
    const glm::vec3 sDir = glm::normalize(glm::vec3{1, -1, -2}); // sun direction
    const glm::mat4 rbM = glm::scale(glm::translate(I, {0, 1.5, -5}), {5, 2, 5}); // rainbow volume

    float dt = 0, lastF = 0;
    while (!glfwWindowShouldClose(w)) {
        float curF = glfwGetTime();
        dt = curF - lastF;
        lastF = curF;
        if (glfwGetKey(w, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(w, 1);
        if (glfwGetKey(w, GLFW_KEY_W) == GLFW_PRESS) cam.ProcessKeyboard(FORWARD, dt);
        if (glfwGetKey(w, GLFW_KEY_S) == GLFW_PRESS) cam.ProcessKeyboard(BACKWARD, dt);
        if (glfwGetKey(w, GLFW_KEY_A) == GLFW_PRESS) cam.ProcessKeyboard(LEFT, dt);
        if (glfwGetKey(w, GLFW_KEY_D) == GLFW_PRESS) cam.ProcessKeyboard(RIGHT, dt);
        if (glfwGetKey(w, GLFW_KEY_SPACE) == GLFW_PRESS) cam.ProcessKeyboard(UP, dt);
        if (glfwGetKey(w, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) cam.ProcessKeyboard(DOWN, dt);

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 proj = glm::perspective(glm::radians(cam.Zoom), (float)SCR_W / SCR_H, 0.1f, 100.f),
                  view = cam.GetViewMatrix();

        // draw sky and sun
        glDepthFunc(GL_LEQUAL);
        shK.use();
        shK.set("p", proj);
        shK.set("v", view);
        shK.set("sD", sDir);
        glBindVertexArray(vaoC);
        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
        glDepthFunc(GL_LESS);

        // draw ground scene
        shS.use();
        shS.set("p", proj);
        shS.set("v", view);
        shS.set("vp", cam.Position);
        shS.set("m", I);
        shS.set("ld", sDir);
        shS.set("lc", {1.0f, 1.0f, 0.9f}); // light color
        shS.set("oc", {0.3f, 0.3f, 0.3f}); // object color
        glBindVertexArray(vaoP);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        // draw rainbow volume wireframe
        shS.set("m", rbM);
        shS.set("oc", {1.0f, 1.0f, 1.0f}); // wireframe color
        glBindVertexArray(vaoW);
        glDrawElements(GL_LINES, 24, GL_UNSIGNED_INT, 0);

        // draw rainbow mist
        glDepthMask(0);
        shR.use();
        shR.set("p", proj);
        shR.set("v", view);
        shR.set("m", rbM);
        shR.set("cP", cam.Position);
        shR.set("sD", -sDir);
        glBindVertexArray(vaoC);
        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
        glDepthMask(1);

        glfwSwapBuffers(w);
        glfwPollEvents();
    }
    glfwTerminate();
    return 0;
} catch (const std::exception& e) {
    std::cerr << e.what() << "\n";
    glfwTerminate();
    return -1;
}