//
// Created by 26798 on 2025/10/2.
//

#include <sstream>
#ifdef _WIN32
#include <windows.h>
#include <algorithm>
#include <fstream>

#elif defined(__linux__)
#include <cstdio>
#include <cstdlib>
#elif defined(__APPLE__)
#include <cstdio>
#include <cstdlib>
#endif
#define STB_TRUETYPE_IMPLEMENTATION
#include "stb_truetype.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
#define STB_IMAGE_RESIZE2_IMPLEMENTATION
#include "stb_image_resize2.h"
#include "FileOperators.h"

bool FileOperators::saveToClipboard(const std::vector<std::string>& content) {
    std::string combined = joinStrings(content);

#ifdef _WIN32
    // Windows 实现
    if (!OpenClipboard(nullptr)) {
        return false;
    }

    // 清空剪贴板
    if (!EmptyClipboard()) {
        CloseClipboard();
        return false;
    }

    // 分配全局内存
    size_t size = (combined.size() + 1) * sizeof(TCHAR);
    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, size);
    if (hMem == nullptr) {
        CloseClipboard();
        return false;
    }

    // 复制数据到全局内存
    auto* pMem = static_cast<TCHAR*>(GlobalLock(hMem));
    if (pMem != nullptr) {
#ifdef UNICODE
        MultiByteToWideChar(CP_UTF8, 0, combined.c_str(), -1, pMem, size / sizeof(TCHAR));
#else
        strcpy_s(pMem, size, combined.c_str());
#endif
        GlobalUnlock(hMem);

        // 设置剪贴板数据
        if (SetClipboardData(CF_TEXT, hMem) == nullptr) {
            GlobalFree(hMem);
            CloseClipboard();
            return false;
        }
    } else {
        GlobalFree(hMem);
        CloseClipboard();
        return false;
    }

    CloseClipboard();
    return true;

#elif defined(__linux__)
    // Linux 实现（依赖 xclip 工具）
    std::string cmd = "echo \"";
    // 转义双引号和反斜杠
    for (char c : combined) {
        if (c == '"' || c == '\\') {
            cmd += '\\';
        }
        cmd += c;
    }
    cmd += "\" | xclip -selection clipboard";

    return system(cmd.c_str()) == 0;

#elif defined(__APPLE__)
    // macOS 实现（依赖 pbcopy 工具）
    std::string cmd = "echo \"";
    // 转义双引号和反斜杠
    for (char c : combined) {
        if (c == '"' || c == '\\') {
            cmd += '\\';
        }
        cmd += c;
    }
    cmd += "\" | pbcopy";

    return system(cmd.c_str()) == 0;

#else
    // 不支持的平台
    return false;
#endif
}

