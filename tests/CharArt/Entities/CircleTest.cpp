#include <gtest/gtest.h>
#include "Cirecle.h"
#include "ASCIICanvas.h"

class CircleTest : public ::testing::Test {
protected:
    void SetUp() override {
        canvas = std::make_unique<ASCIICanvas>(50, 50);
    }

    std::unique_ptr<ASCIICanvas> canvas;
};

TEST_F(CircleTest, ConstructorInitializesCorrectly) {
    Circle circle(20, 20, 5);
    auto bbox = circle.boundingBox();

    EXPECT_EQ(bbox.minX, 15);
    EXPECT_EQ(bbox.maxX, 25);
    EXPECT_EQ(bbox.minY, 15);
    EXPECT_EQ(bbox.maxY, 25);
}

TEST_F(CircleTest, DrawCircle) {
    Circle circle(20, 20, 5);
    circle.draw(*canvas);

    int pixelCount = 0;
    for (int y = 15; y <= 25; ++y) {
        for (int x = 15; x <= 25; ++x) {
            if (canvas->pixel(x, y) == Circle::DRAW_CHAR) {
                pixelCount++;
            }
        }
    }

    EXPECT_GT(pixelCount, 0);
}

TEST_F(CircleTest, SmallCircle) {
    Circle circle(20, 20, 1);
    circle.draw(*canvas);

    int pixelCount = 0;
    for (int y = 19; y <= 21; ++y) {
        for (int x = 19; x <= 21; ++x) {
            if (canvas->pixel(x, y) == Circle::DRAW_CHAR) {
                pixelCount++;
            }
        }
    }

    EXPECT_GT(pixelCount, 0);
}

TEST_F(CircleTest, ZeroRadiusCircle) {
    Circle circle(20, 20, 0);
    circle.draw(*canvas);

    EXPECT_EQ(canvas->pixel(20, 20), Circle::DRAW_CHAR);
}

TEST_F(CircleTest, Clone) {
    Circle circle(20, 20, 5);
    auto cloned = circle.clone();

    EXPECT_NE(cloned.get(), &circle);
    auto bbox1 = circle.boundingBox();
    auto bbox2 = cloned->boundingBox();
    EXPECT_EQ(bbox1.minX, bbox2.minX);
    EXPECT_EQ(bbox1.minY, bbox2.minY);
    EXPECT_EQ(bbox1.maxX, bbox2.maxX);
    EXPECT_EQ(bbox1.maxY, bbox2.maxY);
}

TEST_F(CircleTest, Move) {
    Circle circle(20, 20, 5);
    circle.move(10, 10);

    auto bbox = circle.boundingBox();
    EXPECT_EQ(bbox.minX, 25);
    EXPECT_EQ(bbox.maxX, 35);
    EXPECT_EQ(bbox.minY, 25);
    EXPECT_EQ(bbox.maxY, 35);
}

TEST_F(CircleTest, ContainCenter) {
    Circle circle(20, 20, 5);

    auto pointType = circle.contain(20, 20);
    EXPECT_EQ(pointType, PointType::NotContain);
}

TEST_F(CircleTest, NotContain) {
    Circle circle(20, 20, 5);

    EXPECT_EQ(circle.contain(10, 10), PointType::NotContain);
    EXPECT_EQ(circle.contain(30, 30), PointType::NotContain);
    EXPECT_EQ(circle.contain(40, 40), PointType::NotContain);
}

TEST_F(CircleTest, ControlPointDetection) {
    Circle circle(20, 20, 5);

    int controlPointIndex = circle.controlPointIndex(20, 25);
    EXPECT_NE(controlPointIndex, -1);
}

TEST_F(CircleTest, Resize) {
    Circle circle(20, 20, 5);
    circle.resize(0, 30, 20);

    auto bbox = circle.boundingBox();
    int newRadius = (bbox.maxY - bbox.minY) / 2;
    EXPECT_EQ(newRadius, 10);
}

TEST_F(CircleTest, ResizeToZero) {
    Circle circle(20, 20, 5);
    int result = circle.resize(0, 20, 20);

    EXPECT_NE(result, -1);
}

TEST_F(CircleTest, DrawControlPoints) {
    Circle circle(20, 20, 5);
    circle.drawControlPoints(*canvas);

    int controlPointCount = 0;
    for (int y = 0; y < canvas->height(); ++y) {
        for (int x = 0; x < canvas->width(); ++x) {
            if (canvas->pixel(x, y) == Entity::CONTROL_POINT_CHAR) {
                controlPointCount++;
            }
        }
    }

    EXPECT_GT(controlPointCount, 0);
}

TEST_F(CircleTest, DrawClipped) {
    Circle circle(20, 20, 5);
    BoundingBox clipArea{15, 15, 22, 22};

    circle.drawClipped(*canvas, clipArea);

    int pixelCount = 0;
    for (int y = 15; y <= 22; ++y) {
        for (int x = 15; x <= 22; ++x) {
            if (canvas->pixel(x, y) == Circle::DRAW_CHAR) {
                pixelCount++;
            }
        }
    }

    EXPECT_GT(pixelCount, 0);

    for (int y = 0; y < 15; ++y) {
        for (int x = 0; x < canvas->width(); ++x) {
            EXPECT_NE(canvas->pixel(x, y), Circle::DRAW_CHAR);
        }
    }
}

TEST_F(CircleTest, BoundingBox) {
    Circle circle(25, 25, 10);
    auto bbox = circle.boundingBox();

    EXPECT_EQ(bbox.minX, 15);
    EXPECT_EQ(bbox.maxX, 35);
    EXPECT_EQ(bbox.minY, 15);
    EXPECT_EQ(bbox.maxY, 35);
}

TEST_F(CircleTest, SelectionState) {
    Circle circle(20, 20, 5);

    EXPECT_FALSE(circle.isSelected());

    circle.select(true);
    EXPECT_TRUE(circle.isSelected());

    circle.select(false);
    EXPECT_FALSE(circle.isSelected());
}

TEST_F(CircleTest, LargeCircle) {
    Circle circle(25, 25, 15);
    circle.draw(*canvas);

    auto bbox = circle.boundingBox();
    EXPECT_EQ(bbox.minX, 10);
    EXPECT_EQ(bbox.maxX, 40);
    EXPECT_EQ(bbox.minY, 10);
    EXPECT_EQ(bbox.maxY, 40);

    int pixelCount = 0;
    for (int y = bbox.minY; y <= bbox.maxY; ++y) {
        for (int x = bbox.minX; x <= bbox.maxX; ++x) {
            if (canvas->pixel(x, y) == Circle::DRAW_CHAR) {
                pixelCount++;
            }
        }
    }

    EXPECT_GT(pixelCount, 50);
}
