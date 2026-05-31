#pragma once
#include "imgui.h"
#include "ImNodeFlow.h"

namespace EditorStyle
{
    // Primary accent (pink/magenta)
    static constexpr ImU32 Accent = IM_COL32(249, 66, 128, 255);
    // Dark background
    static constexpr ImU32 BgDark = IM_COL32(29, 3, 10, 255);
    // Mid background
    static constexpr ImU32 BgMid = IM_COL32(35, 8, 20, 240);
    // Frame background
    static constexpr ImU32 BgFrame = IM_COL32(122, 40, 78, 138);

    // --- Node header colours ---
    static constexpr ImU32 NoiseColor = IM_COL32(100, 30, 60, 255); // dark rose
    static constexpr ImU32 MathColor = IM_COL32(50, 30, 90, 255); // dark purple
    static constexpr ImU32 OutputColor = IM_COL32(140, 20, 60, 255); // deep magenta
    static constexpr ImU32 NodeBg = IM_COL32(29, 3, 10, 245); // near black, matches window bg
    static constexpr ImU32 NodeBorder = IM_COL32(109, 109, 127, 128); // matches your border colour
    static constexpr ImU32 TitleText = IM_COL32(255, 255, 255, 255);
    static constexpr ImU32 ColourColor = IM_COL32(140, 80, 160, 255); // purple

    // --- Node styles ---
    inline std::shared_ptr<ImFlow::NodeStyle> noiseStyle() {
        auto s = std::make_shared<ImFlow::NodeStyle>(
            NoiseColor,
            ImColor(255, 255, 255, 255),
            5.5f
        );
        s->bg = NodeBg;
        s->border_color = NodeBorder;
        return s;
    }

    inline std::shared_ptr<ImFlow::NodeStyle> mathStyle() {
        auto s = std::make_shared<ImFlow::NodeStyle>(
            MathColor,
            ImColor(255, 255, 255, 255),
            5.5f
        );
        s->bg = NodeBg;
        s->border_color = NodeBorder;
        return s;
    }

    inline std::shared_ptr<ImFlow::NodeStyle> outputStyle() {
        auto s = std::make_shared<ImFlow::NodeStyle>(
            OutputColor,
            ImColor(255, 255, 255, 255),
            5.5f
        );
        s->bg = NodeBg;
        s->border_color = NodeBorder;
        return s;
    }

    inline std::shared_ptr<ImFlow::NodeStyle> colourStyle() {
        auto s = std::make_shared<ImFlow::NodeStyle>(
            ColourColor,
            ImColor(255, 255, 255, 255),
            5.5f
        );
        s->bg = NodeBg;
        s->border_color = NodeBorder;
        return s;
    }

    // --- Node editor grid theme ---
    inline void applyNodeEditorTheme(ImFlow::ImNodeFlow& editor) {
        auto& style = editor.getStyle();

        // Grid background matches your window bg
        style.colors.background = IM_COL32(20, 2, 8, 255);

        // Subtle grid lines that don't compete with nodes
        style.colors.grid = IM_COL32(249, 66, 128, 20);  // faint accent tint
        style.colors.subGrid = IM_COL32(249, 66, 128, 8);

        style.grid_size = 50.0f;
        style.grid_subdivisions = 5.0f;
    }

