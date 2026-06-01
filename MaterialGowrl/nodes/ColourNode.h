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


struct ColourStop {
    float position = 0.0f;
    float colour[3] = { 0.0f, 0.0f, 0.0f };
};

// -----------------------------------------------------------------------------------------------------------------
// GRADIENT RAMP NODE
// Takes a float input and lerps between two or more picked colours

class GradientRampNode : public ImFlow::BaseNode {
    inline static int s_counter = 0;
    int m_id;

public:
    GradientRampNode() : m_id(s_counter++) {
        setTitle("Gradient Ramp");
        setStyle(EditorStyle::colourStyle());

        // Default two stops
        m_stops.push_back({ 0.0f, { 0.0f, 0.0f, 0.0f } });
        m_stops.push_back({ 1.0f, { 1.0f, 1.0f, 1.0f } });

        addIN<ShaderNode>("Input", ShaderNode{},
            [](ImFlow::Pin*, ImFlow::Pin*) { return true; });

        addOUT<ShaderNode>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> ShaderNode {
            const ShaderNode& input = getInVal<ShaderNode>("Input");

            // Coerce vec3 input to float luminance
            std::string scalar;
            if (input.type == ShaderNodeType::Vec3)
                scalar = "dot(" + input.expression +
                ", vec3(0.299, 0.587, 0.114))";
            else
                scalar = input.expression;

            // Sort stops by position for correct piecewise lerp
            std::vector<ColourStop> sorted = m_stops;
            std::sort(sorted.begin(), sorted.end(),
                [](const ColourStop& a, const ColourStop& b) {
                    return a.position < b.position;
                });

            // Clamp positions to [0,1]
            for (auto& s : sorted)
                s.position = std::max(0.0f, std::min(1.0f, s.position));

            std::string fn = "gradient_" + std::to_string(m_id);

            // Convenience lambda for building a vec3 literal
            auto col = [](const ColourStop& s) {
                return "vec3(" + std::to_string(s.colour[0]) + ","
                    + std::to_string(s.colour[1]) + ","
                    + std::to_string(s.colour[2]) + ")";
                };

            // Build GLSL function
            std::string glsl = "vec3 " + fn + "(float t) {\n";
            glsl += "    t = clamp(t, 0.0, 1.0);\n";

            // Before or at first stop
            glsl += "    if (t <= " + std::to_string(sorted.front().position)
                + ") return " + col(sorted.front()) + ";\n";

            // Between consecutive stops
            for (size_t i = 0; i + 1 < sorted.size(); i++) {
                float p0 = sorted[i].position;
                float p1 = sorted[i + 1].position;
                float range = std::max(p1 - p0, 0.0001f);

                glsl += "    if (t <= " + std::to_string(p1) + ") "
                    "return mix(" + col(sorted[i]) + ", "
                    + col(sorted[i + 1]) + ", "
                    "(t - " + std::to_string(p0) + ") / "
                    + std::to_string(range) + ");\n";
            }

            // After last stop
            glsl += "    return " + col(sorted.back()) + ";\n";
            glsl += "}\n";

            std::string expr = fn + "(clamp(" + scalar + ", 0.0, 1.0))";
            ShaderNode result(expr, glsl,
                "zz_gradient_" + std::to_string(m_id),
                ShaderNodeType::Vec3);
            result.mergeFunctions(input);
            return result;
                });
    }

    void draw() override {
        for (int i = 0; i < static_cast<int>(m_stops.size()); i++) {
            ImGui::PushID(i);

            // Delete button
            if (m_stops.size() > 2) {
                if (ImGui::SmallButton("X")) {
                    m_stops.erase(m_stops.begin() + i);
                    ImGui::PopID();
                    break;
                }
                ImGui::SameLine();
            }

            ImGui::SetNextItemWidth(60.f);
            ImGui::ColorEdit3("##c", m_stops[i].colour,
                ImGuiColorEditFlags_NoInputs |
                ImGuiColorEditFlags_PickerHueWheel);
            ImGui::SameLine();

            ImGui::SetNextItemWidth(80.f);
            ImGui::DragFloat("##p", &m_stops[i].position, 0.01f, 0.0f, 1.0f);

            ImGui::PopID();
        }

        if (ImGui::Button("+ Add Stop")) {
            // Insert at the midpoint of the largest gap between stops
            std::vector<ColourStop> sorted = m_stops;
            std::sort(sorted.begin(), sorted.end(),
                [](const ColourStop& a, const ColourStop& b) {
                    return a.position < b.position;
                });

            float bestPos = 0.5f;
            float bestGap = 0.0f;
            float blendedColour[3] = { 0.5f, 0.5f, 0.5f };

            for (size_t i = 0; i + 1 < sorted.size(); i++) {
                float gap = sorted[i + 1].position - sorted[i].position;
                if (gap > bestGap) {
                    bestGap = gap;
                    bestPos = (sorted[i].position + sorted[i + 1].position) * 0.5f;
                    // Average colour of the two bordering stops
                    for (int c = 0; c < 3; c++)
                        blendedColour[c] = (sorted[i].colour[c]
                            + sorted[i + 1].colour[c]) * 0.5f;
                }
            }

            ColourStop newStop;
            newStop.position = bestPos;
            newStop.colour[0] = blendedColour[0];
            newStop.colour[1] = blendedColour[1];
            newStop.colour[2] = blendedColour[2];
            m_stops.push_back(newStop);
        }
    }

private:
    std::vector<ColourStop> m_stops;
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