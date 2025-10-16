//
// Created by 26798 on 2025/9/21.
//

#ifndef ENTITY_H
#define ENTITY_H


#include "ASCIICanvas.h"

struct BoundingBox {
    int minX;
    int minY;
    int maxX;
    int maxY;

    BoundingBox operator+(const BoundingBox& other) const {
        return {std::min(minX, other.minX), std::min(minY, other.minY),
                std::max(maxX, other.maxX), std::max(maxY, other.maxY)};
    }

    [[nodiscard]] bool isIntersect(const BoundingBox& other) const {
        return !(other.minX > maxX || other.maxX < minX ||
                 other.minY > maxY || other.maxY < minY);
    }
};

enum class EntityType {
    None,
    Line,
    Rectangle,
    Circle
};

enum class PointType {
    NotContain,
    ControlPoint,
    Body
};

class Entity {
public:
    virtual ~Entity() = default;

    [[nodiscard]] virtual std::unique_ptr<Entity> clone() const = 0;

    virtual void draw(ASCIICanvas& canvas) = 0;

    virtual void drawClipped(ASCIICanvas& canvas, const BoundingBox& area) = 0;

    virtual void drawControlPoints(ASCIICanvas& canvas) = 0;

    virtual void move(int deltaX, int deltaY) = 0;

    virtual int resize(int controlPointIndex, int newControlPointX, int newControlPointY) = 0;

    virtual PointType contain(int x, int y) = 0;

    virtual int controlPointIndex(int x, int y) = 0;

    [[nodiscard]] virtual BoundingBox boundingBox() const = 0;

    void select(bool isSelected) {
        m_isSelected = isSelected;
    }

    [[nodiscard]] bool isSelected() const {
        return m_isSelected;
    }

public:
    static constexpr char CONTROL_POINT_CHAR = 'o';

private:
    bool m_isSelected = false;
};


#endif //ENTITY_H
