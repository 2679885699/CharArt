//
// Created by 26798 on 2025/9/27.
// CharArtEngine类的测试用例
//

#include "gtest/gtest.h"
#include "CharArtEngine.h"
#include "Line.h"
#include "Rectangle.h"
#include "Cirecle.h"
#include "Border.h"

class CharArtEngineTest : public ::testing::Test {
protected:
    void SetUp() override {
        engine = std::make_unique<CharArtEngine>(10, 8);
    }

    void TearDown() override {
        engine.reset();
    }

    std::unique_ptr<CharArtEngine> engine;
};

// 基本初始化测试
TEST_F(CharArtEngineTest, InitializationTest) {
    EXPECT_EQ(engine->buffer().size(), 8); // 高度
    EXPECT_EQ(engine->buffer()[0].size(), 10); // 宽度

    // 检查画布是否用默认字符初始化
    for (const auto& row : engine->buffer()) {
        for (char c : row) {
            EXPECT_EQ(c, ASCIICanvas::DEFAULT_CHAR);
        }
    }
}

// 画布调整大小测试
TEST_F(CharArtEngineTest, ResizeTest) {
    engine->resize(15, 12);

    EXPECT_EQ(engine->buffer().size(), 12);
    EXPECT_EQ(engine->buffer()[0].size(), 15);

    // 检查新画布是否用默认字符填充
    for (const auto& row : engine->buffer()) {
        for (char c : row) {
            EXPECT_EQ(c, ASCIICanvas::DEFAULT_CHAR);
        }
    }
}

// 直线绘制测试
TEST_F(CharArtEngineTest, DrawLineTest) {
    engine->draw(DrawingToolType::Line, 0, 0, 5, 0);

    const auto& buffer = engine->buffer();

    // 检查水平线是否绘制成功
    for (int x = 0; x <= 5; ++x) {
        EXPECT_EQ(buffer[0][x], Line::HORIZONTAL_CHAR) << "水平线在位置(" << x << ", 0)未正确绘制";
    }
}

// 矩形绘制测试
TEST_F(CharArtEngineTest, DrawRectangleTest) {
    engine->draw(DrawingToolType::Rectangle, 1, 1, 4, 3);

    const auto& buffer = engine->buffer();

    // 检查角落字符
    EXPECT_EQ(buffer[1][1], Rectangle::CORNER_CHAR); // 左上角
    EXPECT_EQ(buffer[1][4], Rectangle::CORNER_CHAR); // 右上角
    EXPECT_EQ(buffer[3][1], Rectangle::CORNER_CHAR); // 左下角
    EXPECT_EQ(buffer[3][4], Rectangle::CORNER_CHAR); // 右下角

    // 检查上下边框
    for (int x = 2; x <= 3; ++x) {
        EXPECT_EQ(buffer[1][x], Rectangle::HORIZONTAL_CHAR) << "上边框在位置(" << x << ", 1)未正确绘制";
        EXPECT_EQ(buffer[3][x], Rectangle::HORIZONTAL_CHAR) << "下边框在位置(" << x << ", 3)未正确绘制";
    }

    // 检查左右边框
    EXPECT_EQ(buffer[2][1], Rectangle::VERTICAL_CHAR) << "左边框在位置(1, 2)未正确绘制";
    EXPECT_EQ(buffer[2][4], Rectangle::VERTICAL_CHAR) << "右边框在位置(4, 2)未正确绘制";
}

// 圆形绘制测试
TEST_F(CharArtEngineTest, DrawCircleTest) {
    engine->draw(DrawingToolType::Circle, 5, 4, 8, 4); // 圆心在(5,4)，半径为3

    const auto& buffer = engine->buffer();

    // 检查是否绘制了圆形像素（应该有圆形字符）
    bool hasCirclePixels = false;
    for (const auto& row : buffer) {
        for (char c : row) {
            if (c == CircleTool::DRAW_CHAR) {
                hasCirclePixels = true;
                break;
            }
        }
        if (hasCirclePixels) break;
    }

    EXPECT_TRUE(hasCirclePixels) << "圆形应该绘制一些像素";
}

// 撤销功能测试
TEST_F(CharArtEngineTest, UndoTest) {
    // 绘制一条直线
    engine->draw(DrawingToolType::Line, 0, 0, 3, 0);

    // 验证直线已绘制
    const auto& bufferAfterDraw = engine->buffer();
    bool hasLinePixels = false;
    for (int x = 0; x <= 3; ++x) {
        if (bufferAfterDraw[0][x] == Line::HORIZONTAL_CHAR) {
            hasLinePixels = true;
            break;
        }
    }
    EXPECT_TRUE(hasLinePixels) << "撤销前应该有直线";

    // 撤销直线
    engine->undo();

    // 验证直线已移除
    const auto& bufferAfterUndo = engine->buffer();
    for (int x = 0; x <= 3; ++x) {
        EXPECT_EQ(bufferAfterUndo[0][x], ASCIICanvas::DEFAULT_CHAR) << "撤销后直线应该在位置(" << x << ", 0)被移除";
    }
}

