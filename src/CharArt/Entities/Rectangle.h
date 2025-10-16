//
// Created by 26798 on 2025/9/21.
//

#ifndef RECTANGLE_H
#define RECTANGLE_H


#include <memory>
#include "Entity.h"

class Rectangle : public Entity {
public:
    Rectangle(int x, int y, int width, int height)
        : m_x(x), m_y(y), m_width(width), m_height(height) {}

    [[nodiscard]] std::unique_ptr<Entity> clone() const override {
        return std::make_unique<Rectangle>(m_x, m_y, m_width, m_height);
    }

    void draw(ASCIICanvas& canvas) override;

    void drawClipped(ASCIICanvas& canvas, const BoundingBox& area) override;

    void drawControlPoints(ASCIICanvas& canvas) override;

    void move(int deltaX, int deltaY) override;

    int resize(int controlPointIndex, int newControlPointX, int newControlPointY) override;

    PointType contain(int x, int y) override;

    int controlPointIndex(int x, int y) override;

    [[nodiscard]] BoundingBox boundingBox() const override;

public:
    static constexpr char CORNER_CHAR = '+';
    static constexpr char HORIZONTAL_CHAR = '-';
    static constexpr char VERTICAL_CHAR = '|';

private:
    int m_x;
    int m_y;
    int m_width;
    int m_height;
};


#endif //RECTANGLE_H
