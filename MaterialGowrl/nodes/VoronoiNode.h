#pragma once
#include "ImNodeFlow.h"
#include "NodeTypes.h"
#include "gowrllib/gowrllib.h"

class VoronoiNode : public ImFlow::BaseNode {
public:
    VoronoiNode() {
        setTitle("Voronoi Noise");
        setStyle(ImFlow::NodeStyle::green());

        addOUT<NoiseFunc>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> NoiseFunc {
            float scale = m_scale;
            float offsetX = m_offsetX;
            float offsetY = m_offsetY;
            int   outputMode = m_outputMode;
            int   calc = m_calculation;
            int   seed = m_seed;

            return NoiseFunc([scale, offsetX, offsetY, outputMode, calc, seed]
            (float x, float y) -> float {
                    gowrllib::VoronoiOutput mode =
                        static_cast<gowrllib::VoronoiOutput>(outputMode);
                    gowrllib::VoronoiCalc distance =
                        static_cast<gowrllib::VoronoiCalc>(calc);

                    return gowrllib::Voronoi::noise(
                        x / scale + offsetX,
                        y / scale + offsetY,
                        mode,
                        distance,
                        seed
                    );
                });
                });
    }

    void draw() override {
        ImGui::SetNextItemWidth(120.f);
        ImGui::SliderFloat("Scale", &m_scale, 0.001f, 0.5f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::SliderFloat("Offset X", &m_offsetX, 0.0f, 100.0f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::SliderFloat("Offset Y", &m_offsetY, 0.0f, 100.0f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::Combo("Output", &m_outputMode, m_outputModes, IM_ARRAYSIZE(m_outputModes));
        ImGui::SetNextItemWidth(120.f);
        ImGui::Combo("Distance", &m_calculation, m_calculations, IM_ARRAYSIZE(m_calculations));
        ImGui::SetNextItemWidth(120.f);
        ImGui::DragInt("Seed", &m_seed, 1, 0, 99999);
    }

private:
    float m_scale = 0.05f;
    float m_offsetX = 0.0f;
    float m_offsetY = 0.0f;
    int   m_outputMode = 0;
    int   m_calculation = 0;
    int   m_seed = 0;

    const char* m_outputModes[4] = { "F1", "F2", "F2 - F1", "Cell ID" };
    const char* m_calculations[3] = { "Euclidean", "Manhattan", "Chebyshev" };
};