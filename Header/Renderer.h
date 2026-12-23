#pragma once
#include <GL/glew.h>
#include <glm/glm.hpp>

// Crtanje osnovnih oblika. Koordinatni sistem: x desno, y gore, z ka posmatracu.
class Renderer {
public:
    bool init();
    void cleanup();

    // Poziva se jednom po frejmu, pre crtanja 3D objekata
    void beginScene(const glm::mat4& view, const glm::mat4& projection);

    // Kvadar sa centrom u center, dimenzija size, rotiran oko y ose
    void drawBox(glm::vec3 center, glm::vec3 size, glm::vec4 color, float angleY = 0.0f);

    // Tekstura zalepljena na ekran, koordinate su u NDC (-1 do 1)
    void drawOverlay(unsigned int tex, float left, float bottom, float w, float h, float alpha);

private:
    unsigned int shader = 0;
    unsigned int overlayShader = 0;
    unsigned int cubeVAO = 0, cubeVBO = 0;
    unsigned int overlayVAO = 0, overlayVBO = 0;
};
