//
// Created by 26798 on 2025/9/21.
//

#include "Rectangle.h"

void Rectangle::draw(ASCIICanvas &canvas) {
    canvas.setPixel(m_x, m_y, CORNER_CHAR);
    canvas.setPixel(m_x + m_width - 1, m_y, CORNER_CHAR);
    canvas.setPixel(m_x, m_y + m_height - 1, CORNER_CHAR);
    canvas.setPixel(m_x + m_width - 1, m_y + m_height - 1, CORNER_CHAR);
    for (int i = 1; i < m_width - 1; ++i) {
        canvas.setPixel(m_x + i, m_y, HORIZONTAL_CHAR);
        canvas.setPixel(m_x + i, m_y + m_height - 1, HORIZONTAL_CHAR);
    }
    for (int i = 1; i < m_height - 1; ++i) {
        canvas.setPixel(m_x, m_y + i, VERTICAL_CHAR);
        canvas.setPixel(m_x + m_width - 1, m_y + i, VERTICAL_CHAR);
    }
}

void Rectangle::drawClipped(ASCIICanvas &canvas, const BoundingBox &area) {
#define DRAW_POINT(x, y) \
    do { \
        if (x >= area.minX && x <= area.maxX && y >= area.minY && y <= area.maxY) { \
            canvas.setPixel(x, y, CORNER_CHAR); \
        } \
    } while(0)
    DRAW_POINT(m_x, m_y);
    DRAW_POINT(m_x + m_width - 1, m_y);
    DRAW_POINT(m_x, m_y + m_height - 1);
    DRAW_POINT(m_x + m_width - 1, m_y + m_height - 1);
    if (m_y >= area.minY && m_y <= area.maxY) {
        for (int i = std::max(1, area.minX - m_x); i < std::min(m_width - 1, area.maxX - m_x + 1); ++i) {
            canvas.setPixel(m_x + i, m_y, HORIZONTAL_CHAR);
        }
    }
    if (m_y + m_height - 1 >= area.minY && m_y + m_height - 1 <= area.maxY) {
        for (int i = std::max(1, area.minX - m_x); i < std::min(m_width - 1, area.maxX - m_x + 1); ++i) {
            canvas.setPixel(m_x + i, m_y + m_height - 1, HORIZONTAL_CHAR);
        }
    }
    if (m_x >= area.minX && m_x <= area.maxX) {
        for (int i = std::max(1, area.minY - m_y); i < std::min(m_height - 1, area.maxY - m_y + 1); ++i) {
            canvas.setPixel(m_x, m_y + i, VERTICAL_CHAR);
        }
    }
    if (m_x + m_width - 1 >= area.minX && m_x + m_width - 1 <= area.maxX) {
        for (int i = std::max(1, area.minY - m_y); i < std::min(m_height - 1, area.maxY - m_y + 1); ++i) {
            canvas.setPixel(m_x + m_width - 1, m_y + i, VERTICAL_CHAR);
        }
    }
#undef DRAW_POINT
}

void Rectangle::drawControlPoints(ASCIICanvas &canvas) {
    canvas.setPixel(m_x, m_y, CONTROL_POINT_CHAR);
    canvas.setPixel(m_x + m_width - 1, m_y, CONTROL_POINT_CHAR);
    canvas.setPixel(m_x, m_y + m_height - 1, CONTROL_POINT_CHAR);
    canvas.setPixel(m_x + m_width - 1, m_y + m_height - 1, CONTROL_POINT_CHAR);
}

void Rectangle::move(int deltaX, int deltaY) {
    m_x += deltaX;
    m_y += deltaY;
}

int Rectangle::resize(int controlPointIndex, int newControlPointX, int newControlPointY) {
    int newControlPointIndex = controlPointIndex;
    int x1 = m_x;
    int y1 = m_y;
    int x2 = m_x + m_width - 1;
    int y2 = m_y + m_height - 1;
    switch (controlPointIndex) {
        case 0:
            x1 = newControlPointX;
            y1 = newControlPointY;
            if (newControlPointX > x2 && newControlPointY > y2) {
                newControlPointIndex = 3; // Switch to Bottom-right control point
            } else if (newControlPointX > x2) {
                newControlPointIndex = 1; // Switch to Top-right control point
            } else if (newControlPointY > y2) {
                newControlPointIndex = 2; // Switch to Bottom-left control point
            }
            break;
        case 1:
            x2 = newControlPointX;
            y1 = newControlPointY;
            if (newControlPointX < x1 && newControlPointY > y2) {
                newControlPointIndex = 2; // Switch to Bottom-left control point
            } else if (newControlPointX < x1) {
                newControlPointIndex = 0; // Switch to Top-left control point
            } else if (newControlPointY > y2) {
                newControlPointIndex = 3; // Switch to Bottom-right control point
            }
            break;
        case 2:
            x1 = newControlPointX;
            y2 = newControlPointY;
            if (newControlPointX > x2 && newControlPointY < y1) {
                newControlPointIndex = 1; // Switch to Top-right control point
            } else if (newControlPointX > x2) {
                newControlPointIndex = 3; // Switch to Bottom-right control point
            } else if (newControlPointY < y1) {
                newControlPointIndex = 0; // Switch to Top-left control point
            }
            break;
        case 3:
            x2 = newControlPointX;
            y2 = newControlPointY;
            if (newControlPointX < x1 && newControlPointY < y1) {
                newControlPointIndex = 0; // Switch to Top-left control point
            } else if (newControlPointX < x1) {
                newControlPointIndex = 2; // Switch to Bottom-left control point
            } else if (newControlPointY < y1) {
                newControlPointIndex = 1; // Switch to Top-right control point
            }
            break;
        default:
            break;
    }
    m_x = std::min(x1, x2);
    m_y = std::min(y1, y2);
    m_width = std::abs(x1 - x2) + 1;
    m_height = std::abs(y1 - y2) + 1;
    return newControlPointIndex;
}

PointType Rectangle::contain(int x, int y) {
    if (isSelected() &&
        ((x == m_x && y == m_y) ||
         (x == m_x + m_width - 1 && y == m_y) ||
         (x == m_x && y == m_y + m_height - 1) ||
         (x == m_x + m_width - 1 && y == m_y + m_height - 1))) {
        return PointType::ControlPoint;
    } else if ((x >= m_x && x < m_x + m_width && (y == m_y || y == m_y + m_height - 1)) ||
               (y >= m_y && y < m_y + m_height && (x == m_x || x == m_x + m_width - 1))) {
        return PointType::Body;
    } else {
        return PointType::NotContain;
    }
}

int Rectangle::controlPointIndex(int x, int y) {
    if (x == m_x && y == m_y) {
        return 0; // Top-left
    } else if (x == m_x + m_width - 1 && y == m_y) {
        return 1; // Top-right
    } else if (x == m_x && y == m_y + m_height - 1) {
        return 2; // Bottom-left
    } else if (x == m_x + m_width - 1 && y == m_y + m_height - 1) {
        return 3; // Bottom-right
    }
    return -1;
}

BoundingBox Rectangle::boundingBox() const {
    return {m_x, m_y, m_x + m_width - 1, m_y + m_height - 1};
}
