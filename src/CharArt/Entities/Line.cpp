//
// Created by 26798 on 2025/9/21.
//

#include "Line.h"

void Line::draw(ASCIICanvas &canvas) {
    for (const auto& [x, y] : m_bodyPoints) {
        canvas.setPixel(x, y, m_drawChar);
    }
}

void Line::drawClipped(ASCIICanvas &canvas, const BoundingBox &area) {
    for (const auto& [x, y] : m_bodyPoints) {
        if (x >= area.minX && x <= area.maxX && y >= area.minY && y <= area.maxY) {
            canvas.setPixel(x, y, m_drawChar);
        }
    }
}

void Line::drawControlPoints(ASCIICanvas &canvas) {
    canvas.setPixel(m_x1, m_y1, CONTROL_POINT_CHAR);
    canvas.setPixel(m_x2, m_y2, CONTROL_POINT_CHAR);
}

void Line::move(int deltaX, int deltaY) {
    m_x1 += deltaX;
    m_y1 += deltaY;
    m_x2 += deltaX;
    m_y2 += deltaY;
    precomputePoints();
}

int Line::resize(int controlPointIndex, int newControlPointX, int newControlPointY) {
    switch (controlPointIndex) {
        case 0:
            m_x1 = newControlPointX;
            m_y1 = newControlPointY;
            break;
        case 1:
            m_x2 = newControlPointX;
            m_y2 = newControlPointY;
            break;
        default:
            return controlPointIndex;
    }
    chooseDrawChar();
    precomputePoints();
    return controlPointIndex;
}

PointType Line::contain(int x, int y) {
    if (isSelected() &&
        ((x == m_x1 && y == m_y1) ||
         (x == m_x2 && y == m_y2))) {
        return PointType::ControlPoint;
    } else if (m_bodyPoints.count({x, y}) > 0) {
        return PointType::Body;
    } else {
        return PointType::NotContain;
    }
}

int Line::controlPointIndex(int x, int y) {
    if (x == m_x1 && y == m_y1) {
        return 0; // Start point
    } else if (x == m_x2 && y == m_y2) {
        return 1; // End point
    }
    return -1;
}

BoundingBox Line::boundingBox() const {
    return {std::min(m_x1, m_x2), std::min(m_y1, m_y2), std::max(m_x1, m_x2), std::max(m_y1, m_y2)};
}

void Line::chooseDrawChar() {
    static constexpr float slopeUpperThreshold = 2.4142f; // tan(67.5 degrees)
    static constexpr float slopeLowerThreshold = 0.4142f; // tan(22.5 degrees)
    int dx = m_x2 - m_x1;
    int dy = m_y2 - m_y1;
    if (dx == 0) {
        m_drawChar = VERTICAL_CHAR;
    } else if (dy == 0) {
        m_drawChar = HORIZONTAL_CHAR;
    } else {
        float slope = static_cast<float>(dy) / static_cast<float>(dx);
        if (std::abs(slope) > slopeUpperThreshold) {
            m_drawChar = VERTICAL_CHAR; // Steep slope
        } else if (std::abs(slope) < slopeLowerThreshold) {
            m_drawChar = HORIZONTAL_CHAR; // Shallow slope
        } else if ((m_x2 - m_x1) * (m_y2 - m_y1) < 0) {
            m_drawChar = DIAGONAL_CHAR1; // Negative slope
        } else { // Negative slope
            m_drawChar = DIAGONAL_CHAR2; // Positive slope
        }
    }
}

void Line::precomputePoints() {
    m_bodyPoints.clear();

    // Bresenham's line algorithm
    int dx = std::abs(m_x2 - m_x1);
    int dy = std::abs(m_y2 - m_y1);
    int sx = (m_x1 < m_x2) ? 1 : -1;
    int sy = (m_y1 < m_y2) ? 1 : -1;
    int err = dx - dy;

    int x = m_x1;
    int y = m_y1;

    while (true) {
        m_bodyPoints.emplace(x, y);
        if (x == m_x2 && y == m_y2) break;
        int err2 = err * 2;
        if (err2 > -dy) {
            err -= dy;
            x += sx;
        }
        if (err2 < dx) {
            err += dx;
            y += sy;
        }
    }
}
