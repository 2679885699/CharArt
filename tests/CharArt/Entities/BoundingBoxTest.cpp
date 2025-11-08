#include <gtest/gtest.h>
#include "Entity.h"

class BoundingBoxTest : public ::testing::Test {
};

TEST_F(BoundingBoxTest, Addition) {
    BoundingBox box1{0, 0, 10, 10};
    BoundingBox box2{5, 5, 15, 15};

    BoundingBox result = box1 + box2;

    EXPECT_EQ(result.minX, 0);
    EXPECT_EQ(result.minY, 0);
    EXPECT_EQ(result.maxX, 15);
    EXPECT_EQ(result.maxY, 15);
}

TEST_F(BoundingBoxTest, AdditionDisjoint) {
    BoundingBox box1{0, 0, 5, 5};
    BoundingBox box2{10, 10, 15, 15};

    BoundingBox result = box1 + box2;

    EXPECT_EQ(result.minX, 0);
    EXPECT_EQ(result.minY, 0);
    EXPECT_EQ(result.maxX, 15);
    EXPECT_EQ(result.maxY, 15);
}

TEST_F(BoundingBoxTest, AdditionContained) {
    BoundingBox box1{0, 0, 20, 20};
    BoundingBox box2{5, 5, 15, 15};

    BoundingBox result = box1 + box2;

    EXPECT_EQ(result.minX, 0);
    EXPECT_EQ(result.minY, 0);
    EXPECT_EQ(result.maxX, 20);
    EXPECT_EQ(result.maxY, 20);
}

TEST_F(BoundingBoxTest, IsIntersectTrue) {
    BoundingBox box1{0, 0, 10, 10};
    BoundingBox box2{5, 5, 15, 15};

    EXPECT_TRUE(box1.isIntersect(box2));
    EXPECT_TRUE(box2.isIntersect(box1));
}

TEST_F(BoundingBoxTest, IsIntersectFalse) {
    BoundingBox box1{0, 0, 5, 5};
    BoundingBox box2{10, 10, 15, 15};

    EXPECT_FALSE(box1.isIntersect(box2));
    EXPECT_FALSE(box2.isIntersect(box1));
}

TEST_F(BoundingBoxTest, IsIntersectEdgeTouching) {
    BoundingBox box1{0, 0, 5, 5};
    BoundingBox box2{5, 5, 10, 10};

    EXPECT_TRUE(box1.isIntersect(box2));
    EXPECT_TRUE(box2.isIntersect(box1));
}

TEST_F(BoundingBoxTest, IsIntersectEdgeNotTouching) {
    BoundingBox box1{0, 0, 5, 5};
    BoundingBox box2{6, 6, 10, 10};

    EXPECT_FALSE(box1.isIntersect(box2));
    EXPECT_FALSE(box2.isIntersect(box1));
}

TEST_F(BoundingBoxTest, IsIntersectContained) {
    BoundingBox box1{0, 0, 20, 20};
    BoundingBox box2{5, 5, 15, 15};

    EXPECT_TRUE(box1.isIntersect(box2));
    EXPECT_TRUE(box2.isIntersect(box1));
}

TEST_F(BoundingBoxTest, IsIntersectIdentical) {
    BoundingBox box1{5, 5, 10, 10};
    BoundingBox box2{5, 5, 10, 10};

    EXPECT_TRUE(box1.isIntersect(box2));
}

TEST_F(BoundingBoxTest, IsIntersectPartialOverlapHorizontal) {
    BoundingBox box1{0, 0, 10, 10};
    BoundingBox box2{5, -5, 15, 5};

    EXPECT_TRUE(box1.isIntersect(box2));
}

TEST_F(BoundingBoxTest, IsIntersectPartialOverlapVertical) {
    BoundingBox box1{0, 0, 10, 10};
    BoundingBox box2{-5, 5, 5, 15};

    EXPECT_TRUE(box1.isIntersect(box2));
}

TEST_F(BoundingBoxTest, IsIntersectNoOverlapLeft) {
    BoundingBox box1{10, 0, 20, 10};
    BoundingBox box2{0, 0, 9, 10};

    EXPECT_FALSE(box1.isIntersect(box2));
}

TEST_F(BoundingBoxTest, IsIntersectNoOverlapRight) {
    BoundingBox box1{0, 0, 10, 10};
    BoundingBox box2{11, 0, 20, 10};

    EXPECT_FALSE(box1.isIntersect(box2));
}

TEST_F(BoundingBoxTest, IsIntersectNoOverlapAbove) {
    BoundingBox box1{0, 10, 10, 20};
    BoundingBox box2{0, 0, 10, 9};

    EXPECT_FALSE(box1.isIntersect(box2));
}

TEST_F(BoundingBoxTest, IsIntersectNoOverlapBelow) {
    BoundingBox box1{0, 0, 10, 10};
    BoundingBox box2{0, 11, 10, 20};

    EXPECT_FALSE(box1.isIntersect(box2));
}

TEST_F(BoundingBoxTest, NegativeCoordinates) {
    BoundingBox box1{-10, -10, 0, 0};
    BoundingBox box2{-5, -5, 5, 5};

    EXPECT_TRUE(box1.isIntersect(box2));

    BoundingBox result = box1 + box2;
    EXPECT_EQ(result.minX, -10);
    EXPECT_EQ(result.minY, -10);
    EXPECT_EQ(result.maxX, 5);
    EXPECT_EQ(result.maxY, 5);
}

TEST_F(BoundingBoxTest, ZeroSizeBoundingBox) {
    BoundingBox box1{5, 5, 5, 5};
    BoundingBox box2{0, 0, 10, 10};

    EXPECT_TRUE(box1.isIntersect(box2));
}

TEST_F(BoundingBoxTest, AdditionMultiple) {
    BoundingBox box1{0, 0, 5, 5};
    BoundingBox box2{5, 5, 10, 10};
    BoundingBox box3{10, 10, 15, 15};

    BoundingBox result = box1 + box2 + box3;

    EXPECT_EQ(result.minX, 0);
    EXPECT_EQ(result.minY, 0);
    EXPECT_EQ(result.maxX, 15);
    EXPECT_EQ(result.maxY, 15);
}
