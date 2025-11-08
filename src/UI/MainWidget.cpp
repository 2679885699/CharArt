//
// Created by 26798 on 2025/9/21.
//

#include <iostream>
#include "imgui.h"
#include "MainWidget.h"

MainWidget::MainWidget() {
    ImVec2 buttonSize = ImVec2(150, 0);
    (void) m_toolGroup.addButton("Select", buttonSize, [this]() { m_canvasWidget.setEntityType(EntityType::None); });
    (void) m_toolGroup.addButton("Line", buttonSize, [this]() { m_canvasWidget.setEntityType(EntityType::Line); });
    (void) m_toolGroup.addButton("Rectangle", buttonSize, [this]() { m_canvasWidget.setEntityType(EntityType::Rectangle); });
    (void) m_toolGroup.addButton("Circle", buttonSize, [this]() { m_canvasWidget.setEntityType(EntityType::Circle); });
    m_toolGroup.checkButton(0);
    m_saveImageFileDialog.setOnConfirmCallback([this](const std::string& path) {
        if (m_canvasWidget.saveToImage(path)) {
            std::cout << "Saved as image successfully." << std::endl;
        } else {
            std::cout << "Failed to save as image." << std::endl;
        }
    });
}

void MainWidget::render() {
    ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoTitleBar |           // 无标题栏（关键：去掉拖动区域）
        ImGuiWindowFlags_NoMove |               // 禁止移动（双重保险）
        ImGuiWindowFlags_NoResize |             // 禁止缩放
        ImGuiWindowFlags_NoScrollbar |          // 无滚动条
        ImGuiWindowFlags_NoSavedSettings |      // 不保存状态
        ImGuiWindowFlags_NoBringToFrontOnFocus; // 聚焦时不置顶（避免闪烁）

    ImGui::Begin("Chart Art", nullptr, flags);

    ImGui::BeginChild("ButtonsBar", ImVec2(330, 0), true);
    if (ImGui::Button("Save to clipboard", ImVec2(310, 0))) {
        if (m_canvasWidget.saveToClipboard()) {
            std::cout << "Saved to clipboard successfully." << std::endl;
        } else {
            std::cout << "Failed to save to clipboard." << std::endl;
        }
    }
    if (ImGui::Button("Save as image", ImVec2(310, 0))) {
        m_saveImageFileDialog.open();
    }
    ImGui::Separator();
    m_toolGroup.render();

    ImGui::EndChild();

    ImGui::SameLine();

    m_canvasWidget.render();

    ImGui::End();

    m_saveImageFileDialog.render();
}