bool FileOperators::saveToImage(const std::string& path, const std::vector<std::string>& content, const ImageConfig& imageConfig) {
    static constexpr int SCALE_FACTOR = 4;

    auto [fontConfig, illegalCharWidth, marginX, marginY, paddingX, paddingY, bgColor, fgColor] = imageConfig;
    auto [fontPath, fontSize] = fontConfig;
    illegalCharWidth *= SCALE_FACTOR;
    marginX *= SCALE_FACTOR;
    marginY *= SCALE_FACTOR;
    paddingX *= SCALE_FACTOR;
    paddingY *= SCALE_FACTOR;
    fontSize *= SCALE_FACTOR;

    // 加载字体数据
    std::vector<unsigned char> fontData;
    if (!loadFontFromFile(fontPath, fontData)) {
        return false;
    }

    // 初始化字体信息
    stbtt_fontinfo font;
    if (!stbtt_InitFont(&font, fontData.data(), stbtt_GetFontOffsetForIndex(fontData.data(), 0))) {
        return false;
    }

    // 计算字体缩放因子（将字体单位转换为像素）
    float scale = stbtt_ScaleForPixelHeight(&font, fontSize);

    // 计算每行文本的宽度，找到最长行（用于确定图片宽度）
    std::vector<int> lineWidths;
    for (const auto& line : content) {
        int width = 0;
        for (char c : line) {
            // 获取字符字形信息
            int advance, lsb;
            stbtt_GetCodepointHMetrics(&font, c, &advance, &lsb);
            width += static_cast<int>(static_cast<float>(advance) * scale) + paddingX;  // 累加字符宽度（advance是字形步进值）
        }
        lineWidths.push_back(width);
    }
    if (lineWidths.empty()) return false;
    int maxLineWidth = *std::max_element(lineWidths.begin(), lineWidths.end());

    // 计算图片尺寸（宽=最长行宽+2*边距，高=行数*(字体高+行间距)+2*边距）
    int imgWidth = maxLineWidth + 2 * marginX;
    int lineHeight = static_cast<int>(fontSize) + paddingY;  // 行高=字体大小+行间距
    int imgHeight = static_cast<int>(content.size()) * lineHeight + 2 * marginY;

    // 创建像素缓冲区（RGBA格式，初始为背景色）
    std::vector<unsigned char> imgData(imgWidth * imgHeight * 4);
    for (int i = 0; i < static_cast<int>(imgData.size()); i += 4) {
        imgData[i] = bgColor[0];        // R
        imgData[i + 1] = bgColor[1];    // G
        imgData[i + 2] = bgColor[2];    // B
        imgData[i + 3] = 255;           // A（不透明）
    }

    // 逐行渲染文本
    int currentY = marginY + static_cast<int>(fontSize);  // 初始Y坐标（下移fontSize避免文字顶部被截断）
    for (const auto& line : content) {
        int currentX = marginX;  // 每行左对齐，起始X=边距

        // 渲染当前行的每个字符
        for (char c : line) {
            // 获取字符字形的位图和位置信息
            int w, h, xOff, yOff;
            unsigned char* bitmap = stbtt_GetCodepointBitmap(&font, 0, scale, c, &w, &h, &xOff, &yOff);
            if (!bitmap) {
                currentX += illegalCharWidth;  // 使用固定宽度跳过无法渲染的字符
                continue;
            }

            // 计算字符在图片中的绘制位置
            int drawX = currentX + xOff;  // xOff：字形相对当前X的偏移
            int drawY = currentY + yOff;  // yOff：字形相对当前Y的偏移（注意：stb的Y是向下为正）

            // 将字形位图绘制到像素缓冲区
            for (int y = 0; y < h; ++y) {
                for (int x = 0; x < w; ++x) {
                    // 计算位图中当前像素的透明度（0-255）
                    unsigned char alpha = bitmap[y * w + x];
                    if (alpha == 0) continue;  // 透明部分不绘制

                    // 计算像素在图片中的坐标（确保不越界）
                    int imgX = drawX + x;
                    int imgY = drawY + y;
                    if (imgX < 0 || imgX >= imgWidth || imgY < 0 || imgY >= imgHeight) {
                        continue;
                    }

                    // 计算像素在缓冲区中的索引（RGBA）
                    int idx = (imgY * imgWidth + imgX) * 4;
                    // 文本颜色（叠加透明度）
                    imgData[idx] = fgColor[0];      // R
                    imgData[idx + 1] = fgColor[1];  // G
                    imgData[idx + 2] = fgColor[2];  // B
                    imgData[idx + 3] = alpha;       // 用字形的alpha控制透明度
                }
            }

            // 释放字形位图内存
            stbtt_FreeBitmap(bitmap, nullptr);

            // 更新当前X坐标（移动到下一个字符的位置）
            int advance, lsb;
            stbtt_GetCodepointHMetrics(&font, c, &advance, &lsb);
            currentX += static_cast<int>(std::ceil(static_cast<float>(advance) * scale)) + paddingX;
        }

        // 移动到下一行
        currentY += lineHeight;
    }

    // 缩小图片
    int resizedWidth = imgWidth / SCALE_FACTOR;
    int resizedHeight = imgHeight / SCALE_FACTOR;
    std::vector<unsigned char> resizedImgData(resizedWidth * resizedHeight * 4);
    stbir_resize_uint8_linear(imgData.data(), imgWidth, imgHeight, 0,
                              resizedImgData.data(), resizedWidth, resizedHeight, 0, STBIR_RGBA);

    // 根据文件扩展名保存图片
    std::string extension = path.substr(path.find_last_of('.') + 1);
    if (extension == "png" || extension == "PNG") {
        return stbi_write_png(path.c_str(), resizedWidth, resizedHeight, 4, resizedImgData.data(), resizedWidth * 4) != 0;
    } else if (extension == "bmp" || extension == "BMP") {
        return stbi_write_bmp(path.c_str(), resizedWidth, resizedHeight, 4, resizedImgData.data()) != 0;
    } else if (extension == "jpg" || extension == "jpeg" || extension == "JPG" || extension == "JPEG") {
        return stbi_write_jpg(path.c_str(), resizedWidth, resizedHeight, 4, resizedImgData.data(), 90) != 0; // 90是质量参数
    } else {
        // 不支持的格式
        return false;
    }
}

std::string FileOperators::joinStrings(const std::vector<std::string>& strings) {
    std::stringstream ss;
    for (size_t i = 0; i < strings.size(); ++i) {
        ss << strings[i];
        if (i != strings.size() - 1) {
            ss << "\n";
        }
    }
    return ss.str();
}

bool FileOperators::loadFontFromFile(const std::string& fontPath, std::vector<unsigned char>& outFontData) {
    std::ifstream file(fontPath, std::ios::binary | std::ios::ate);
    if (!file.is_open()) return false;

    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);

    outFontData.resize(size);
    return file.read((char*)outFontData.data(), size).good();
}
