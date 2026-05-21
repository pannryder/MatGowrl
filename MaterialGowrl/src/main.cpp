#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include "NoiseTexture.h"
#include "gowrllib/gowrllib.h"

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(1280, 720, "Noise Tool", nullptr, nullptr);
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
        return -1;

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    // Noise parameters
    float scale = 0.05f;
    float offsetX = 0.0f;
    float offsetY = 0.0f;
    int   octaves = 4;
    float persistence = 2.0f;
    float detail = 0.5f;
    bool  dirty = true;

    NoiseTexture tex1(256, 256);
    NoiseTexture tex2(256, 256);
    NoiseTexture tex3(256, 256);

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // --- Parameter panel ---
        ImGui::Begin("Noise");

        dirty |= ImGui::SliderFloat("Scale", &scale, 0.001f, 0.2f);
        dirty |= ImGui::SliderFloat("Offset X", &offsetX, 0.0f, 100.0f);
        dirty |= ImGui::SliderFloat("Offset Y", &offsetY, 0.0f, 100.0f);
        dirty |= ImGui::SliderInt("Octaves", &octaves, 1, 8);
        dirty |= ImGui::SliderFloat("Persistence", &persistence, 1.0f, 4.0f);
        dirty |= ImGui::SliderFloat("Detail", &detail, 0.1f, 0.9f);

        // Regenerate texture only when something changed
        if (dirty) {
            tex1.update([&](float x, float y) {
                return gowrllib::Perlin::noiseFrac(
                    x / scale + offsetX,
                    y / scale + offsetY,
                    octaves, persistence, detail
                ) * 0.5f + 0.5f;
                });
            tex2.update([&](float x, float y) {
                return gowrllib::Simplex::noiseFrac(
                    x / scale + offsetX,
                    y / scale + offsetY,
                    octaves, persistence, detail
                ) * 0.5f + 0.5f;
                });
            tex3.update([&](float x, float y) {
                return gowrllib::Voronoi::noiseFrac(x / scale + offsetX,y / scale + offsetY, gowrllib::VoronoiOutput::Diagram, gowrllib::VoronoiCalc::Euclidean, octaves, persistence, detail);
                });
            dirty = false;
        }

        // Display texture — cast id to ImTextureID
        ImGui::Text("Perlin Noise");
        ImGui::Image((ImTextureID)(intptr_t)tex1.id(),
            ImVec2((float)tex1.width(), (float)tex1.height()));

        ImGui::Text("Simplex Noise");
        ImGui::Image((ImTextureID)(intptr_t)tex2.id(),
            ImVec2((float)tex2.width(), (float)tex2.height()));

        ImGui::Text("Voronoi Noise");
        ImGui::Image((ImTextureID)(intptr_t)tex3.id(),
            ImVec2((float)tex3.width(), (float)tex3.height()));

        ImGui::End();

        ImGui::Render();
        int w, h;
        glfwGetFramebufferSize(window, &w, &h);
        glViewport(0, 0, w, h);
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}