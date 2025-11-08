#include <gtest/gtest.h>
#include "Rectangle.h"
#include "ASCIICanvas.h"

class RectangleTest : public ::testing::Test {
protected:
    void SetUp() override {
        canvas = std::make_unique<ASCIICanvas>(30, 30);
    }

    std::unique_ptr<ASCIICanvas> canvas;
};

TEST_F(RectangleTest, ConstructorInitializesCorrectly) {
    Rectangle rect(5, 5, 10, 8);
    auto bbox = rect.boundingBox();
    EXPECT_EQ(bbox.minX, 5);
    EXPECT_EQ(bbox.minY, 5);
    EXPECT_EQ(bbox.maxX, 14);
    EXPECT_EQ(bbox.maxY, 12);
}

TEST_F(RectangleTest, DrawRectangle) {
    Rectangle rect(5, 5, 10, 8);
    rect.draw(*canvas);

    EXPECT_EQ(canvas->pixel(5, 5), Rectangle::CORNER_CHAR);
    EXPECT_EQ(canvas->pixel(14, 5), Rectangle::CORNER_CHAR);
    EXPECT_EQ(canvas->pixel(5, 12), Rectangle::CORNER_CHAR);
    EXPECT_EQ(canvas->pixel(14, 12), Rectangle::CORNER_CHAR);

    for (int x = 6; x < 14; ++x) {
        EXPECT_EQ(canvas->pixel(x, 5), Rectangle::HORIZONTAL_CHAR);
        EXPECT_EQ(canvas->pixel(x, 12), Rectangle::HORIZONTAL_CHAR);
    }

    for (int y = 6; y < 12; ++y) {
        EXPECT_EQ(canvas->pixel(5, y), Rectangle::VERTICAL_CHAR);
        EXPECT_EQ(canvas->pixel(14, y), Rectangle::VERTICAL_CHAR);
    }

    for (int y = 6; y < 12; ++y) {
        for (int x = 6; x < 14; ++x) {
            EXPECT_EQ(canvas->pixel(x, y), ASCIICanvas::DEFAULT_CHAR);
        }
    }
}

TEST_F(RectangleTest, Clone) {
    Rectangle rect(5, 5, 10, 8);
    auto cloned = rect.clone();

    EXPECT_NE(cloned.get(), &rect);
    auto bbox1 = rect.boundingBox();
    auto bbox2 = cloned->boundingBox();
    EXPECT_EQ(bbox1.minX, bbox2.minX);
    EXPECT_EQ(bbox1.minY, bbox2.minY);
    EXPECT_EQ(bbox1.maxX, bbox2.maxX);
    EXPECT_EQ(bbox1.maxY, bbox2.maxY);
}

TEST_F(RectangleTest, Move) {
    Rectangle rect(5, 5, 10, 8);
    rect.move(3, 4);

    auto bbox = rect.boundingBox();
    EXPECT_EQ(bbox.minX, 8);
    EXPECT_EQ(bbox.minY, 9);
    EXPECT_EQ(bbox.maxX, 17);
    EXPECT_EQ(bbox.maxY, 16);
}

TEST_F(RectangleTest, ContainBody) {
    Rectangle rect(5, 5, 10, 8);

    EXPECT_NE(rect.contain(5, 5), PointType::NotContain);
    EXPECT_NE(rect.contain(14, 5), PointType::NotContain);
    EXPECT_NE(rect.contain(5, 12), PointType::NotContain);
    EXPECT_NE(rect.contain(14, 12), PointType::NotContain);
    EXPECT_NE(rect.contain(10, 5), PointType::NotContain);
    EXPECT_NE(rect.contain(5, 8), PointType::NotContain);
}

TEST_F(RectangleTest, NotContain) {
    Rectangle rect(5, 5, 10, 8);

    EXPECT_EQ(rect.contain(4, 5), PointType::NotContain);
    EXPECT_EQ(rect.contain(15, 5), PointType::NotContain);
    EXPECT_EQ(rect.contain(5, 4), PointType::NotContain);
    EXPECT_EQ(rect.contain(5, 13), PointType::NotContain);
    EXPECT_EQ(rect.contain(10, 10), PointType::NotContain);
}

