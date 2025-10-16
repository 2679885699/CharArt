//
// Created by 26798 on 2025/10/16.
//

#ifndef SNAPSHOT_H
#define SNAPSHOT_H


#include <list>
#include <memory>
#include "Entity.h"

class Snapshot {
public:
    explicit Snapshot(const std::list<std::unique_ptr<Entity>>& entities) {
        for (const auto& entity : entities) {
            m_entities.push_back(entity->clone());
        }
    }

    [[nodiscard]] const std::list<std::unique_ptr<Entity>>& entities() const {
        return m_entities;
    }

private:
    std::list<std::unique_ptr<Entity>> m_entities{};
};


#endif //SNAPSHOT_H
