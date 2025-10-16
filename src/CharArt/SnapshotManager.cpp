//
// Created by 26798 on 2025/10/16.
//

#include "SnapshotManager.h"

bool SnapshotManager::undo(CharArtEngine &engine) {
    if (m_snapshotHistory.empty()) return false;
    auto snapshot = std::move(m_snapshotHistory.back());
    m_snapshotHistory.pop_back();
    engine.restoreSnapshot(std::move(snapshot));
    return true;
}
