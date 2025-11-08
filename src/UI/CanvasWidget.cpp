//
// Created by 26798 on 2025/9/22.
//

#include "imgui.h"
#include "imgui_internal.h"
#include "CanvasWidget.h"
#include "Line.h"
#include "Rectangle.h"
#include "Cirecle.h"

CanvasWidget::CanvasWidget() {
    ImGui::GetIO().Fonts->AddFontFromFileTTF(FONT_PATH, FONT_SIZE);

    m_mouseEventHandler.setOnDragStart([&](MouseButton button, int x, int y) {
        if (button == MouseButton::LEFT) {
            int drawX = x / static_cast<int>(m_charSize);
            int drawY = y / static_cast<int>(m_charSize);

            m_snapshotManager.saveSnapshot(m_engine.createSnapshot());
            m_currentPointType = PointType::NotContain;
            if (m_selectedEntity) {
                m_currentPointType = m_selectedEntity->contain(drawX, drawY);
            }
            switch (m_currentPointType) {
                case PointType::NotContain:
                    m_engine.addEntity(createEntity(drawX, drawY, drawX, drawY));
                    m_currentControlPointIndex = m_engine.backEntity()->controlPointIndex(drawX, drawY);
                    break;
                case PointType::ControlPoint:
                    if (m_selectedEntity) {
                        m_currentControlPointIndex = m_selectedEntity->controlPointIndex(drawX, drawY);
                    }
                    break;
                default:
                    break;
            }
        }
    });

    m_mouseEventHandler.setOnDragMove([&](MouseButton button, int startX, int startY, int lastX, int lastY,
                                          int curX, int curY) {
        (void) startX;
        (void) startY;
        if (button == MouseButton::LEFT) {
            int drawLastX = lastX / static_cast<int>(m_charSize);
            int drawLastY = lastY / static_cast<int>(m_charSize);
            int drawCurX = curX / static_cast<int>(m_charSize);
            int drawCurY = curY / static_cast<int>(m_charSize);

            switch (m_currentPointType) {
                case PointType::NotContain:
                    m_currentControlPointIndex = m_engine.resizeEntity(m_engine.backEntity(),
                                                                       m_currentControlPointIndex, drawCurX, drawCurY);
                    break;
                case PointType::ControlPoint:
                    m_currentControlPointIndex = m_engine.resizeEntity(m_selectedEntity,
                                                                       m_currentControlPointIndex, drawCurX, drawCurY);
                    break;
                case PointType::Body:
                    m_engine.moveEntity(m_selectedEntity, drawCurX - drawLastX, drawCurY - drawLastY);
                    break;
                default:
                    break;
            }
        }
    });

    m_mouseEventHandler.setOnClick([&](MouseButton button, int x, int y) {
        if (button == MouseButton::LEFT) {
            int drawX = x / static_cast<int>(m_charSize);
            int drawY = y / static_cast<int>(m_charSize);
            m_engine.deselectAll();
            m_selectedEntity = m_engine.select(drawX, drawY);
        } else if (button == MouseButton::RIGHT) {
            m_selectedEntity = nullptr;
            m_engine.deselectAll();
            m_snapshotManager.undo(m_engine);
        }
    });
}

void CanvasWidget::render() {
    if (m_charSize == 0) {
        ImVec2 charSize = ImGui::CalcTextSize("A");
        m_charSize = charSize.y;
        m_charOffset.x = (charSize.y - charSize.x) / 2.f;
        m_charOffset.y = 1.f;
    }

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));

    ImGui::BeginChild("CanvasView", ImGui::GetContentRegionAvail(), true);

    ImVec2 contentMin = ImGui::GetWindowContentRegionMin();
    ImVec2 contentMax = ImGui::GetWindowContentRegionMax();
    ImVec2 canvasSize = ImVec2(contentMax.x - contentMin.x, contentMax.y - contentMin.y);
    int cols = static_cast<int>(canvasSize.x / static_cast<float>(m_charSize));
    int rows = static_cast<int>(canvasSize.y / static_cast<float>(m_charSize));
    m_engine.resize(cols, rows);

    m_engine.update();

    m_mouseEventHandler.update();

    renderGrid();

    ImVec2 pos(ImGui::GetCursorScreenPos());
    pos.x += m_charOffset.x;
    pos.y += m_charOffset.y;
    for (const auto& line : m_engine.buffer()) {
        renderText(pos, line.c_str());
        pos.y += static_cast<float>(m_charSize);
    }

    ImGui::EndChild();
    ImGui::PopStyleVar();
}

