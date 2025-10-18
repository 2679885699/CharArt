//
// Created by 26798 on 2025/9/27.
//

#ifndef CHARARTENGINE_H
#define CHARARTENGINE_H


#include <list>
#include <memory>
#include "ASCIICanvas.h"
#include "Entity.h"
#include "Snapshot.h"

class CharArtEngine {
public:
    CharArtEngine(int width, int height)
        : m_canvas(width, height) {}

    [[nodiscard]] const std::vector<std::string>& buffer() const {
        return m_canvas.buffer();
    }

    [[nodiscard]] std::vector<std::string> content() const {
        return m_canvas.content();
    }

    void resize(int newWidth, int newHeight);

    void addEntity(std::unique_ptr<Entity> entity);

    void removeEntity(Entity* entity);

    void moveEntity(Entity* entity, int deltaX, int deltaY);

    int resizeEntity(Entity* entity, int controlPointIndex, int newControlPointX, int newControlPointY);

    Entity* backEntity() {
        if (m_entities.empty()) return nullptr;
        return m_entities.back().get();
    }

    Entity* select(int x, int y);

    void select(Entity* entity) {
        if (!entity) return;
        entity->select(true);
        m_dirtyAreas.push_back(entity->boundingBox());
    }

    void deselectAll();

    void update();

    [[nodiscard]] std::unique_ptr<Snapshot> createSnapshot() const {
        return std::make_unique<Snapshot>(m_entities);
    }

    void restoreSnapshot(std::unique_ptr<Snapshot> snapshot);

private:
    [[nodiscard]] std::vector<BoundingBox> mergeDirtyAreas() const;

private:
    ASCIICanvas m_canvas;
    std::list<std::unique_ptr<Entity>> m_entities{};
    std::vector<BoundingBox> m_dirtyAreas{};
};


#endif //CHARARTENGINE_H
