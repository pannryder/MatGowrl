#pragma once
#include "ImNodeFlow.h"
#include "NodeTypes.h"
#include "ImGuiTheme.h"

// SMOOTHSTEP NODE
// Remaps input to a smooth S-curve
//
// Voronoi F1 use: smoothstep(0.0, 0.4, F1), resulting into a soft spherical gradient
// Voronoi border: smoothstep(0.0, 0.1, F2-F1), which fades sharp borders
// Volume density: smoothstep(0.3, 0.7, noise), creates a crisp, but soft density

class SmoothstepNode : public ImFlow::BaseNode {
public:
    SmoothstepNode() {
        setTitle("Smoothstep");
        setStyle(EditorStyle::mathStyle());

        addIN<ShaderNode>("Input", ShaderNode{},
            [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            ShaderNode input = inPin("Input")->isConnected()
                ? getInVal<ShaderNode>("Input")
                : ShaderNode(std::to_string(m_fallback), "", "",
                    ShaderNodeType::Float);

            std::string e0 = std::to_string(m_edge0);
            std::string e1 = std::to_string(m_edge1);
            std::string expr;

            // Vec3 needs the edge arguments promoted to vec3
            // Float and Volume are both scalar
            if (input.type == ShaderNodeType::Vec3)
                expr = "smoothstep(vec3(" + e0 + "), vec3(" + e1 + "), "
                + input.expression + ")";
            else
                expr = "smoothstep(" + e0 + ", " + e1 + ", "
                + input.expression + ")";

            ShaderNode result(expr, "", "", input.type);
            result.mergeFunctions(input);
            return result;
                });
    }

    void draw() override {
        // Only show fallback when pin is unconnected
        if (!inPin("Input")->isConnected()) {
            ImGui::SetNextItemWidth(120.f);
            ImGui::DragFloat("##fb", &m_fallback, 0.01f, 0.0f, 1.0f);
            ImGui::SameLine();
            ImGui::Text("Input");
        }

        ImGui::SetNextItemWidth(120.f);
        ImGui::DragFloat("Edge 0", &m_edge0, 0.005f, 0.0f, 1.0f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::DragFloat("Edge 1", &m_edge1, 0.005f, 0.0f, 1.0f);

        // Keep edge0 strictly below edge1
        // produce a step function, which is valid!  but confusing .
        if (m_edge0 >= m_edge1) m_edge1 = m_edge0 + 0.001f;

        // Visual hint showing where the transition sits
        ImGui::TextDisabled("transition: %.2f -> %.2f", m_edge0, m_edge1);
    }

private:
    float m_edge0 = 0.0f;
    float m_edge1 = 1.0f;
    float m_fallback = 0.5f;
};

// -----------------------------------------------------------------------------------------------------------------
// SMOOTH BLEND NODE
// Soft minimum or maximum between two fields using the polynomial smooth min/max formula
// Creates organic, blended transitions without hard edges
// Works for Float, Vec3, and Volume!
//
// Smooth min: (A + B - sqrt((A-B)^2 + k^2)) * 0.5
// Smooth max: (A + B + sqrt((A-B)^2 + k^2)) * 0.5
//
// k controls the blend radius
// small k = sharp transition, large k = wide blend
//
// Voronoi use: blend two Voronoi F1 fields for layered cell structure
// Volume use:  combine two density fields with soft boundaries
// Raymarching: creates smooth density intersections between shapes

class SmoothBlendNode : public ImFlow::BaseNode {
public:
    SmoothBlendNode() {
        setTitle("Smooth Blend");
        setStyle(EditorStyle::mathStyle());

        addIN<ShaderNode>("A", ShaderNode{},
            [](ImFlow::Pin*, ImFlow::Pin*) { return true; });
        addIN<ShaderNode>("B", ShaderNode{},
            [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            ShaderNode a = inPin("A")->isConnected()
                ? getInVal<ShaderNode>("A")
                : ShaderNode(std::to_string(m_fallbackA), "", "",
                    ShaderNodeType::Float);
            ShaderNode b = inPin("B")->isConnected()
                ? getInVal<ShaderNode>("B")
                : ShaderNode(std::to_string(m_fallbackB), "", "",
                    ShaderNodeType::Float);

            ShaderNodeType outType = dominantType(a, b);

            // Promote to vec3 if needed
            std::string av = (outType == ShaderNodeType::Vec3)
                ? toVec3(a) : a.expression;
            std::string bv = (outType == ShaderNodeType::Vec3)
                ? toVec3(b) : b.expression;

            // k^2 baked as a literal to avoid runtime multiplication
            std::string k2 = std::to_string(m_k * m_k);

            // diff^2 + k^2 under the sqrt
            std::string diff = "(" + av + " - " + bv + ")";
            std::string sqrtArg = diff + " * " + diff + " + " + k2;

            std::string expr;
            if (m_mode == 0)
                // Soft minimum
                expr = "((" + av + " + " + bv
                + " - sqrt(" + sqrtArg + ")) * 0.5)";
            else
                // Soft maximum
                expr = "((" + av + " + " + bv
                + " + sqrt(" + sqrtArg + ")) * 0.5)";

            ShaderNode result(expr, "", "", outType);
            result.mergeFunctions(a);
            result.mergeFunctions(b);
            return result;
                });
    }

    void draw() override {
        if (!inPin("A")->isConnected()) {
            ImGui::SetNextItemWidth(80.f);
            ImGui::DragFloat("##A", &m_fallbackA, 0.01f, 0.0f, 1.0f);
            ImGui::SameLine();
            ImGui::Text("A");
        }
        if (!inPin("B")->isConnected()) {
            ImGui::SetNextItemWidth(80.f);
            ImGui::DragFloat("##B", &m_fallbackB, 0.01f, 0.0f, 1.0f);
            ImGui::SameLine();
            ImGui::Text("B");
        }

        ImGui::SetNextItemWidth(120.f);
        ImGui::Combo("Mode", &m_mode, "Smooth Min\0Smooth Max\0");
        ImGui::SetNextItemWidth(120.f);
        ImGui::DragFloat("Blend", &m_k, 0.001f, 0.001f, 1.0f);
        ImGui::TextDisabled("k=%.3f  (larger=wider blend)", m_k);
    }

private:
    float m_fallbackA = 0.0f;
    float m_fallbackB = 0.0f;
    float m_k = 0.1f;
    int   m_mode = 0; // 0 = min, 1 = max
};