TEST_F(RectangleTest, ControlPointIndex) {
    Rectangle rect(5, 5, 10, 8);

    EXPECT_EQ(rect.controlPointIndex(5, 5), 0);
    EXPECT_EQ(rect.controlPointIndex(14, 5), 1);
    EXPECT_EQ(rect.controlPointIndex(5, 12), 2);
    EXPECT_EQ(rect.controlPointIndex(14, 12), 3);
    EXPECT_EQ(rect.controlPointIndex(10, 10), -1);
}

TEST_F(RectangleTest, ResizeFromTopLeft) {
    Rectangle rect(5, 5, 10, 8);
    rect.resize(0, 3, 3);

    auto bbox = rect.boundingBox();
    EXPECT_EQ(bbox.minX, 3);
    EXPECT_EQ(bbox.minY, 3);
}

TEST_F(RectangleTest, ResizeFromTopRight) {
    Rectangle rect(5, 5, 10, 8);
    rect.resize(1, 20, 3);

    auto bbox = rect.boundingBox();
    EXPECT_EQ(bbox.maxX, 20);
    EXPECT_EQ(bbox.minY, 3);
}

TEST_F(RectangleTest, ResizeFromBottomRight) {
    Rectangle rect(5, 5, 10, 8);
    rect.resize(2, 20, 20);

    auto bbox = rect.boundingBox();
    EXPECT_EQ(bbox.maxX, 20);
    EXPECT_EQ(bbox.maxY, 20);
}

TEST_F(RectangleTest, ResizeFromBottomLeft) {
    Rectangle rect(5, 5, 10, 8);
    rect.resize(3, 3, 20);

    auto bbox = rect.boundingBox();
    EXPECT_EQ(bbox.minX, 3);
    EXPECT_EQ(bbox.maxY, 20);
}

TEST_F(RectangleTest, DrawControlPoints) {
    Rectangle rect(5, 5, 10, 8);
    rect.drawControlPoints(*canvas);

    EXPECT_EQ(canvas->pixel(5, 5), Entity::CONTROL_POINT_CHAR);
    EXPECT_EQ(canvas->pixel(14, 5), Entity::CONTROL_POINT_CHAR);
    EXPECT_EQ(canvas->pixel(14, 12), Entity::CONTROL_POINT_CHAR);
    EXPECT_EQ(canvas->pixel(5, 12), Entity::CONTROL_POINT_CHAR);
}

TEST_F(RectangleTest, DrawClipped) {
    Rectangle rect(5, 5, 10, 8);
    BoundingBox clipArea{7, 7, 12, 10};

    rect.drawClipped(*canvas, clipArea);

    for (int x = 7; x <= 12; ++x) {
        EXPECT_EQ(canvas->pixel(x, 5), ASCIICanvas::DEFAULT_CHAR);
    }

    EXPECT_EQ(canvas->pixel(6, 5), ASCIICanvas::DEFAULT_CHAR);
    EXPECT_EQ(canvas->pixel(13, 5), ASCIICanvas::DEFAULT_CHAR);
}

TEST_F(RectangleTest, BoundingBox) {
    Rectangle rect(5, 5, 10, 8);
    auto bbox = rect.boundingBox();

    EXPECT_EQ(bbox.minX, 5);
    EXPECT_EQ(bbox.minY, 5);
    EXPECT_EQ(bbox.maxX, 14);
    EXPECT_EQ(bbox.maxY, 12);
}

TEST_F(RectangleTest, SelectionState) {
    Rectangle rect(5, 5, 10, 8);

    EXPECT_FALSE(rect.isSelected());

    rect.select(true);
    EXPECT_TRUE(rect.isSelected());

    rect.select(false);
    EXPECT_FALSE(rect.isSelected());
}

TEST_F(RectangleTest, SmallRectangle) {
    Rectangle rect(5, 5, 1, 1);
    rect.draw(*canvas);

    EXPECT_EQ(canvas->pixel(5, 5), Rectangle::CORNER_CHAR);
}
