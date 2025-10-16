//
// Created by 26798 on 2025/9/21.
//

#include "ASCIICanvas.h"

void ASCIICanvas::clear() {
    for (auto& row : m_buffer) {
        std::fill(row.begin(), row.end(), DEFAULT_CHAR);
    }
}

void ASCIICanvas::clearArea(int x1, int y1, int x2, int y2) {
    int left = std::max(0, std::min(x1, x2));
    int right = std::min(m_width - 1, std::max(x1, x2));
    int top = std::max(0, std::min(y1, y2));
    int bottom = std::min(m_height - 1, std::max(y1, y2));

    for (int y = top; y <= bottom; ++y) {
        for (int x = left; x <= right; ++x) {
            m_buffer[y][x] = DEFAULT_CHAR;
        }
    }
}

void ASCIICanvas::resize(int newWidth, int newHeight) {
    m_width = newWidth;
    m_height = newHeight;
    m_buffer.resize(newHeight);
    for (auto& row : m_buffer) {
        row.resize(newWidth, DEFAULT_CHAR);
    }
}

void ASCIICanvas::setPixel(int x, int y, char c) {
    if (x >= 0 && x < m_width && y >= 0 && y < m_height) {
        m_buffer[y][x] = c;
    }
}

char ASCIICanvas::pixel(int x, int y) const {
    if (x >= 0 && x < m_width && y >= 0 && y < m_height) {
        return m_buffer[y][x];
    }
    return DEFAULT_CHAR;
}

std::vector<std::string> ASCIICanvas::content() const {
    std::vector<std::string> result;
    int minX = m_width;
    int maxX = -1;
    int minY = m_height;
    int maxY = -1;
    for (int y = 0; y < m_height; ++y) {
        for (int x = 0; x < m_width; ++x) {
            if (m_buffer[y][x] != DEFAULT_CHAR) {
                if (x < minX) minX = x;
                if (x > maxX) maxX = x;
                if (y < minY) minY = y;
                if (y > maxY) maxY = y;
            }
        }
    }
    if (maxX >= minX && maxY >= minY) {
        for (int y = minY; y <= maxY; ++y) {
            result.push_back(m_buffer[y].substr(minX, maxX - minX + 1));
        }
    }
    return result;
}
