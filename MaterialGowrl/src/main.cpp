#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "imgui.h"
#include "imgui_internal.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "ImNodeFlow.h"

#include "NoiseTexture.h"
#include "PerlinNode.h"
#include "SimplexNode.h"
#include "VoronoiNode.h"
#include "MathNodes.h"
#include "OutputNode.h"

#include "ImGuiTheme.h"

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(1280, 720, "Material Gowrl", nullptr, nullptr);
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
        return -1;

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    NoiseTexture tex(256, 256);
    ImFlow::ImNodeFlow nodeEditor;
    applyTheme();

    nodeEditor.addNode<PerlinNode>(ImVec2{ 20, 20 });
    auto outputNodePtr = nodeEditor.addNode<OutputNode>(ImVec2{ 400, 20 }, &tex);
    OutputNode* outputNode = outputNodePtr.get();

    nodeEditor.rightClickPopUpContent([&](ImFlow::BaseNode* node) {
        if (ImGui::BeginMenu("Noise")) {
            if (ImGui::MenuItem("Perlin"))  nodeEditor.placeNode<PerlinNode>();
            if (ImGui::MenuItem("Simplex")) nodeEditor.placeNode<SimplexNode>();
            if (ImGui::MenuItem("Voronoi")) nodeEditor.placeNode<VoronoiNode>();
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Math")) {
            if (ImGui::MenuItem("Add"))        nodeEditor.placeNode<AddNode>();
            if (ImGui::MenuItem("Subtract"))   nodeEditor.placeNode<SubtractNode>();
            if (ImGui::MenuItem("Multiply"))   nodeEditor.placeNode<MultiplyNode>();
            if (ImGui::MenuItem("Divide"))     nodeEditor.placeNode<DivideNode>();
            if (ImGui::MenuItem("Overlay"))    nodeEditor.placeNode<OverlayNode>();
            if (ImGui::MenuItem("Difference")) nodeEditor.placeNode<DifferenceNode>();
            if (ImGui::MenuItem("Exclusion"))  nodeEditor.placeNode<ExclusionNode>();
            ImGui::EndMenu();
        }
        if (ImGui::MenuItem("Output"))
            nodeEditor.placeNode<OutputNode>(&tex);
        });

    // Resolution options
    const char* resolutionLabels[] = { "64", "128", "256", "512", "1024" };
    const int   resolutionValues[] = { 64,   128,   256,   512,   1024 };
    int selectedResolution = 2; // default 256
    int pendingResolution = 2; // tracks UI selection before apply

    // Dirty tracking via node count + link count as a cheap change signal
    // For parameter changes we rely on ImGui's active item detection
    size_t lastNodeCount = 0;
    size_t lastLinkCount = 0;
    bool   firstFrame = true;

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // --- Dirty detection ---
        // Mark dirty if topology changed (nodes or links added/removed)
        size_t nodeCount = nodeEditor.getNodes().size();
        size_t linkCount = nodeEditor.getLinks().size();
        if (nodeCount != lastNodeCount || linkCount != lastLinkCount) {
            if (outputNode) outputNode->markDirty();
            lastNodeCount = nodeCount;
            lastLinkCount = linkCount;
        }

        // Mark dirty if any ImGui widget was actively edited this frame
        // (covers all sliders and combos inside nodes)
        if (ImGui::IsAnyItemActive()) {
            if (outputNode) outputNode->markDirty();
        }

        // --- DockSpace host ---
        ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->Pos);
        ImGui::SetNextWindowSize(viewport->Size);
        ImGui::SetNextWindowViewport(viewport->ID);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
        ImGui::Begin("##DockHost", nullptr,
            ImGuiWindowFlags_NoTitleBar |
            ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoBringToFrontOnFocus |
            ImGuiWindowFlags_NoNavFocus |
            ImGuiWindowFlags_NoDocking);
        ImGui::PopStyleVar();

        ImGuiID dockspaceID = ImGui::GetID("MainDockSpace");
        ImGui::DockSpace(dockspaceID, ImVec2(0, 0), ImGuiDockNodeFlags_None);

        // Default Layout
        if (firstFrame) {
            firstFrame = false;
            ImGui::DockBuilderRemoveNode(dockspaceID);
            ImGui::DockBuilderAddNode(dockspaceID, ImGuiDockNodeFlags_None);
            ImGui::DockBuilderSetNodeSize(dockspaceID, viewport->Size);

            ImGuiID leftID, rightID;
            ImGui::DockBuilderSplitNode(dockspaceID, ImGuiDir_Left, 0.75f, &leftID, &rightID);
            ImGui::DockBuilderDockWindow("Node Editor", leftID);
            ImGui::DockBuilderDockWindow("Preview", rightID);
            ImGui::DockBuilderFinish(dockspaceID);
        }

        ImGui::End(); // DockHost

        // --- Node Editor ---
        ImGui::Begin("Node Editor");
        nodeEditor.update();
        ImGui::End();

        // --- Evaluate only when dirty ---
        if (outputNode && outputNode->isDirty())
            outputNode->evaluate();

        // --- Preview panel ---
        ImGui::Begin("Preview");

        // Resolution picker
        ImGui::Text("Resolution");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(80.f);
        if (ImGui::Combo("##res", &pendingResolution,
            resolutionLabels, IM_ARRAYSIZE(resolutionLabels))) {
            // Only resize and re-evaluate when selection actually changes
            if (pendingResolution != selectedResolution) {
                selectedResolution = pendingResolution;
                tex.resize(resolutionValues[selectedResolution],
                    resolutionValues[selectedResolution]);
                if (outputNode) outputNode->markDirty();
            }
        }

        ImVec2 available = ImGui::GetContentRegionAvail();
        float  previewSize = std::min(available.x, available.y);
        ImGui::Image(
            static_cast<ImTextureID>(static_cast<intptr_t>(tex.id())),
            ImVec2(previewSize, previewSize)
        );

        ImGui::End();

        // --- Render ---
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