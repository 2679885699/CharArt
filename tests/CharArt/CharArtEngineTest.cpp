#include <gtest/gtest.h>
#include "CharArtEngine.h"
#include "Line.h"
#include "Rectangle.h"
#include "Cirecle.h"
#include "SnapshotManager.h"

class CharArtEngineTest : public ::testing::Test {
protected:
    void SetUp() override {
        engine = std::make_unique<CharArtEngine>(50, 50);
    }

    std::unique_ptr<CharArtEngine> engine;
};

TEST_F(CharArtEngineTest, ConstructorInitializesCorrectly) {
    CharArtEngine engine(30, 40);
    EXPECT_EQ(engine.buffer().size(), 40);
    EXPECT_EQ(engine.buffer()[0].size(), 30);
}

TEST_F(CharArtEngineTest, AddEntity) {
    auto line = std::make_unique<Line>(5, 5, 15, 15);
    auto* linePtr = line.get();
    engine->addEntity(std::move(line));

    EXPECT_EQ(engine->backEntity(), linePtr);
}

TEST_F(CharArtEngineTest, AddMultipleEntities) {
    engine->addEntity(std::make_unique<Line>(0, 0, 10, 10));
    engine->addEntity(std::make_unique<Rectangle>(5, 5, 10, 8));
    auto circle = std::make_unique<Circle>(20, 20, 5);
    auto* circlePtr = circle.get();
    engine->addEntity(std::move(circle));

    EXPECT_EQ(engine->backEntity(), circlePtr);
}

TEST_F(CharArtEngineTest, AddNullEntity) {
    engine->addEntity(nullptr);
    EXPECT_EQ(engine->backEntity(), nullptr);
}

TEST_F(CharArtEngineTest, RemoveEntity) {
    auto line = std::make_unique<Line>(5, 5, 15, 15);
    auto* linePtr = line.get();
    engine->addEntity(std::move(line));

    engine->removeEntity(linePtr);
    EXPECT_EQ(engine->backEntity(), nullptr);
}

TEST_F(CharArtEngineTest, RemoveNullEntity) {
    engine->addEntity(std::make_unique<Line>(5, 5, 15, 15));
    engine->removeEntity(nullptr);
    EXPECT_NE(engine->backEntity(), nullptr);
}

TEST_F(CharArtEngineTest, RemoveEntityFromMultiple) {
    auto line1 = std::make_unique<Line>(0, 0, 10, 10);
    auto* line1Ptr = line1.get();
    engine->addEntity(std::move(line1));

    auto rect = std::make_unique<Rectangle>(5, 5, 10, 8);
    auto* rectPtr = rect.get();
    engine->addEntity(std::move(rect));

    engine->removeEntity(line1Ptr);
    EXPECT_EQ(engine->backEntity(), rectPtr);
}

TEST_F(CharArtEngineTest, MoveEntity) {
    auto line = std::make_unique<Line>(5, 5, 15, 15);
    auto* linePtr = line.get();
    auto originalBBox = line->boundingBox();
    engine->addEntity(std::move(line));

    engine->moveEntity(linePtr, 10, 10);

    auto newBBox = linePtr->boundingBox();
    EXPECT_EQ(newBBox.minX, originalBBox.minX + 10);
    EXPECT_EQ(newBBox.minY, originalBBox.minY + 10);
    EXPECT_EQ(newBBox.maxX, originalBBox.maxX + 10);
    EXPECT_EQ(newBBox.maxY, originalBBox.maxY + 10);
}

TEST_F(CharArtEngineTest, MoveNullEntity) {
    engine->moveEntity(nullptr, 10, 10);
}

TEST_F(CharArtEngineTest, ResizeEntity) {
    auto rect = std::make_unique<Rectangle>(5, 5, 10, 8);
    auto* rectPtr = rect.get();
    engine->addEntity(std::move(rect));

    int result = engine->resizeEntity(rectPtr, 0, 3, 3);

    auto newBBox = rectPtr->boundingBox();
    EXPECT_EQ(newBBox.minX, 3);
    EXPECT_EQ(newBBox.minY, 3);
    EXPECT_NE(result, -1);
}

TEST_F(CharArtEngineTest, ResizeNullEntity) {
    int result = engine->resizeEntity(nullptr, 0, 5, 5);
    EXPECT_EQ(result, 0);
}

TEST_F(CharArtEngineTest, SelectEntity) {
    auto line = std::make_unique<Line>(5, 5, 15, 15);
    engine->addEntity(std::move(line));

    auto* selected = engine->select(10, 10);

    EXPECT_NE(selected, nullptr);
    EXPECT_TRUE(selected->isSelected());
}

TEST_F(CharArtEngineTest, SelectEntityReturnsTopmost) {
    engine->addEntity(std::make_unique<Rectangle>(5, 5, 20, 20));
    auto line = std::make_unique<Line>(5, 5, 15, 15);
    auto* linePtr = line.get();
    engine->addEntity(std::move(line));

    auto* selected = engine->select(10, 10);

    EXPECT_EQ(selected, linePtr);
}

TEST_F(CharArtEngineTest, SelectNoEntity) {
    engine->addEntity(std::make_unique<Line>(5, 5, 15, 15));

    auto* selected = engine->select(40, 40);

    EXPECT_EQ(selected, nullptr);
}

