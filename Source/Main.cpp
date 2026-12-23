#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <chrono>
#include <thread>

#include "../Header/Util.h"
#include "../Header/Renderer.h"

const double TARGET_FPS = 75.0;

static bool depthTestOn = true; // taster T
static bool cullFaceOn = true;  // taster C

static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (action != GLFW_PRESS) return;
    if (key == GLFW_KEY_ESCAPE) glfwSetWindowShouldClose(window, GLFW_TRUE);
    if (key == GLFW_KEY_T) depthTestOn = !depthTestOn;
    if (key == GLFW_KEY_C) cullFaceOn = !cullFaceOn;
}

static unsigned int loadTexture(const char* path)
{
    unsigned int tex = loadImageToTexture(path);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);
    return tex;
}

static void applyRenderSettings()
{
    if (depthTestOn) glEnable(GL_DEPTH_TEST);
    else glDisable(GL_DEPTH_TEST);

    if (cullFaceOn) glEnable(GL_CULL_FACE);
    else glDisable(GL_CULL_FACE);
}

int main()
{
    if (!glfwInit()) return endProgram("GLFW nije uspeo da se inicijalizuje.");
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = glfwGetVideoMode(monitor);
    GLFWwindow* window = glfwCreateWindow(mode->width, mode->height, "Kandza 3D", monitor, NULL);
    if (window == NULL) return endProgram("Prozor nije uspeo da se kreira.");
    glfwMakeContextCurrent(window);
    glfwSwapInterval(0); // bez V-Sync-a, FPS se ogranicava u petlji

    if (glewInit() != GLEW_OK) return endProgram("GLEW nije uspeo da se inicijalizuje.");

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glCullFace(GL_BACK);   // odbacuju se nalicja
    glFrontFace(GL_CCW);   // lice je strana sa temenima suprotno od kazaljke
    glClearColor(0.10f, 0.08f, 0.16f, 1.0f);

    Renderer renderer;
    if (!renderer.init()) return endProgram("Sejder nije uspeo da se ucita.");
    unsigned int texName = loadTexture("Resources/name.png");

    glfwSetKeyCallback(window, keyCallback);

    while (!glfwWindowShouldClose(window))
    {
        double frameStart = glfwGetTime();

        int fbW, fbH;
        glfwGetFramebufferSize(window, &fbW, &fbH);
        glViewport(0, 0, fbW, fbH);
        float aspect = (fbH > 0) ? (float)fbW / fbH : 1.0f;

        applyRenderSettings();
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 view = glm::lookAt(
            glm::vec3(0.0f, 1.8f, 4.0f),   // gde je kamera
            glm::vec3(0.0f, 0.8f, 0.0f),   // u sta gleda
            glm::vec3(0.0f, 1.0f, 0.0f));  // sta je gore
        glm::mat4 projection = glm::perspective(glm::radians(50.0f), aspect, 0.1f, 50.0f);
        renderer.beginScene(view, projection);

        float angle = (float)frameStart * 0.6f;
        renderer.drawBox(glm::vec3(-0.5f, 0.5f, 0.3f), glm::vec3(1.0f), glm::vec4(0.80f, 0.16f, 0.28f, 1.0f), angle);
        renderer.drawBox(glm::vec3(0.5f, 0.8f, -0.9f), glm::vec3(1.0f, 1.6f, 1.0f), glm::vec4(0.20f, 0.45f, 0.90f, 1.0f), -angle);
        renderer.drawBox(glm::vec3(0.0f, -0.055f, 0.0f), glm::vec3(6.0f, 0.1f, 6.0f), glm::vec4(0.45f, 0.45f, 0.50f, 1.0f));

        // Slika je 512x128, pa je sirina 4 puta veca od visine
        float nameH = 0.16f;
        float nameW = nameH * 4.0f / aspect;
        renderer.drawOverlay(texName, -0.98f, -0.97f, nameW, nameH, 0.6f);

        glfwSwapBuffers(window);
        glfwPollEvents();

        // Cekanje da prodje 1/75 sekunde od pocetka frejma
        while (glfwGetTime() - frameStart < 1.0 / TARGET_FPS) {
            double remaining = 1.0 / TARGET_FPS - (glfwGetTime() - frameStart);
            if (remaining > 0.002)
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
    }

    renderer.cleanup();
    glDeleteTextures(1, &texName);
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
