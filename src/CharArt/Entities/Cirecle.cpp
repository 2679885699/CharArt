//
// Created by 26798 on 2025/9/21.
//

#include "Cirecle.h"

void Circle::draw(ASCIICanvas &canvas) {
    for (const auto& [x, y] : m_bodyPoints) {
        canvas.setPixel(x, y, DRAW_CHAR);
    }
}

void Circle::drawClipped(ASCIICanvas &canvas, const BoundingBox &area) {
    for (const auto& [x, y] : m_bodyPoints) {
        if (x >= area.minX && x <= area.maxX && y >= area.minY && y <= area.maxY) {
            canvas.setPixel(x, y, DRAW_CHAR);
        }
    }
}

void Circle::drawControlPoints(ASCIICanvas &canvas) {
    for (const auto& [x, y] : m_controlPoints) {
        canvas.setPixel(x, y, CONTROL_POINT_CHAR);
    }
}

void Circle::move(int deltaX, int deltaY) {
    m_centerX += deltaX;
    m_centerY += deltaY;
    precomputePoints();
}

int Circle::resize(int controlPointIndex, int newControlPointX, int newControlPointY) {
    int newControlPointIndex = controlPointIndex;

    switch (controlPointIndex) {
        case 0: // Right
            m_radius = std::abs(newControlPointX - m_centerX);
            if (newControlPointX < m_centerX) {
                newControlPointIndex = 1; // Switch to Left control point
            }
            break;
        case 1: // Left
            m_radius = std::abs(m_centerX - newControlPointX);
            if (newControlPointX > m_centerX) {
                newControlPointIndex = 0; // Switch to Right control point
            }
            break;
        case 2: // Bottom
            m_radius = std::abs(newControlPointY - m_centerY);
            if (newControlPointY < m_centerY) {
                newControlPointIndex = 3; // Switch to Top control point
            }
            break;
        case 3: // Top
            m_radius = std::abs(m_centerY - newControlPointY);
            if (newControlPointY > m_centerY) {
                newControlPointIndex = 2; // Switch to Bottom control point
            }
            break;
        default:
            return controlPointIndex;
    }

    if (m_radius < 1) {
        m_radius = 1;
    }

    precomputePoints();

    return newControlPointIndex;
}

PointType Circle::contain(int x, int y) {
    if (isSelected() && m_controlPoints.count({x, y}) > 0) {
        return PointType::ControlPoint;
    } else if (m_bodyPoints.count({x, y}) > 0) {
        return PointType::Body;
    } else {
        return PointType::NotContain;
    }
}

int Circle::controlPointIndex(int x, int y) {
    if (x == m_centerX + m_radius && y == m_centerY) { // Right
        return 0;
    } else if (x == m_centerX - m_radius && y == m_centerY) { // Left
        return 1;
    } else if (x == m_centerX && y == m_centerY + m_radius) { // Bottom
        return 2;
    } else if (x == m_centerX && y == m_centerY - m_radius) { // Top
        return 3;
    }
    return -1;
}

BoundingBox Circle::boundingBox() const {
    return {m_centerX - m_radius, m_centerY - m_radius, m_centerX + m_radius, m_centerY + m_radius};
}

void Circle::precomputePoints() {
    m_controlPoints.clear();
    m_bodyPoints.clear();

    m_controlPoints.emplace(m_centerX + m_radius, m_centerY);
    m_controlPoints.emplace(m_centerX - m_radius, m_centerY);
    m_controlPoints.emplace(m_centerX, m_centerY + m_radius);
    m_controlPoints.emplace(m_centerX, m_centerY - m_radius);

    int x = m_radius;
    int y = 0;
    int err = 0;

    while (x >= y) {
        m_bodyPoints.emplace(m_centerX + x, m_centerY + y);
        m_bodyPoints.emplace(m_centerX - x, m_centerY + y);
        m_bodyPoints.emplace(m_centerX + x, m_centerY - y);
        m_bodyPoints.emplace(m_centerX - x, m_centerY - y);
        m_bodyPoints.emplace(m_centerX + y, m_centerY + x);
        m_bodyPoints.emplace(m_centerX - y, m_centerY + x);
        m_bodyPoints.emplace(m_centerX + y, m_centerY - x);
        m_bodyPoints.emplace(m_centerX - y, m_centerY - x);

        y++;
        if (err <= 0) {
            err += 2 * y + 1;
        }
        if (err > 0) {
            x--;
            err -= 2 * x + 1;
        }
    }
}
