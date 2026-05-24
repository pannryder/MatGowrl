#pragma once
#include "ImNodeFlow.h"
#include "NodeTypes.h"
#include "gowrllib/gowrllib.h"

class PerlinNode : public ImFlow::BaseNode {
public:
    PerlinNode() {
        setTitle("Perlin Noise");
        setStyle(ImFlow::NodeStyle::green());

        addOUT<NoiseFunc>("Output", ImFlow::PinStyle::cyan())
            ->behaviour([this]() -> NoiseFunc {
            float scale = m_scale;
            float offsetX = m_offsetX;
            float offsetY = m_offsetY;
            int   octaves = m_octaves;
            float persistence = m_persistence;
            float detail = m_detail;
            int   seed = m_seed;

            return NoiseFunc([scale, offsetX, offsetY, octaves, persistence, detail, seed]
            (float x, float y) -> float {
                    return gowrllib::Perlin::noiseFracNorm(
                        x / scale + offsetX,
                        y / scale + offsetY,
                        octaves, persistence, detail,
                        seed
                    );
                });
                });
    }

    void draw() override {
        ImGui::SetNextItemWidth(120.f);
        ImGui::SliderFloat("Scale",      &m_scale,      0.001f, 0.5f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::SliderFloat("Offset X",   &m_offsetX,    0.0f,   100.0f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::SliderFloat("Offset Y",   &m_offsetY,    0.0f,   100.0f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::SliderInt  ("Octaves",    &m_octaves,    1,      8);
        ImGui::SetNextItemWidth(120.f);
        ImGui::SliderFloat("Persistence",&m_persistence, 1.0f,   4.0f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::SliderFloat("Detail",     &m_detail,       0.1f,   0.9f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::DragInt("Seed", &m_seed, 1, 0, 99999);
    }

private:
    float m_scale      = 0.05f;
    float m_offsetX    = 0.0f;
    float m_offsetY    = 0.0f;
    int   m_octaves    = 4;
    float m_persistence = 2.0f;
    float m_detail       = 0.5f;
    int   m_seed = 0;
};