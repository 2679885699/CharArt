#include <gtest/gtest.h>
#include "FileOperators.h"
#include <vector>
#include <string>
#include <filesystem>

class FileOperatorsTest : public ::testing::Test {
protected:
    void SetUp() override {
        testContent = {
            "Hello, World!",
            "This is a test.",
            "ASCII Art Engine"
        };
    }

    void TearDown() override {
        if (std::filesystem::exists(testImagePath)) {
            std::filesystem::remove(testImagePath);
        }
    }

    std::vector<std::string> testContent;
    std::string testImagePath = "test_output.png";
};

TEST_F(FileOperatorsTest, SaveToClipboardWithValidContent) {
    bool result = FileOperators::saveToClipboard(testContent);
    EXPECT_TRUE(result);
}

TEST_F(FileOperatorsTest, SaveToClipboardWithEmptyContent) {
    std::vector<std::string> emptyContent;
    bool result = FileOperators::saveToClipboard(emptyContent);
    EXPECT_TRUE(result);
}

TEST_F(FileOperatorsTest, SaveToClipboardWithSingleLine) {
    std::vector<std::string> singleLine = {"Single line text"};
    bool result = FileOperators::saveToClipboard(singleLine);
    EXPECT_TRUE(result);
}

TEST_F(FileOperatorsTest, SaveToClipboardWithSpecialCharacters) {
    std::vector<std::string> specialChars = {
        "Special: !@#$%^&*()",
        "Line with\ttab",
        "Line with    spaces"
    };
    bool result = FileOperators::saveToClipboard(specialChars);
    EXPECT_TRUE(result);
}

TEST_F(FileOperatorsTest, SaveToImagePNG) {
    FileOperators::ImageConfig config;
    config.fontConfig.fontPath = "../res/fonts/consola.ttf";
    config.fontConfig.fontSize = 16.0f;
    config.illegalCharWidth = 8;
    config.marginX = 10;
    config.marginY = 10;
    config.paddingX = 2;
    config.paddingY = 4;
    config.bgColor[0] = 255;
    config.bgColor[1] = 255;
    config.bgColor[2] = 255;
    config.fgColor[0] = 0;
    config.fgColor[1] = 0;
    config.fgColor[2] = 0;

    testImagePath = "test_output.png";
    bool result = FileOperators::saveToImage(testImagePath, testContent, config);

    if (std::filesystem::exists(config.fontConfig.fontPath)) {
        EXPECT_TRUE(result);
        if (result) {
            EXPECT_TRUE(std::filesystem::exists(testImagePath));
        }
    } else {
        EXPECT_FALSE(result);
    }
}

TEST_F(FileOperatorsTest, SaveToImageBMP) {
    FileOperators::ImageConfig config;
    config.fontConfig.fontPath = "../res/fonts/consola.ttf";
    config.fontConfig.fontSize = 16.0f;
    config.illegalCharWidth = 8;
    config.marginX = 10;
    config.marginY = 10;
    config.paddingX = 2;
    config.paddingY = 4;
    config.bgColor[0] = 255;
    config.bgColor[1] = 255;
    config.bgColor[2] = 255;
    config.fgColor[0] = 0;
    config.fgColor[1] = 0;
    config.fgColor[2] = 0;

    testImagePath = "test_output.bmp";
    bool result = FileOperators::saveToImage(testImagePath, testContent, config);

    if (std::filesystem::exists(config.fontConfig.fontPath)) {
        EXPECT_TRUE(result);
        if (result) {
            EXPECT_TRUE(std::filesystem::exists(testImagePath));
        }
    } else {
        EXPECT_FALSE(result);
    }
}

TEST_F(FileOperatorsTest, SaveToImageJPG) {
    FileOperators::ImageConfig config;
    config.fontConfig.fontPath = "../res/fonts/consola.ttf";
    config.fontConfig.fontSize = 16.0f;
    config.illegalCharWidth = 8;
    config.marginX = 10;
    config.marginY = 10;
    config.paddingX = 2;
    config.paddingY = 4;
    config.bgColor[0] = 255;
    config.bgColor[1] = 255;
    config.bgColor[2] = 255;
    config.fgColor[0] = 0;
    config.fgColor[1] = 0;
    config.fgColor[2] = 0;

    testImagePath = "test_output.jpg";
    bool result = FileOperators::saveToImage(testImagePath, testContent, config);

    if (std::filesystem::exists(config.fontConfig.fontPath)) {
        EXPECT_TRUE(result);
        if (result) {
            EXPECT_TRUE(std::filesystem::exists(testImagePath));
        }
    } else {
        EXPECT_FALSE(result);
    }
}

