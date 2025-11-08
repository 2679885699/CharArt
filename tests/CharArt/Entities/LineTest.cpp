#include <gtest/gtest.h>
#include "Line.h"
#include "ASCIICanvas.h"

class LineTest : public ::testing::Test {
protected:
    void SetUp() override {
        canvas = std::make_unique<ASCIICanvas>(20, 20);
    }

    std::unique_ptr<ASCIICanvas> canvas;
};

TEST_F(LineTest, ConstructorInitializesCorrectly) {
    Line line(5, 5, 15, 5);
    auto bbox = line.boundingBox();
    EXPECT_EQ(bbox.minX, 5);
    EXPECT_EQ(bbox.maxX, 15);
    EXPECT_EQ(bbox.minY, 5);
    EXPECT_EQ(bbox.maxY, 5);
}

TEST_F(LineTest, HorizontalLineDraw) {
    Line line(5, 10, 15, 10);
    line.draw(*canvas);

    for (int x = 5; x <= 15; ++x) {
        EXPECT_EQ(canvas->pixel(x, 10), Line::HORIZONTAL_CHAR);
    }

    EXPECT_EQ(canvas->pixel(4, 10), ASCIICanvas::DEFAULT_CHAR);
    EXPECT_EQ(canvas->pixel(16, 10), ASCIICanvas::DEFAULT_CHAR);
}

TEST_F(LineTest, VerticalLineDraw) {
    Line line(10, 5, 10, 15);
    line.draw(*canvas);

    for (int y = 5; y <= 15; ++y) {
        EXPECT_EQ(canvas->pixel(10, y), Line::VERTICAL_CHAR);
    }

    EXPECT_EQ(canvas->pixel(10, 4), ASCIICanvas::DEFAULT_CHAR);
    EXPECT_EQ(canvas->pixel(10, 16), ASCIICanvas::DEFAULT_CHAR);
}

TEST_F(LineTest, DiagonalLineDraw) {
    Line line(5, 5, 10, 10);
    line.draw(*canvas);

    for (int i = 0; i <= 5; ++i) {
        char c = canvas->pixel(5 + i, 5 + i);
        EXPECT_TRUE(c == Line::DIAGONAL_CHAR2 || c == Line::DIAGONAL_CHAR1);
    }
}

TEST_F(LineTest, Clone) {
    Line line(5, 5, 15, 15);
    auto cloned = line.clone();

    EXPECT_NE(cloned.get(), &line);
    auto bbox1 = line.boundingBox();
    auto bbox2 = cloned->boundingBox();
    EXPECT_EQ(bbox1.minX, bbox2.minX);
    EXPECT_EQ(bbox1.minY, bbox2.minY);
    EXPECT_EQ(bbox1.maxX, bbox2.maxX);
    EXPECT_EQ(bbox1.maxY, bbox2.maxY);
}

TEST_F(LineTest, Move) {
    Line line(5, 5, 10, 10);
    line.move(5, 5);

    auto bbox = line.boundingBox();
    EXPECT_EQ(bbox.minX, 10);
    EXPECT_EQ(bbox.minY, 10);
    EXPECT_EQ(bbox.maxX, 15);
    EXPECT_EQ(bbox.maxY, 15);
}

TEST_F(LineTest, Contain) {
    Line line(5, 5, 15, 5);

    for (int x = 5; x <= 15; ++x) {
        EXPECT_NE(line.contain(x, 5), PointType::NotContain);
    }

    EXPECT_EQ(line.contain(5, 4), PointType::NotContain);
    EXPECT_EQ(line.contain(5, 6), PointType::NotContain);
}

TEST_F(LineTest, ControlPointIndex) {
    Line line(5, 5, 15, 5);

    EXPECT_EQ(line.controlPointIndex(5, 5), 0);
    EXPECT_EQ(line.controlPointIndex(15, 5), 1);
    EXPECT_EQ(line.controlPointIndex(10, 5), -1);
}

TEST_F(LineTest, Resize) {
    Line line(5, 5, 15, 5);
    line.resize(0, 10, 5);

    auto bbox = line.boundingBox();
    EXPECT_EQ(bbox.minX, 10);
    EXPECT_EQ(bbox.minY, 5);
    EXPECT_EQ(bbox.maxX, 15);
}

TEST_F(LineTest, DrawControlPoints) {
    Line line(5, 5, 15, 5);
    line.drawControlPoints(*canvas);

    EXPECT_EQ(canvas->pixel(5, 5), Entity::CONTROL_POINT_CHAR);
    EXPECT_EQ(canvas->pixel(15, 5), Entity::CONTROL_POINT_CHAR);
}

TEST_F(LineTest, DrawClipped) {
    Line line(5, 10, 15, 10);
    BoundingBox clipArea{7, 9, 12, 11};

    line.drawClipped(*canvas, clipArea);

    for (int x = 7; x <= 12; ++x) {
        EXPECT_EQ(canvas->pixel(x, 10), Line::HORIZONTAL_CHAR);
    }

    EXPECT_EQ(canvas->pixel(5, 10), ASCIICanvas::DEFAULT_CHAR);
    EXPECT_EQ(canvas->pixel(6, 10), ASCIICanvas::DEFAULT_CHAR);
    EXPECT_EQ(canvas->pixel(13, 10), ASCIICanvas::DEFAULT_CHAR);
    EXPECT_EQ(canvas->pixel(15, 10), ASCIICanvas::DEFAULT_CHAR);
}

TEST_F(LineTest, BoundingBox) {
    Line line(5, 10, 15, 5);
    auto bbox = line.boundingBox();

    EXPECT_EQ(bbox.minX, 5);
    EXPECT_EQ(bbox.maxX, 15);
    EXPECT_EQ(bbox.minY, 5);
    EXPECT_EQ(bbox.maxY, 10);
}

TEST_F(LineTest, SelectionState) {
    Line line(5, 5, 15, 5);

    EXPECT_FALSE(line.isSelected());

    line.select(true);
    EXPECT_TRUE(line.isSelected());

    line.select(false);
    EXPECT_FALSE(line.isSelected());
}
