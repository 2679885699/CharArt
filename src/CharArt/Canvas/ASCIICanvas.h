//
// Created by 26798 on 2025/9/21.
//

#ifndef ASCIICANVAS_H
#define ASCIICANVAS_H


#include <vector>
#include <string>

class ASCIICanvas {
public:
    ASCIICanvas(int width, int height)
        : m_width(width), m_height(height), m_buffer(height, std::string(width, DEFAULT_CHAR)) {}
    ~ASCIICanvas() = default;

    void clear();
    void clearArea(int x1, int y1, int x2, int y2);
    void resize(int newWidth, int newHeight);

    void setPixel(int x, int y, char c);
    void resetPixel(int x, int y) { setPixel(x, y, DEFAULT_CHAR); }
    [[nodiscard]] char pixel(int x, int y) const;

    [[nodiscard]] int width() const { return m_width; }
    [[nodiscard]] int height() const { return m_height; }
    [[nodiscard]] const std::vector<std::string>& buffer() const { return m_buffer; }
    [[nodiscard]] std::vector<std::string> content() const;

public:
    static constexpr char DEFAULT_CHAR = ' ';

private:
    int m_width;
    int m_height;
    std::vector<std::string> m_buffer;
};


#endif //ASCIICANVAS_H