TEST_F(FileOperatorsTest, SaveToImageWithInvalidFontPath) {
    FileOperators::ImageConfig config;
    config.fontConfig.fontPath = "nonexistent/font.ttf";
    config.fontConfig.fontSize = 16.0f;
    config.illegalCharWidth = 8;
    config.marginX = 10;
    config.marginY = 10;
    config.paddingX = 2;
    config.paddingY = 4;
    config.bgColor[0] = 255;
    config.bgColor[1] = 255;
    config.bgColor[2] = 255;
    config.fgColor[0] = 0;
    config.fgColor[1] = 0;
    config.fgColor[2] = 0;

    bool result = FileOperators::saveToImage(testImagePath, testContent, config);
    EXPECT_FALSE(result);
}

TEST_F(FileOperatorsTest, SaveToImageWithEmptyContent) {
    FileOperators::ImageConfig config;
    config.fontConfig.fontPath = "../res/fonts/consola.ttf";
    config.fontConfig.fontSize = 16.0f;
    config.illegalCharWidth = 8;
    config.marginX = 10;
    config.marginY = 10;
    config.paddingX = 2;
    config.paddingY = 4;
    config.bgColor[0] = 255;
    config.bgColor[1] = 255;
    config.bgColor[2] = 255;
    config.fgColor[0] = 0;
    config.fgColor[1] = 0;
    config.fgColor[2] = 0;

    std::vector<std::string> emptyContent;
    bool result = FileOperators::saveToImage(testImagePath, emptyContent, config);
    EXPECT_FALSE(result);
}

TEST_F(FileOperatorsTest, SaveToImageWithUnsupportedFormat) {
    FileOperators::ImageConfig config;
    config.fontConfig.fontPath = "../res/fonts/consola.ttf";
    config.fontConfig.fontSize = 16.0f;
    config.illegalCharWidth = 8;
    config.marginX = 10;
    config.marginY = 10;
    config.paddingX = 2;
    config.paddingY = 4;
    config.bgColor[0] = 255;
    config.bgColor[1] = 255;
    config.bgColor[2] = 255;
    config.fgColor[0] = 0;
    config.fgColor[1] = 0;
    config.fgColor[2] = 0;

    testImagePath = "test_output.txt";
    bool result = FileOperators::saveToImage(testImagePath, testContent, config);
    EXPECT_FALSE(result);
}

TEST_F(FileOperatorsTest, SaveToImageWithDifferentColors) {
    FileOperators::ImageConfig config;
    config.fontConfig.fontPath = "../res/fonts/consola.ttf";
    config.fontConfig.fontSize = 16.0f;
    config.illegalCharWidth = 8;
    config.marginX = 10;
    config.marginY = 10;
    config.paddingX = 2;
    config.paddingY = 4;
    config.bgColor[0] = 0;
    config.bgColor[1] = 0;
    config.bgColor[2] = 0;
    config.fgColor[0] = 255;
    config.fgColor[1] = 255;
    config.fgColor[2] = 255;

    testImagePath = "test_output.png";
    bool result = FileOperators::saveToImage(testImagePath, testContent, config);

    if (std::filesystem::exists(config.fontConfig.fontPath)) {
        EXPECT_TRUE(result);
    } else {
        EXPECT_FALSE(result);
    }
}

TEST_F(FileOperatorsTest, SaveToImageWithLargeFontSize) {
    FileOperators::ImageConfig config;
    config.fontConfig.fontPath = "../res/fonts/consola.ttf";
    config.fontConfig.fontSize = 48.0f;
    config.illegalCharWidth = 24;
    config.marginX = 20;
    config.marginY = 20;
    config.paddingX = 4;
    config.paddingY = 8;
    config.bgColor[0] = 255;
    config.bgColor[1] = 255;
    config.bgColor[2] = 255;
    config.fgColor[0] = 0;
    config.fgColor[1] = 0;
    config.fgColor[2] = 0;

    testImagePath = "test_output.png";
    bool result = FileOperators::saveToImage(testImagePath, testContent, config);

    if (std::filesystem::exists(config.fontConfig.fontPath)) {
        EXPECT_TRUE(result);
    } else {
        EXPECT_FALSE(result);
    }
}

TEST_F(FileOperatorsTest, SaveToImageWithSmallFontSize) {
    FileOperators::ImageConfig config;
    config.fontConfig.fontPath = "../res/fonts/consola.ttf";
    config.fontConfig.fontSize = 8.0f;
    config.illegalCharWidth = 4;
    config.marginX = 5;
    config.marginY = 5;
    config.paddingX = 1;
    config.paddingY = 2;
    config.bgColor[0] = 255;
    config.bgColor[1] = 255;
    config.bgColor[2] = 255;
    config.fgColor[0] = 0;
    config.fgColor[1] = 0;
    config.fgColor[2] = 0;

    testImagePath = "test_output.png";
    bool result = FileOperators::saveToImage(testImagePath, testContent, config);

    if (std::filesystem::exists(config.fontConfig.fontPath)) {
        EXPECT_TRUE(result);
    } else {
        EXPECT_FALSE(result);
    }
}
