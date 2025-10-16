//
// Created by 26798 on 2025/9/21.
//

#ifndef CIRECLE_H
#define CIRECLE_H


#include <unordered_set>
#include <memory>
#include "Entity.h"

class Circle : public Entity {
public:
    Circle(int centerX, int centerY, int radius)
        : m_centerX(centerX), m_centerY(centerY), m_radius(radius) {
        precomputePoints();
    }

    [[nodiscard]] std::unique_ptr<Entity> clone() const override {
        return std::make_unique<Circle>(m_centerX, m_centerY, m_radius);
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
    void precomputePoints();

public:
    static constexpr char DRAW_CHAR = '*';

private:
    struct PairHash {
        std::size_t operator()(const std::pair<int, int>& p) const {
            return std::hash<int>()(p.first) ^ (std::hash<int>()(p.second) << 1);
        }
    };

    int m_centerX;
    int m_centerY;
    int m_radius;
    std::unordered_set<std::pair<int, int>, PairHash> m_bodyPoints;
    std::unordered_set<std::pair<int, int>, PairHash> m_controlPoints;
};


#endif //CIRECLE_H
