//
// Created by 26798 on 2025/10/2.
//

#ifndef FILEOPERATORS_H
#define FILEOPERATORS_H


#include <vector>
#include <string>

class FileOperators {
public:
    struct FontConfig {
        std::string fontPath;
        float fontSize{};
    };

    struct ImageConfig {
        FontConfig fontConfig;
        int illegalCharWidth{};
        int marginX{};
        int marginY{};
        int paddingX{};
        int paddingY{};
        unsigned char bgColor[3]{};
        unsigned char fgColor[3]{};
    };

    FileOperators() = default;

    static bool saveToClipboard(const std::vector<std::string>& content);

    static bool saveToImage(const std::string& path, const std::vector<std::string>& content, const ImageConfig& imageConfig);

private:
    static std::string joinStrings(const std::vector<std::string>& strings);

    static bool loadFontFromFile(const std::string& fontPath, std::vector<unsigned char>& outFontData);
};


#endif //FILEOPERATORS_H
