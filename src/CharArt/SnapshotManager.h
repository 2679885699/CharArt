//
// Created by 26798 on 2025/10/16.
//

#ifndef SNAPSHOTMANAGER_H
#define SNAPSHOTMANAGER_H


#include "CharArtEngine.h"

class SnapshotManager {
public:
    void saveSnapshot(std::unique_ptr<Snapshot> snapshot) {
        m_snapshotHistory.push_back(std::move(snapshot));
    }

    bool undo(CharArtEngine& engine);

private:
    std::vector<std::unique_ptr<Snapshot>> m_snapshotHistory{};
};


#endif //SNAPSHOTMANAGER_H