TEST_F(CharArtEngineTest, SelectEntityByPointer) {
    auto line = std::make_unique<Line>(5, 5, 15, 15);
    auto* linePtr = line.get();
    engine->addEntity(std::move(line));

    engine->select(linePtr);

    EXPECT_TRUE(linePtr->isSelected());
}

TEST_F(CharArtEngineTest, SelectNullEntityByPointer) {
    engine->select(nullptr);
}

TEST_F(CharArtEngineTest, DeselectAll) {
    auto line = std::make_unique<Line>(5, 5, 15, 15);
    auto* linePtr = line.get();
    engine->addEntity(std::move(line));

    auto rect = std::make_unique<Rectangle>(20, 20, 10, 8);
    auto* rectPtr = rect.get();
    engine->addEntity(std::move(rect));

    linePtr->select(true);
    rectPtr->select(true);

    engine->deselectAll();

    EXPECT_FALSE(linePtr->isSelected());
    EXPECT_FALSE(rectPtr->isSelected());
}

TEST_F(CharArtEngineTest, Update) {
    auto line = std::make_unique<Line>(5, 5, 15, 15);
    engine->addEntity(std::move(line));

    engine->update();

    const auto& buffer = engine->buffer();
    EXPECT_EQ(buffer.size(), 50);
}

TEST_F(CharArtEngineTest, Resize) {
    engine->resize(100, 100);

    const auto& buffer = engine->buffer();
    EXPECT_EQ(buffer.size(), 100);
    EXPECT_EQ(buffer[0].size(), 100);
}

TEST_F(CharArtEngineTest, CreateSnapshot) {
    engine->addEntity(std::make_unique<Line>(5, 5, 15, 15));
    engine->addEntity(std::make_unique<Rectangle>(20, 20, 10, 8));

    auto snapshot = engine->createSnapshot();

    EXPECT_EQ(snapshot->entities().size(), 2);
}

TEST_F(CharArtEngineTest, CreateSnapshotEmpty) {
    auto snapshot = engine->createSnapshot();

    EXPECT_EQ(snapshot->entities().size(), 0);
}

TEST_F(CharArtEngineTest, RestoreSnapshot) {
    engine->addEntity(std::make_unique<Line>(5, 5, 15, 15));
    engine->addEntity(std::make_unique<Rectangle>(20, 20, 10, 8));

    auto snapshot = engine->createSnapshot();

    engine->addEntity(std::make_unique<Circle>(30, 30, 5));

    engine->restoreSnapshot(std::move(snapshot));

    auto newSnapshot = engine->createSnapshot();
    EXPECT_EQ(newSnapshot->entities().size(), 2);
}

TEST_F(CharArtEngineTest, RestoreNullSnapshot) {
    engine->addEntity(std::make_unique<Line>(5, 5, 15, 15));

    engine->restoreSnapshot(nullptr);

    auto snapshot = engine->createSnapshot();
    EXPECT_EQ(snapshot->entities().size(), 1);
}

TEST_F(CharArtEngineTest, ContentReturnsCorrectData) {
    auto content = engine->content();
    EXPECT_EQ(content.size(), 0);
}

TEST_F(CharArtEngineTest, BufferReturnsCorrectData) {
    const auto& buffer = engine->buffer();
    EXPECT_EQ(buffer.size(), 50);
}

TEST_F(CharArtEngineTest, BackEntityEmptyEngine) {
    EXPECT_EQ(engine->backEntity(), nullptr);
}

TEST_F(CharArtEngineTest, UpdateAfterMoveEntity) {
    auto line = std::make_unique<Line>(5, 5, 15, 15);
    auto* linePtr = line.get();
    engine->addEntity(std::move(line));

    engine->moveEntity(linePtr, 5, 5);
    engine->update();

    auto newBBox = linePtr->boundingBox();
    EXPECT_EQ(newBBox.minX, 10);
    EXPECT_EQ(newBBox.minY, 10);
}

TEST_F(CharArtEngineTest, UpdateAfterResizeEntity) {
    auto rect = std::make_unique<Rectangle>(5, 5, 10, 8);
    auto* rectPtr = rect.get();
    engine->addEntity(std::move(rect));

    engine->resizeEntity(rectPtr, 0, 3, 3);
    engine->update();

    auto newBBox = rectPtr->boundingBox();
    EXPECT_EQ(newBBox.minX, 3);
    EXPECT_EQ(newBBox.minY, 3);
}

TEST_F(CharArtEngineTest, SnapshotManagerUndo) {
    SnapshotManager manager;

    engine->addEntity(std::make_unique<Line>(5, 5, 15, 15));
    manager.saveSnapshot(engine->createSnapshot());

    engine->addEntity(std::make_unique<Rectangle>(20, 20, 10, 8));

    manager.undo(*engine);

    auto snapshot = engine->createSnapshot();
    EXPECT_EQ(snapshot->entities().size(), 1);
}

TEST_F(CharArtEngineTest, MultipleUpdates) {
    auto line = std::make_unique<Line>(5, 5, 15, 15);
    auto* linePtr = line.get();
    engine->addEntity(std::move(line));

    engine->update();
    engine->moveEntity(linePtr, 5, 5);
    engine->update();

    auto bbox = linePtr->boundingBox();
    EXPECT_EQ(bbox.minX, 10);
}
