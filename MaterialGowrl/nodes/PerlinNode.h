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
            float lacunarity = m_lacunarity;
            float gain = m_gain;

            return NoiseFunc([scale, offsetX, offsetY, octaves, lacunarity, gain]
            (float x, float y) -> float {
                    return gowrllib::Perlin::noiseFrac(
                        x / scale + offsetX,
                        y / scale + offsetY,
                        octaves, lacunarity, gain
                    ) * 0.5f + 0.5f;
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
        ImGui::SliderFloat("Lacunarity", &m_lacunarity, 1.0f,   4.0f);
        ImGui::SetNextItemWidth(120.f);
        ImGui::SliderFloat("Gain",       &m_gain,       0.1f,   0.9f);
    }

private:
    float m_scale      = 0.05f;
    float m_offsetX    = 0.0f;
    float m_offsetY    = 0.0f;
    int   m_octaves    = 4;
    float m_lacunarity = 2.0f;
    float m_gain       = 0.5f;
};