// 多次操作和撤销测试
TEST_F(CharArtEngineTest, MultipleUndoTest) {
    // 绘制多个图形
    engine->draw(DrawingToolType::Line, 0, 0, 2, 0);
    engine->draw(DrawingToolType::Rectangle, 4, 2, 6, 4);

    // 撤销最后一个操作（矩形）
    engine->undo();

    const auto& buffer = engine->buffer();

    // 直线应该还在
    bool hasLinePixels = false;
    for (int x = 0; x <= 2; ++x) {
        if (buffer[0][x] == Line::HORIZONTAL_CHAR) {
            hasLinePixels = true;
            break;
        }
    }
    EXPECT_TRUE(hasLinePixels) << "撤销矩形后直线应该保留";

    // 矩形应该消失 - 检查区域应该为空
    bool hasRectPixels = false;
    for (int y = 2; y <= 4; ++y) {
        for (int x = 4; x <= 6; ++x) {
            if (buffer[y][x] != ASCIICanvas::DEFAULT_CHAR) {
                hasRectPixels = true;
                break;
            }
        }
        if (hasRectPixels) break;
    }
    EXPECT_FALSE(hasRectPixels) << "撤销后矩形应该被移除";
}

// 重绘功能测试
TEST_F(CharArtEngineTest, RedrawTest) {
    // 绘制初始直线
    engine->draw(DrawingToolType::Line, 0, 0, 2, 0);

    // 用不同参数重绘
    engine->redraw(DrawingToolType::Line, 0, 1, 4, 1);

    const auto& buffer = engine->buffer();

    // 原始直线应该消失
    for (int x = 0; x <= 2; ++x) {
        EXPECT_EQ(buffer[0][x], ASCIICanvas::DEFAULT_CHAR) << "原始直线应该在位置(" << x << ", 0)被移除";
    }

    // 新直线应该存在
    bool hasNewLine = false;
    for (int x = 0; x <= 4; ++x) {
        if (buffer[1][x] == Line::HORIZONTAL_CHAR) {
            hasNewLine = true;
            break;
        }
    }
    EXPECT_TRUE(hasNewLine) << "新直线应该被绘制";
}

// 选择测试
TEST_F(CharArtEngineTest, SelectTest) {
    // 绘制一个矩形
    engine->draw(DrawingToolType::Rectangle, 2, 2, 5, 4);

    // 通过点击选择矩形
    engine->select(2, 2); // 点击矩形

    const auto& buffer = engine->buffer();

    // 应该在选中的矩形周围绘制边框
    // 检查矩形周围的边框（带填充）
    bool hasBorderPixels = false;

    // 检查边框区域的角落（原矩形周围1像素填充）
    if (buffer[1][1] == Border::CONTROL_POINT_CHAR || buffer[1][6] == Border::CONTROL_POINT_CHAR ||
        buffer[5][1] == Border::CONTROL_POINT_CHAR || buffer[5][6] == Border::CONTROL_POINT_CHAR) {
        hasBorderPixels = true;
    }

    EXPECT_TRUE(hasBorderPixels) << "应该在选中图形周围绘制边框";
}

// 取消选择测试
TEST_F(CharArtEngineTest, DeselectTest) {
    // 绘制并选择一个矩形
    engine->draw(DrawingToolType::Rectangle, 2, 2, 5, 4);
    engine->select(3, 3);

    // 取消选择
    engine->deselect();

    const auto& buffer = engine->buffer();

    // 边框应该被移除，只保留原始矩形
    // 原始矩形的边缘应该仍然存在
    EXPECT_EQ(buffer[2][2], Rectangle::CORNER_CHAR) << "原始矩形应该保留";
    EXPECT_EQ(buffer[2][5], Rectangle::CORNER_CHAR) << "原始矩形应该保留";
    EXPECT_EQ(buffer[4][2], Rectangle::CORNER_CHAR) << "原始矩形应该保留";
    EXPECT_EQ(buffer[4][5], Rectangle::CORNER_CHAR) << "原始矩形应该保留";
}

// 边界情况测试
TEST_F(CharArtEngineTest, UndoEmptyTest) {
    // 在没有执行任何操作时尝试撤销
    engine->undo();

    // 画布应该保持不变（全部为默认字符）
    const auto& buffer = engine->buffer();
    for (const auto& row : buffer) {
        for (char c : row) {
            EXPECT_EQ(c, ASCIICanvas::DEFAULT_CHAR) << "在空画布上撤销后画布应该保持为空";
        }
    }
}

TEST_F(CharArtEngineTest, SelectEmptyCanvasTest) {
    // 在空画布上尝试选择
    engine->select(5, 5);

    // 画布应该保持不变
    const auto& buffer = engine->buffer();
    for (const auto& row : buffer) {
        for (char c : row) {
            EXPECT_EQ(c, ASCIICanvas::DEFAULT_CHAR) << "在空画布上选择后画布应该保持为空";
        }
    }
}

TEST_F(CharArtEngineTest, OutOfBoundsDrawTest) {
    // 尝试在画布边界外绘制
    engine->draw(DrawingToolType::Line, -1, -1, 15, 15);

    // 不应该崩溃且画布应该保持安全
    const auto& buffer = engine->buffer();
    EXPECT_EQ(buffer.size(), 8); // 高度不变
    EXPECT_EQ(buffer[0].size(), 10); // 宽度不变
}