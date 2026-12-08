#include "config.h"
#include "shaders.h"
#include "camera.h"
#include "renderer.h"
#include "triangle.h"
#include "square.h"
#include "terrain.h"
#include <cstddef>
#include <memory>
#include <utility>
int main(){
    std::cout << "Starting Physics Simulator..." << std::endl;

    GLFWwindow* window;

    if (!glfwInit()) {
        std::cout << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    window = glfwCreateWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Physics Simulator", nullptr, nullptr);

    if(!window) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGL(reinterpret_cast<GLADloadfunc>(glfwGetProcAddress))) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    Camera camera(
        glm::vec3(0.0f, 0.0f, 5.0f), // Start position
        -90.0f,                     // Start theta
        -0.0f                       // Start phi
    );
    camera.initMouse(window);

    // to test
    // Each group of three vertices is one triangle.
    float pyramidVertices[] = {
        // Bottom
        -0.5f, 0.0f, -0.5f,
         0.5f, 0.0f,  0.5f,
         0.5f, 0.0f, -0.5f,
        -0.5f, 0.0f, -0.5f,
        -0.5f, 0.0f,  0.5f,
         0.5f, 0.0f,  0.5f,

        // Sides
        -0.5f, 0.0f, -0.5f,
         0.5f, 0.0f, -0.5f,
         0.0f,  0.75f,  0.0f,
         0.5f, 0.0f, -0.5f,
         0.5f, 0.0f,  0.5f,
         0.0f,  0.75f,  0.0f,
         0.5f, 0.0f,  0.5f,
        -0.5f, 0.0f,  0.5f,
         0.0f,  0.75f,  0.0f,
        -0.5f, 0.0f,  0.5f,
        -0.5f, 0.0f, -0.5f,
         0.0f,  0.75f,  0.0f
    };
    
    std::vector<glm::vec3> pyramidColors = {
        // Bottom
        glm::vec3(0.7f, 0.7f, 0.7f),
        glm::vec3(0.7f, 0.7f, 0.7f),
        glm::vec3(0.7f, 0.7f, 0.7f),
        glm::vec3(0.7f, 0.7f, 0.7f),
        glm::vec3(0.7f, 0.7f, 0.7f),
        glm::vec3(0.7f, 0.7f, 0.7f),

        // Sides
        glm::vec3(1.0f, 0.0f, 0.0f),
        glm::vec3(1.0f, 0.0f, 0.0f),
        glm::vec3(1.0f, 0.0f, 0.0f),
        glm::vec3(0.0f, 1.0f, 0.0f),
        glm::vec3(0.0f, 1.0f, 0.0f),
        glm::vec3(0.0f, 1.0f, 0.0f),
        glm::vec3(0.0f, 0.0f, 1.0f),
        glm::vec3(0.0f, 0.0f, 1.0f),
        glm::vec3(0.0f, 0.0f, 1.0f),
        glm::vec3(1.0f, 1.0f, 0.0f),
        glm::vec3(1.0f, 1.0f, 0.0f),
        glm::vec3(1.0f, 1.0f, 0.0f)
    };

    auto renderer = std::make_unique<Renderer>();

    for (std::size_t i = 0; i < pyramidColors.size()/3; ++i) {
        auto triangle = std::make_unique<Triangle>();
        triangle->init(&pyramidVertices[i * 9], 3, {pyramidColors[i * 3], pyramidColors[i * 3 + 1], pyramidColors[i * 3 + 2]},false);
        renderer->addMesh(std::move(triangle));
    }

    for (auto &v : pyramidVertices) {
        v = -v;
    }

    for (std::size_t i = 0; i < pyramidColors.size()/3; ++i) {
        auto triangle = std::make_unique<Triangle>();
        triangle->init(&pyramidVertices[i * 9], 3, {pyramidColors[i * 3], pyramidColors[i * 3 + 1], pyramidColors[i * 3 + 2]},false);
        renderer->addMesh(std::move(triangle));
    }

    auto square = std::make_unique<Square>();
    float squareVertices[] = {
        -0.7f, 0.0f, -0.7f,
         0.7f, 0.0f, -0.7f,
         0.7f, 0.0f,  0.7f,
        -0.7f, 0.0f,  0.7f
    };
    std::vector<glm::vec3> squareColors = {
        glm::vec3(0.5f, 0.5f, 0.5f),
        glm::vec3(0.5f, 0.5f, 0.5f),
        glm::vec3(0.5f, 0.5f, 0.5f),
        glm::vec3(0.5f, 0.5f, 0.5f)
    };
    square->init(squareVertices, 4, squareColors, false);
    renderer->addMesh(std::move(square));

    renderer->addMesh(std::make_unique<Terrain>());

    float deltaTime = 0.0f;
    float lastFrame = 0.0f;

    while (!glfwWindowShouldClose(window))
    {
        // Calculate delta time
        float currentFrame = (float)glfwGetTime();

        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // Clear screen
        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);

        glClear(
            GL_COLOR_BUFFER_BIT |
            GL_DEPTH_BUFFER_BIT
        );

        // Update camera
        camera.processInput(window, deltaTime);

        // Render scene
        renderer->render(camera);
        renderer->step(deltaTime);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    renderer.reset(); // Release GPU resources while the OpenGL context is still active.

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
