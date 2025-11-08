//
// Created by 26798 on 2025/9/27.
//

#include <ranges>
#include "CharArtEngine.h"

void CharArtEngine::resize(int newWidth, int newHeight) {
    m_canvas.resize(newWidth, newHeight);
}

void CharArtEngine::addEntity(std::unique_ptr<Entity> entity) {
    if (entity) {
        entity->draw(m_canvas);
        m_entities.push_back(std::move(entity));
    }
}

void CharArtEngine::removeEntity(Entity *entity) {
    if (!entity) return;
    for (auto& e : m_entities) {
        if (e.get() == entity) {
            m_dirtyAreas.push_back(e->boundingBox());
            break;
        }
    }
    m_entities.remove_if([entity](const std::unique_ptr<Entity>& e) {
        return e.get() == entity;
    });
}

void CharArtEngine::moveEntity(Entity* entity, int deltaX, int deltaY) {
    if (!entity) return;
    m_dirtyAreas.push_back(entity->boundingBox());
    entity->move(deltaX, deltaY);
    m_dirtyAreas.push_back(entity->boundingBox());
}

int CharArtEngine::resizeEntity(Entity* entity, int controlPointIndex, int newControlPointX,
                                 int newControlPointY) {
    if (!entity) return controlPointIndex;
    m_dirtyAreas.push_back(entity->boundingBox());
    int newControlPointIndex =  entity->resize(controlPointIndex, newControlPointX, newControlPointY);
    m_dirtyAreas.push_back(entity->boundingBox());
    return newControlPointIndex;
}

Entity *CharArtEngine::select(int x, int y) {
    for (auto& entity : std::ranges::reverse_view(m_entities)) {
        if (entity->contain(x, y) != PointType::NotContain) {
            entity->select(true);
            m_dirtyAreas.push_back(entity->boundingBox());
            return entity.get();
        }
    }
    return nullptr;
}

void CharArtEngine::deselectAll() {
    for (auto& entity : m_entities) {
        if (entity->isSelected()) {
            entity->select(false);
            m_dirtyAreas.push_back(entity->boundingBox());
        }
    }
}

void CharArtEngine::update() {
    auto mergedAreas = mergeDirtyAreas();
    for (const auto& area : mergedAreas) {
        m_canvas.clearArea(area.minX, area.minY, area.maxX, area.maxY);
        for (const auto& entity : m_entities) {
            if (entity->boundingBox().isIntersect(area)) {
                entity->drawClipped(m_canvas, area);
                if (entity->isSelected()) {
                    entity->drawControlPoints(m_canvas);
                }
            }
        }
    }
    m_dirtyAreas.clear();
}

std::vector<BoundingBox> CharArtEngine::mergeDirtyAreas() const {
    if (m_dirtyAreas.empty()) return {};

    std::vector<BoundingBox> mergedAreas;
    std::vector<bool> merged(m_dirtyAreas.size(), false);

    for (size_t i = 0; i < m_dirtyAreas.size(); ++i) {
        if (merged[i]) continue;

        BoundingBox currentBox = m_dirtyAreas[i];
        merged[i] = true;

        bool mergedInThisIteration;
        do {
            mergedInThisIteration = false;
            for (size_t j = 0; j < m_dirtyAreas.size(); ++j) {
                if (!merged[j] && currentBox.isIntersect(m_dirtyAreas[j])) {
                    currentBox = currentBox + m_dirtyAreas[j];
                    merged[j] = true;
                    mergedInThisIteration = true;
                }
            }
        } while (mergedInThisIteration);

        mergedAreas.push_back(currentBox);
    }

    return mergedAreas;
}

void CharArtEngine::restoreSnapshot(std::unique_ptr<Snapshot> snapshot) {
    if (!snapshot) return;
    m_entities.clear();
    for (const auto& entity : snapshot->entities()) {
        m_entities.push_back(entity->clone());
    }
    m_canvas.clear();
    for (const auto& entity : m_entities) {
        entity->draw(m_canvas);
    }
    m_dirtyAreas.clear();
}


