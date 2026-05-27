#pragma once
#include <algorithm>
#include "ImNodeFlow.h"
#include "NodeTypes.h"
#include "ImGuiTheme.h"

// -----------------------------------------------------------------------------------------------------------------
// COLOUR NODE
// A constant colour picker with no input — outputs a vec3 literal

class ColourNode : public ImFlow::BaseNode {
public:
    ColourNode() {
        setTitle("Colour");
        setStyle(EditorStyle::colourStyle());

        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            // Bake the picked colour directly into the expression
            std::string expr =
                "vec3(" +
                std::to_string(m_colour[0]) + ", " +
                std::to_string(m_colour[1]) + ", " +
                std::to_string(m_colour[2]) + ")";

            return ShaderNode(expr, "", "", ShaderNodeType::Vec3);
                });
    }

    void draw() override {
        ImGui::SetNextItemWidth(120.f);
        ImGui::ColorEdit3("##colour", m_colour,
            ImGuiColorEditFlags_NoInputs |
            ImGuiColorEditFlags_PickerHueWheel);
    }

private:
    float m_colour[3] = { 1.0f, 1.0f, 1.0f };
};

// -----------------------------------------------------------------------------------------------------------------
// GRADIENT RAMP NODE
// Takes a float input and lerps between two picked colours

class GradientRampNode : public ImFlow::BaseNode {
public:
    GradientRampNode() {
        setTitle("Gradient Ramp");
        setStyle(EditorStyle::colourStyle());

        addIN<ShaderNode>("Input", ShaderNode{},
            [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            const ShaderNode& input = getInVal<ShaderNode>("Input");

            std::string scalar;
            if (input.type == ShaderNodeType::Vec3)
                scalar = "dot(" + input.expression + ", vec3(0.299, 0.587, 0.114))";
            else
                scalar = input.expression;

            std::string colA =
                "vec3(" +
                std::to_string(m_colourA[0]) + ", " +
                std::to_string(m_colourA[1]) + ", " +
                std::to_string(m_colourA[2]) + ")";

            std::string colB =
                "vec3(" +
                std::to_string(m_colourB[0]) + ", " +
                std::to_string(m_colourB[1]) + ", " +
                std::to_string(m_colourB[2]) + ")";

            std::string expr =
                "mix(" + colA + ", " + colB + ", "
                "clamp(" + scalar + ", 0.0, 1.0))";

            ShaderNode result(expr, "", "", ShaderNodeType::Vec3);
            result.mergeFunctions(input);
            return result;
                });
    }

    void draw() override {
        ImGui::Text("Low");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(100.f);
        ImGui::ColorEdit3("##colA", m_colourA,
            ImGuiColorEditFlags_NoInputs |
            ImGuiColorEditFlags_PickerHueWheel);

        ImGui::Text("High");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(100.f);
        ImGui::ColorEdit3("##colB", m_colourB,
            ImGuiColorEditFlags_NoInputs |
            ImGuiColorEditFlags_PickerHueWheel);
    }

private:
    float m_colourA[3] = { 0.0f, 0.0f, 0.0f }; // low end — black
    float m_colourB[3] = { 1.0f, 1.0f, 1.0f }; // high end — white
};

// -----------------------------------------------------------------------------------------------------------------
// RAMP NODE
// Remaps a float value from one range to another — no colour involved
// Useful for controlling contrast and value range

class RampNode : public ImFlow::BaseNode {
public:
    RampNode() {
        setTitle("Ramp");
        setStyle(EditorStyle::mathStyle());

        addIN<ShaderNode>("Input", ShaderNode{},
            [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            const ShaderNode& input = getInVal<ShaderNode>("Input");

            std::string scalar;
            if (input.type == ShaderNodeType::Vec3)
                scalar = "dot(" + input.expression + ", vec3(0.299, 0.587, 0.114))";
            else
                scalar = input.expression;

            std::string expr =
                "clamp(" +
                std::to_string(m_outMin) + " + "
                "((" + scalar + ") - " + std::to_string(m_inMin) + ") / "
                "max((" + std::to_string(m_inMax) + " - " + std::to_string(m_inMin) + "), 0.0001) * "
                "(" + std::to_string(m_outMax) + " - " + std::to_string(m_outMin) + ")"
                ", 0.0, 1.0)";

            ShaderNode result(expr, "", "", ShaderNodeType::Float);
            result.mergeFunctions(input);
            return result;
                });
    }

    void draw() override {
        ImGui::Text("Input");
        ImGui::SetNextItemWidth(55.f);
        ImGui::DragFloat("##inMin", &m_inMin, 0.01f, 0.0f, m_inMax - 0.01f);
        ImGui::SameLine();
        ImGui::SetNextItemWidth(55.f);
        ImGui::DragFloat("##inMax", &m_inMax, 0.01f, m_inMin + 0.01f, 1.0f);

        ImGui::Text("Output");
        ImGui::SetNextItemWidth(55.f);
        ImGui::DragFloat("##outMin", &m_outMin, 0.01f, 0.0f, m_outMax - 0.01f);
        ImGui::SameLine();
        ImGui::SetNextItemWidth(55.f);
        ImGui::DragFloat("##outMax", &m_outMax, 0.01f, m_outMin + 0.01f, 1.0f);
    }

private:
    float m_inMin = 0.0f;
    float m_inMax = 1.0f;
    float m_outMin = 0.0f;
    float m_outMax = 1.0f;
};