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
#include "ColourNode.h"
#include "TriplanarNode.h"
#include "FresnelNode.h"
#include "VolumeNoiseNodes.h"
#include "SDFNodes.h"
#include "RayMarchNode.h"
//#include "QuadRenderer.h"
#include "PreviewRenderer.h"
#include "ShaderExporter.h"
#include "TimeNode.h"
#include "BlurNode.h"
#include "SmoothingNode.h"

#include "ImGuiTheme.h"

int main() {

    // --- State Variables ---
    char    exportPath[256] = "output";
    bool    showExportModal = false;
    bool    exportSuccess = false;
    bool    exportFailed = false;
    int     exportFormat = 0; // 0=GLSL, 1=Godot Spatial, 2=Godot CanvasItem

    float elapsedTime = 0.0f;
    bool hasTimeNode = false;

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
    EditorStyle::applyTheme();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    // --- Framebuffer setup ---
    GLuint fbo = 0;
    GLuint fboTex = 0;
    int    fboSize = 256;
    GLuint fboDepth = 0;

    auto createFBO = [&](int size) {
        if (fbo) {
            glDeleteFramebuffers(1, &fbo);
            glDeleteTextures(1, &fboTex);
            if (fboDepth) glDeleteRenderbuffers(1, &fboDepth);
        }
        glGenFramebuffers(1, &fbo);
        glGenTextures(1, &fboTex);
        glBindTexture(GL_TEXTURE_2D, fboTex);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, size, size, 0,
            GL_RGB, GL_UNSIGNED_BYTE, nullptr);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        // Depth renderbuffer
        glGenRenderbuffers(1, &fboDepth);
        glBindRenderbuffer(GL_RENDERBUFFER, fboDepth);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, size, size);

        glBindFramebuffer(GL_FRAMEBUFFER, fbo);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
            GL_TEXTURE_2D, fboTex, 0);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT,
            GL_RENDERBUFFER, fboDepth);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        };

    createFBO(fboSize);

    // --- renderer and node editor ---
    PreviewRenderer previewRenderer;
    ImFlow::ImNodeFlow nodeEditor;

    nodeEditor.addNode<PerlinNode>(ImVec2{ 20, 20 });
    auto outputNodePtr = nodeEditor.addNode<OutputNode>(ImVec2{ 400, 20 }, &previewRenderer);
    OutputNode* outputNode = outputNodePtr.get();

    nodeEditor.rightClickPopUpContent([&](ImFlow::BaseNode* node) {
        if (ImGui::BeginMenu("Noise")) {
            if (ImGui::MenuItem("Perlin"))  nodeEditor.placeNode<PerlinNode>();
            if (ImGui::MenuItem("Simplex")) nodeEditor.placeNode<SimplexNode>();
            if (ImGui::MenuItem("Voronoi")) nodeEditor.placeNode<VoronoiNode>();
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Volume")) {
            if (ImGui::BeginMenu("Noise")) {
                if (ImGui::MenuItem("Perlin Volume"))  nodeEditor.placeNode<PerlinVolumeNode>();
                if (ImGui::MenuItem("Simplex Volume")) nodeEditor.placeNode<SimplexVolumeNode>();
                if (ImGui::MenuItem("Voronoi Volume")) nodeEditor.placeNode<VoronoiVolumeNode>();
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("SDF")) {
                if (ImGui::MenuItem("Sphere"))        nodeEditor.placeNode<SDFSphereNode>();
                if (ImGui::MenuItem("Box"))           nodeEditor.placeNode<SDFBoxNode>();
                if (ImGui::MenuItem("Capsule"))       nodeEditor.placeNode<SDFCapsuleNode>();
                if (ImGui::MenuItem("Torus"))         nodeEditor.placeNode<SDFTorusNode>();
                ImGui::Separator();
                if (ImGui::MenuItem("Union"))         nodeEditor.placeNode<SDFUnionNode>();
                if (ImGui::MenuItem("Intersect"))     nodeEditor.placeNode<SDFIntersectNode>();
                if (ImGui::MenuItem("Subtract"))      nodeEditor.placeNode<SDFSubtractNode>();
                if (ImGui::MenuItem("Smooth Union"))  nodeEditor.placeNode<SDFSmoothUnionNode>();
                ImGui::EndMenu();
            }
            if (ImGui::MenuItem("Distance"))          nodeEditor.placeNode<DistanceNode>();
            if (ImGui::MenuItem("Ray March"))         nodeEditor.placeNode<RayMarchNode>();
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Math")) {
            if (ImGui::MenuItem("Add"))          nodeEditor.placeNode<AddNode>();
            if (ImGui::MenuItem("Subtract"))     nodeEditor.placeNode<SubtractNode>();
            if (ImGui::MenuItem("Multiply"))     nodeEditor.placeNode<MultiplyNode>();
            if (ImGui::MenuItem("Divide"))       nodeEditor.placeNode<DivideNode>();
            if (ImGui::MenuItem("Overlay"))      nodeEditor.placeNode<OverlayNode>();
            if (ImGui::MenuItem("Difference"))   nodeEditor.placeNode<DifferenceNode>();
            if (ImGui::MenuItem("Exclusion"))    nodeEditor.placeNode<ExclusionNode>();
            if (ImGui::MenuItem("Less Than"))    nodeEditor.placeNode<LessThanNode>();
            if (ImGui::MenuItem("Greater Than")) nodeEditor.placeNode<GreaterThanNode>();
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Colour")) {
            if (ImGui::MenuItem("Colour"))        nodeEditor.placeNode<ColourNode>();
            if (ImGui::MenuItem("Gradient Ramp")) nodeEditor.placeNode<GradientRampNode>();
            if (ImGui::MenuItem("Ramp"))          nodeEditor.placeNode<RampNode>();
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Utility")) {
            if (ImGui::MenuItem("Triplanar"))    nodeEditor.placeNode<TriplanarNode>();
            if (ImGui::MenuItem("Fresnel"))      nodeEditor.placeNode<FresnelNode>();
            if (ImGui::MenuItem("Time"))         nodeEditor.placeNode<TimeNode>();
            if (ImGui::MenuItem("Blur"))         nodeEditor.placeNode<BlurNode>();
            if (ImGui::MenuItem("Smoothstep"))   nodeEditor.placeNode<SmoothstepNode>();
            if (ImGui::MenuItem("Smooth Blend")) nodeEditor.placeNode<SmoothBlendNode>();
            ImGui::EndMenu();
        }
        if (ImGui::MenuItem("Output")) nodeEditor.placeNode<OutputNode>(&previewRenderer);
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

        elapsedTime += ImGui::GetIO().DeltaTime;
        previewRenderer.setTime(elapsedTime);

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

        // Mark dirty is camera is orbiting or zooming
        if (ImGui::IsMouseDragging(ImGuiMouseButton_Right))
            if (outputNode) outputNode->markDirty();

        if (ImGui::GetIO().MouseWheel != 0.0f)
            if (outputNode) outputNode->markDirty();

        // Evaluate only on actual dirty (recompiles shader)
        if (outputNode && outputNode->isDirty())
            outputNode->evaluate();

        // Update time uniform every frame without recompiling
        // Only costs one glUniform1f call per frame when shader has u_time
        elapsedTime += ImGui::GetIO().DeltaTime;
        if (previewRenderer.hasTimeUniform())
            previewRenderer.setTime(elapsedTime);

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

        // --- Render  ---
        glBindFramebuffer(GL_FRAMEBUFFER, fbo);
        glViewport(0, 0, fboSize, fboSize);
        glClearColor(0.08f, 0.08f, 0.08f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glEnable(GL_DEPTH_TEST);
        previewRenderer.render();
        glDisable(GL_DEPTH_TEST);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        // --- Preview panel ---
        ImGui::Begin("Preview");

        // Resolution picker
        ImGui::Text("Resolution");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(80.f);
        if (ImGui::Combo("##res", &pendingResolution,
            resolutionLabels, IM_ARRAYSIZE(resolutionLabels))) {
            if (pendingResolution != selectedResolution) {
                selectedResolution = pendingResolution;
                fboSize = resolutionValues[selectedResolution];
                createFBO(fboSize);
                if (outputNode) outputNode->markDirty();
            }
        }

        // Shape selector
        ImGui::Separator();
        ImGui::Text("Preview Shape");
        ImGui::SameLine();
        const char* shapeLabels[] = { "Quad", "Plane", "Sphere", "Cube" };
        int currentShape = (int)previewRenderer.getShape();
        ImGui::SetNextItemWidth(100.f);
        if (ImGui::Combo("##shape", &currentShape,
            shapeLabels, IM_ARRAYSIZE(shapeLabels))) {
            previewRenderer.setShape(static_cast<PreviewShape>(currentShape));
            if (outputNode) outputNode->markDirty();
        }

        // Handle orbit input while preview is hovered
        previewRenderer.handleInput();

        // Shader export buttons
        ImGui::Separator();
        ImGui::Text("Export");

        ImGui::SetNextItemWidth(120.f);
        ImGui::Combo("##format", &exportFormat, "GLSL (.frag)\0" "Godot Spatial (.gdshader)\0" "Godot CanvasItem (.gdshader)\0");

        ImGui::SameLine();
        ImGui::SetNextItemWidth(150.f);
        ImGui::InputText("##path", exportPath, sizeof(exportPath));
        ImGui::SameLine();
        ImGui::Text(".frag");

        if (ImGui::Button("Export")) {
            std::string path = std::string(exportPath)
                + (exportFormat == 0 ? ".frag" : ".gdshader");

            bool ok = false;
            if (exportFormat == 0) {
                ok = ShaderExporter::exportGLSL(
                    outputNode->lastMainBody(),
                    outputNode->lastFunctions(),
                    path);
            }
            else if (exportFormat == 1) {
                ok = ShaderExporter::exportGodot(
                    outputNode->lastMainBody(),
                    outputNode->lastFunctions(),
                    path,
                    ShaderExporter::GodotShaderType::Spatial);
            }
            else {
                ok = ShaderExporter::exportGodot(
                    outputNode->lastMainBody(),
                    outputNode->lastFunctions(),
                    path,
                    ShaderExporter::GodotShaderType::CanvasItem);
            }

            exportSuccess = ok;
            exportFailed = !ok;
        }

        if (exportSuccess) {
            ImGui::TextColored(ImVec4(0.3f, 1.0f, 0.3f, 1.0f), "Exported successfully");
        }
        if (exportFailed) {
            ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), "Export failed");
        }

        // Error display
        if (previewRenderer.hasError()) {
            ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), "Shader error:");
            ImGui::TextWrapped("%s", previewRenderer.lastError().c_str());
        }

        // Preview image
        ImVec2 available = ImGui::GetContentRegionAvail();
        float  previewSize = std::min(available.x, available.y);
        ImGui::Image(
            static_cast<ImTextureID>(static_cast<intptr_t>(fboTex)),
            ImVec2(previewSize, previewSize)
        );

        ImGui::Separator();
        ImGui::Text("Preview Camera Controls :\n(When mouse over preview panel)\nHOLD RMB and move to orbit\nScroll Wheel to zoom");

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

    // --- Cleanup ---
    glDeleteFramebuffers(1, &fbo);
    glDeleteTextures(1, &fboTex);
    glDeleteRenderbuffers(1, &fboDepth);

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}