    // --- ImGui theme (your existing theme, unchanged) ---
    inline void applyTheme() {
        ImGuiStyle& style = ImGui::GetStyle();

        style.Alpha = 1.0f;
        style.DisabledAlpha = 0.6f;
        style.WindowPadding = ImVec2(8.0f, 8.0f);
        style.WindowRounding = 5.5f;
        style.WindowBorderSize = 1.0f;
        style.WindowMinSize = ImVec2(32.0f, 32.0f);
        style.WindowTitleAlign = ImVec2(0.0f, 0.5f);
        style.WindowMenuButtonPosition = ImGuiDir_Left;
        style.ChildRounding = 0.0f;
        style.ChildBorderSize = 1.0f;
        style.PopupRounding = 0.0f;
        style.PopupBorderSize = 1.0f;
        style.FramePadding = ImVec2(4.0f, 3.0f);
        style.FrameRounding = 0.0f;
        style.FrameBorderSize = 0.0f;
        style.ItemSpacing = ImVec2(8.0f, 4.0f);
        style.ItemInnerSpacing = ImVec2(4.0f, 4.0f);
        style.CellPadding = ImVec2(4.0f, 2.0f);
        style.IndentSpacing = 21.0f;
        style.ColumnsMinSpacing = 6.0f;
        style.ScrollbarSize = 14.0f;
        style.ScrollbarRounding = 9.0f;
        style.GrabMinSize = 10.0f;
        style.GrabRounding = 0.0f;
        style.TabRounding = 4.0f;
        style.TabBorderSize = 0.0f;
        style.ColorButtonPosition = ImGuiDir_Right;
        style.ButtonTextAlign = ImVec2(0.5f, 0.5f);
        style.SelectableTextAlign = ImVec2(0.0f, 0.0f);

        style.Colors[ImGuiCol_Text] = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
        style.Colors[ImGuiCol_TextDisabled] = ImVec4(0.498f, 0.498f, 0.498f, 1.0f);
        style.Colors[ImGuiCol_WindowBg] = ImVec4(0.1158f, 0.0114f, 0.0410f, 0.94f);
        style.Colors[ImGuiCol_ChildBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
        style.Colors[ImGuiCol_PopupBg] = ImVec4(0.1115f, 0.0124f, 0.0609f, 0.94f);
        style.Colors[ImGuiCol_Border] = ImVec4(0.4274f, 0.4274f, 0.498f, 0.5f);
        style.Colors[ImGuiCol_BorderShadow] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
        style.Colors[ImGuiCol_FrameBg] = ImVec4(0.4784f, 0.1568f, 0.3059f, 0.54f);
        style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.9764f, 0.2588f, 0.5175f, 0.4f);
        style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.9764f, 0.2588f, 0.5175f, 0.67f);
        style.Colors[ImGuiCol_TitleBg] = ImVec4(0.8197f, 0.1372f, 0.4360f, 1.0f);
        style.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.4784f, 0.1568f, 0.2976f, 1.0f);
        style.Colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.0f, 0.0f, 0.0f, 0.51f);
        style.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.1372f, 0.1372f, 0.1372f, 1.0f);
        style.Colors[ImGuiCol_ScrollbarBg] = ImVec4(0.0196f, 0.0196f, 0.0196f, 0.53f);
        style.Colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.3098f, 0.3098f, 0.3098f, 1.0f);
        style.Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.4078f, 0.4078f, 0.4078f, 1.0f);
        style.Colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.5098f, 0.5098f, 0.5098f, 1.0f);
        style.Colors[ImGuiCol_CheckMark] = ImVec4(0.98f, 0.26f, 0.50f, 1.0f);
        style.Colors[ImGuiCol_SliderGrab] = ImVec4(0.88f, 0.24f, 0.42f, 1.0f);
        style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.98f, 0.26f, 0.46f, 1.0f);
        style.Colors[ImGuiCol_Button] = ImVec4(1.0f, 0.1502f, 0.5003f, 0.4f);
        style.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.9764f, 0.2588f, 0.4805f, 1.0f);
        style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.9764f, 0.0588f, 0.3896f, 1.0f);
        style.Colors[ImGuiCol_Header] = ImVec4(0.9764f, 0.2588f, 0.4805f, 0.8154f);
        style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.9764f, 0.2588f, 0.4621f, 0.8f);
        style.Colors[ImGuiCol_HeaderActive] = ImVec4(0.9764f, 0.2588f, 0.5729f, 1.0f);
        style.Colors[ImGuiCol_Separator] = ImVec4(0.498f, 0.4274f, 0.4547f, 0.5f);
        style.Colors[ImGuiCol_SeparatorHovered] = ImVec4(0.749f, 0.098f, 0.2824f, 0.78f);
        style.Colors[ImGuiCol_SeparatorActive] = ImVec4(0.749f, 0.098f, 0.4165f, 1.0f);
        style.Colors[ImGuiCol_ResizeGrip] = ImVec4(0.9764f, 0.2588f, 0.5360f, 0.2f);
        style.Colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.9764f, 0.2588f, 0.4251f, 0.67f);
        style.Colors[ImGuiCol_ResizeGripActive] = ImVec4(0.9764f, 0.2588f, 0.4990f, 0.95f);
        style.Colors[ImGuiCol_Tab] = ImVec4(0.5764f, 0.1764f, 0.3103f, 0.862f);
        style.Colors[ImGuiCol_TabHovered] = ImVec4(0.9764f, 0.2588f, 0.4066f, 0.8f);
        style.Colors[ImGuiCol_TabActive] = ImVec4(0.9141f, 0.0039f, 0.4258f, 1.0f);
        style.Colors[ImGuiCol_TabUnfocused] = ImVec4(0.0666f, 0.1019f, 0.1450f, 0.9724f);
        style.Colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.1333f, 0.2588f, 0.4235f, 1.0f);
        style.Colors[ImGuiCol_DockingPreview] = ImVec4(0.9764f, 0.2588f, 0.5175f, 0.7f);
        style.Colors[ImGuiCol_DockingEmptyBg] = ImVec4(0.1158f, 0.0114f, 0.0410f, 1.0f);
        style.Colors[ImGuiCol_PlotLines] = ImVec4(0.6078f, 0.6078f, 0.6078f, 1.0f);
        style.Colors[ImGuiCol_PlotLinesHovered] = ImVec4(1.0f, 0.4274f, 0.3490f, 1.0f);
        style.Colors[ImGuiCol_PlotHistogram] = ImVec4(0.898f, 0.698f, 0.0f, 1.0f);
        style.Colors[ImGuiCol_PlotHistogramHovered] = ImVec4(1.0f, 0.6f, 0.0f, 1.0f);
        style.Colors[ImGuiCol_TableHeaderBg] = ImVec4(0.1882f, 0.1882f, 0.2f, 1.0f);
        style.Colors[ImGuiCol_TableBorderStrong] = ImVec4(0.3098f, 0.3098f, 0.3490f, 1.0f);
        style.Colors[ImGuiCol_TableBorderLight] = ImVec4(0.2274f, 0.2274f, 0.2470f, 1.0f);
        style.Colors[ImGuiCol_TableRowBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
        style.Colors[ImGuiCol_TableRowBgAlt] = ImVec4(1.0f, 1.0f, 1.0f, 0.06f);
        style.Colors[ImGuiCol_TextSelectedBg] = ImVec4(0.9764f, 0.2588f, 0.5729f, 0.35f);
        style.Colors[ImGuiCol_DragDropTarget] = ImVec4(1.0f, 1.0f, 0.0f, 0.9f);
        style.Colors[ImGuiCol_NavHighlight] = ImVec4(0.9764f, 0.2588f, 0.6099f, 1.0f);
        style.Colors[ImGuiCol_NavWindowingHighlight] = ImVec4(1.0f, 1.0f, 1.0f, 0.7f);
        style.Colors[ImGuiCol_NavWindowingDimBg] = ImVec4(0.8f, 0.8f, 0.8f, 0.2f);
        style.Colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0.8f, 0.8f, 0.8f, 0.35f);
    }
}