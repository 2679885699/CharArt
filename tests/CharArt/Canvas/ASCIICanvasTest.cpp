#include <gtest/gtest.h>
#include "ASCIICanvas.h"

class ASCIICanvasTest : public ::testing::Test {
protected:
    void SetUp() override {
        canvas = std::make_unique<ASCIICanvas>(10, 10);
    }

    std::unique_ptr<ASCIICanvas> canvas;
};

TEST_F(ASCIICanvasTest, ConstructorInitializesCorrectly) {
    EXPECT_EQ(canvas->width(), 10);
    EXPECT_EQ(canvas->height(), 10);
    EXPECT_EQ(canvas->buffer().size(), 10);
    for (const auto& line : canvas->buffer()) {
        EXPECT_EQ(line.length(), 10);
        for (char c : line) {
            EXPECT_EQ(c, ASCIICanvas::DEFAULT_CHAR);
        }
    }
}

TEST_F(ASCIICanvasTest, SetAndGetPixel) {
    canvas->setPixel(5, 5, 'X');
    EXPECT_EQ(canvas->pixel(5, 5), 'X');
}

TEST_F(ASCIICanvasTest, SetPixelOutOfBounds) {
    canvas->setPixel(-1, 5, 'X');
    canvas->setPixel(5, -1, 'X');
    canvas->setPixel(15, 5, 'X');
    canvas->setPixel(5, 15, 'X');

    for (int y = 0; y < canvas->height(); ++y) {
        for (int x = 0; x < canvas->width(); ++x) {
            EXPECT_EQ(canvas->pixel(x, y), ASCIICanvas::DEFAULT_CHAR);
        }
    }
}

TEST_F(ASCIICanvasTest, GetPixelOutOfBounds) {
    EXPECT_EQ(canvas->pixel(-1, 5), ASCIICanvas::DEFAULT_CHAR);
    EXPECT_EQ(canvas->pixel(5, -1), ASCIICanvas::DEFAULT_CHAR);
    EXPECT_EQ(canvas->pixel(15, 5), ASCIICanvas::DEFAULT_CHAR);
    EXPECT_EQ(canvas->pixel(5, 15), ASCIICanvas::DEFAULT_CHAR);
}

TEST_F(ASCIICanvasTest, ResetPixel) {
    canvas->setPixel(5, 5, 'X');
    EXPECT_EQ(canvas->pixel(5, 5), 'X');

    canvas->resetPixel(5, 5);
    EXPECT_EQ(canvas->pixel(5, 5), ASCIICanvas::DEFAULT_CHAR);
}

TEST_F(ASCIICanvasTest, Clear) {
    canvas->setPixel(0, 0, 'A');
    canvas->setPixel(5, 5, 'B');
    canvas->setPixel(9, 9, 'C');

    canvas->clear();

    for (int y = 0; y < canvas->height(); ++y) {
        for (int x = 0; x < canvas->width(); ++x) {
            EXPECT_EQ(canvas->pixel(x, y), ASCIICanvas::DEFAULT_CHAR);
        }
    }
}

TEST_F(ASCIICanvasTest, ClearArea) {
    for (int y = 0; y < canvas->height(); ++y) {
        for (int x = 0; x < canvas->width(); ++x) {
            canvas->setPixel(x, y, 'X');
        }
    }

    canvas->clearArea(2, 2, 7, 7);

    for (int y = 2; y <= 7; ++y) {
        for (int x = 2; x <= 7; ++x) {
            EXPECT_EQ(canvas->pixel(x, y), ASCIICanvas::DEFAULT_CHAR);
        }
    }

    EXPECT_EQ(canvas->pixel(0, 0), 'X');
    EXPECT_EQ(canvas->pixel(9, 9), 'X');
    EXPECT_EQ(canvas->pixel(1, 1), 'X');
    EXPECT_EQ(canvas->pixel(8, 8), 'X');
}

TEST_F(ASCIICanvasTest, Resize) {
    canvas->setPixel(5, 5, 'X');
    canvas->resize(20, 20);

    EXPECT_EQ(canvas->width(), 20);
    EXPECT_EQ(canvas->height(), 20);
    EXPECT_EQ(canvas->pixel(5, 5), 'X');

    for (int y = 10; y < 20; ++y) {
        for (int x = 10; x < 20; ++x) {
            EXPECT_EQ(canvas->pixel(x, y), ASCIICanvas::DEFAULT_CHAR);
        }
    }
}

TEST_F(ASCIICanvasTest, ResizeSmallerKeepsValidPixels) {
    canvas->setPixel(3, 3, 'A');
    canvas->setPixel(8, 8, 'B');

    canvas->resize(5, 5);

    EXPECT_EQ(canvas->width(), 5);
    EXPECT_EQ(canvas->height(), 5);
    EXPECT_EQ(canvas->pixel(3, 3), 'A');
}

TEST_F(ASCIICanvasTest, Content) {
    canvas->setPixel(0, 0, 'A');
    canvas->setPixel(1, 1, 'B');

    auto content = canvas->content();
    EXPECT_EQ(content.size(), 2);
    EXPECT_EQ(content[0][0], 'A');
    EXPECT_EQ(content[1][1], 'B');
}

TEST_F(ASCIICanvasTest, BufferIsCorrect) {
    canvas->setPixel(0, 0, 'A');
    canvas->setPixel(9, 9, 'Z');

    const auto& buffer = canvas->buffer();
    EXPECT_EQ(buffer.size(), 10);
    EXPECT_EQ(buffer[0][0], 'A');
    EXPECT_EQ(buffer[9][9], 'Z');
}
