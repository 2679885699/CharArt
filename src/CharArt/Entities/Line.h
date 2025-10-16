//
// Created by 26798 on 2025/9/21.
//

#ifndef LINE_H
#define LINE_H


#include <unordered_set>
#include <memory>
#include "Entity.h"

class Line : public Entity {
public:
    Line(int x1, int y1, int x2, int y2)
        : m_drawChar(HORIZONTAL_CHAR), m_x1(x1), m_y1(y1), m_x2(x2), m_y2(y2) {
        chooseDrawChar();
        precomputePoints();
    }

    [[nodiscard]] std::unique_ptr<Entity> clone() const override {
        return std::make_unique<Line>(m_x1, m_y1, m_x2, m_y2);
    }

    void draw(ASCIICanvas& canvas) override;

    void drawClipped(ASCIICanvas& canvas, const BoundingBox& area) override;

    void drawControlPoints(ASCIICanvas& canvas) override;

    void move(int deltaX, int deltaY) override;

    int resize(int controlPointIndex, int newControlPointX, int newControlPointY) override;

    PointType contain(int x, int y) override;

    int controlPointIndex(int x, int y) override;

    [[nodiscard]] BoundingBox boundingBox() const override;

private:
    void chooseDrawChar();

    void precomputePoints();

public:
    static constexpr char HORIZONTAL_CHAR = '-';
    static constexpr char VERTICAL_CHAR = '|';
    static constexpr char DIAGONAL_CHAR1 = '/';
    static constexpr char DIAGONAL_CHAR2 = '\\';

private:
    struct PairHash {
        std::size_t operator()(const std::pair<int, int>& p) const {
            return std::hash<int>()(p.first) ^ (std::hash<int>()(p.second) << 1);
        }
    };

    char m_drawChar;
    int m_x1;
    int m_y1;
    int m_x2;
    int m_y2;
    std::unordered_set<std::pair<int, int>, PairHash> m_bodyPoints;
};


#endif //LINE_H
