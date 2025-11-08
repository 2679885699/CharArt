//
// Created by 26798 on 2025/9/22.
//

#ifndef CANVASWIDGET_H
#define CANVASWIDGET_H


#include <memory>
#include "CharArtEngine.h"
#include "MouseEventHandler.h"
#include "FileOperators.h"
#include "SnapshotManager.h"

class CanvasWidget {
public:
    CanvasWidget();

    void render();

    void setEntityType(EntityType type) { m_selectedEntityType = type; }

    [[nodiscard]] bool saveToClipboard();

    [[nodiscard]] bool saveToImage(const std::string& path);

private:
    void renderGrid() const;

    void renderText(const ImVec2& pos, const char* text) const;

    std::unique_ptr<Entity> createEntity(int x1, int y1, int x2, int y2);

private:
    static constexpr char FONT_PATH[] = "../res/fonts/consola.ttf";
    static constexpr float FONT_SIZE = 16.0f;

    ImVec2 m_charOffset{};
    float m_charSize{};

    CharArtEngine m_engine{80, 24};
    SnapshotManager m_snapshotManager;
    MouseEventHandler m_mouseEventHandler;
    EntityType m_selectedEntityType{EntityType::None};
    Entity* m_selectedEntity{nullptr};
    PointType m_currentPointType{PointType::NotContain};
    int m_currentControlPointIndex{-1};
};


#endif //CANVASWIDGET_H