bool CanvasWidget::saveToClipboard() {
    m_engine.deselectAll();
    m_engine.update();
    int res = FileOperators::saveToClipboard(m_engine.content());
    m_engine.select(m_selectedEntity);
    m_engine.update();
    return res;
}

bool CanvasWidget::saveToImage(const std::string &path) {
    m_engine.deselectAll();
    m_engine.update();
    FileOperators::ImageConfig imageConfig{
        .fontConfig = {
            .fontPath = FONT_PATH,
            .fontSize = FONT_SIZE
        },
        .illegalCharWidth = static_cast<int>(m_charSize),
        .marginX = static_cast<int>(m_charOffset.x),
        .marginY = 0,
        .paddingX = static_cast<int>(m_charOffset.x * 2.f),
        .paddingY = 0,
        .bgColor = {255, 255, 255},
        .fgColor = {0, 0, 0}
    };
    int res = FileOperators::saveToImage(path, m_engine.content(), imageConfig);
    m_engine.select(m_selectedEntity);
    m_engine.update();
    return res;
}

void CanvasWidget::renderGrid() const {
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    if (window->SkipItems)
        return;

    ImDrawList* drawList = ImGui::GetWindowDrawList();

    ImVec2 winPos = ImGui::GetWindowPos();
    ImVec2 contentMin = ImGui::GetWindowContentRegionMin();
    ImVec2 contentMax = ImGui::GetWindowContentRegionMax();
    ImVec2 canvasPos = ImVec2(winPos.x + contentMin.x, winPos.y + contentMin.y);
    ImVec2 canvasSize = ImVec2(contentMax.x - contentMin.x, contentMax.y - contentMin.y);
    ImU32 gridColor = IM_COL32(200, 200, 200, 80);

    int rows = static_cast<int>(canvasSize.y / static_cast<float>(m_charSize));
    int cols = static_cast<int>(canvasSize.x / static_cast<float>(m_charSize));
    for (int x = 0; x <= cols; x++) {
        float xPos = canvasPos.x + static_cast<float>(x) * m_charSize;
        drawList->AddLine(ImVec2(xPos, canvasPos.y), ImVec2(xPos, canvasPos.y + canvasSize.y), gridColor);
    }
    for (int y = 0; y <= rows; y++) {
        float yPos = canvasPos.y + static_cast<float>(y) * m_charSize;
        drawList->AddLine(ImVec2(canvasPos.x, yPos), ImVec2(canvasPos.x + canvasSize.x, yPos), gridColor);
    }
}

void CanvasWidget::renderText(const ImVec2& pos, const char* text) const {
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    if (window->SkipItems)
        return;

    ImGuiContext& g = *GImGui;
    ImFont* font = g.Font;
    float fontSize = g.FontSize;

    ImVec2 curPos = pos;
    const char *c = text;

    while (*c) {
        window->DrawList->AddText(font, fontSize, curPos, ImGui::GetColorU32(ImGuiCol_Text), c, c + 1);
        c++;
        curPos.x += m_charSize;
    }
}

std::unique_ptr<Entity> CanvasWidget::createEntity(int x1, int y1, int x2, int y2) {
    switch (m_selectedEntityType) {
        case EntityType::Line:
            return std::make_unique<Line>(x1, y1, x2, y2);
        case EntityType::Rectangle:
            return std::make_unique<Rectangle>(
                std::min(x1, x2), std::min(y1, y2), std::abs(x1 - x2) + 1, std::abs(y1 - y2) + 1);
        case EntityType::Circle:
            return std::make_unique<Circle>(
                x1, y1, static_cast<int>(std::sqrt(std::pow(x2 - x1, 2) + std::pow(y2 - y1, 2))));
        default:
            return nullptr;
    }
}
