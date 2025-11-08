#include <gtest/gtest.h>
#include "Snapshot.h"
#include "Line.h"
#include "Rectangle.h"
#include "Cirecle.h"
#include <list>

class SnapshotTest : public ::testing::Test {
protected:
    void SetUp() override {
        entities.push_back(std::make_unique<Line>(0, 0, 10, 10));
        entities.push_back(std::make_unique<Rectangle>(5, 5, 10, 8));
        entities.push_back(std::make_unique<Circle>(20, 20, 5));
    }

    std::list<std::unique_ptr<Entity>> entities;
};

TEST_F(SnapshotTest, ConstructorCreatesSnapshot) {
    Snapshot snapshot(entities);
    EXPECT_EQ(snapshot.entities().size(), 3);
}

TEST_F(SnapshotTest, SnapshotClonesEntities) {
    Snapshot snapshot(entities);

    auto it1 = entities.begin();
    auto it2 = snapshot.entities().begin();

    EXPECT_NE(it1->get(), it2->get());
}

TEST_F(SnapshotTest, SnapshotPreservesEntityTypes) {
    Snapshot snapshot(entities);

    const auto& snapshotEntities = snapshot.entities();
    EXPECT_EQ(snapshotEntities.size(), 3);

    auto it = snapshotEntities.begin();
    EXPECT_NE(dynamic_cast<Line*>(it->get()), nullptr);
    ++it;
    EXPECT_NE(dynamic_cast<Rectangle*>(it->get()), nullptr);
    ++it;
    EXPECT_NE(dynamic_cast<Circle*>(it->get()), nullptr);
}

TEST_F(SnapshotTest, SnapshotPreservesBoundingBoxes) {
    auto bbox1 = entities.front()->boundingBox();

    Snapshot snapshot(entities);

    auto bbox2 = snapshot.entities().front()->boundingBox();

    EXPECT_EQ(bbox1.minX, bbox2.minX);
    EXPECT_EQ(bbox1.minY, bbox2.minY);
    EXPECT_EQ(bbox1.maxX, bbox2.maxX);
    EXPECT_EQ(bbox1.maxY, bbox2.maxY);
}

TEST_F(SnapshotTest, EmptySnapshot) {
    std::list<std::unique_ptr<Entity>> emptyList;
    Snapshot snapshot(emptyList);

    EXPECT_EQ(snapshot.entities().size(), 0);
}

TEST_F(SnapshotTest, SnapshotIsIndependentOfOriginal) {
    Snapshot snapshot(entities);

    entities.front()->move(100, 100);

    auto originalBBox = entities.front()->boundingBox();
    auto snapshotBBox = snapshot.entities().front()->boundingBox();

    EXPECT_NE(originalBBox.minX, snapshotBBox.minX);
    EXPECT_NE(originalBBox.minY, snapshotBBox.minY);
}

TEST_F(SnapshotTest, SnapshotNotPreservesSelectionState) {
    entities.front()->select(true);

    Snapshot snapshot(entities);

    EXPECT_FALSE(snapshot.entities().front()->isSelected());
}

TEST_F(SnapshotTest, MultipleSnapshots) {
    Snapshot snapshot1(entities);

    entities.push_back(std::make_unique<Line>(30, 30, 40, 40));

    Snapshot snapshot2(entities);

    EXPECT_EQ(snapshot1.entities().size(), 3);
    EXPECT_EQ(snapshot2.entities().size(), 4);
}

TEST_F(SnapshotTest, SnapshotEntitiesAreConst) {
    Snapshot snapshot(entities);

    const auto& snapshotEntities = snapshot.entities();
    EXPECT_EQ(snapshotEntities.size(), 3);
}
