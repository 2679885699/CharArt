//
// Created by 26798 on 2025/9/27.
//

#ifndef MOUSEEVENTHANDLER_H
#define MOUSEEVENTHANDLER_H


#include <functional>

enum class MouseButton {
    LEFT,
    RIGHT,
    MIDDLE,
    COUNT
};

class MouseEventHandler {
public:
    using OnPressCallback = std::function<void(MouseButton button, int x, int y)>;
    using OnReleaseCallback = std::function<void(MouseButton button, int x, int y)>;
    using OnClickCallback = std::function<void(MouseButton button, int x, int y)>;
    using OnDragStartCallback = std::function<void(MouseButton button, int startX, int startY)>;
    using OnDragMoveCallback =
        std::function<void(MouseButton button, int startX, int startY, int lastX, int lastY, int curX, int curY)>;
    using OnDragEndCallback =
        std::function<void(MouseButton button, int startX, int startY, int lastX, int lastY, int endX, int endY)>;
    using OnWheelCallback = std::function<void(float deltaX, float deltaY)>;

    void setOnPress(OnPressCallback callback) { m_onPress = std::move(callback); }
    void setOnRelease(OnReleaseCallback callback) { m_onRelease = std::move(callback); }
    void setOnClick(OnClickCallback callback) { m_onClick = std::move(callback); }
    void setOnDragStart(OnDragStartCallback callback) { m_onDragStart = std::move(callback); }
    void setOnDragMove(OnDragMoveCallback callback) { m_onDragMove = std::move(callback); }
    void setOnDragEnd(OnDragEndCallback callback) { m_onDragEnd = std::move(callback); }
    void setOnWheel(OnWheelCallback callback) { m_onWheel = std::move(callback); }

    void update();

private:
    void update(MouseButton button);

private:
    enum class DragState {
        NONE,
        DRGSTARTED,
        DRGMOVED,
        DRGENDED
    };

    struct Vec2 {
        int x{0};
        int y{0};

        Vec2() = default;

        Vec2(ImVec2 vec) : x(static_cast<int>(vec.x)), y(static_cast<int>(vec.y)) {}

        Vec2(int x, int y) : x(x), y(y) {}

        Vec2 operator-(const Vec2& other) const {
            return {x - other.x, y - other.y};
        }

        Vec2 operator+(const Vec2& other) const {
            return {x + other.x, y + other.y};
        }
    };

    OnPressCallback m_onPress;
    OnReleaseCallback m_onRelease;
    OnClickCallback m_onClick;
    OnDragStartCallback m_onDragStart;
    OnDragMoveCallback m_onDragMove;
    OnDragEndCallback m_onDragEnd;
    OnWheelCallback m_onWheel;

    Vec2 m_dragStartPos{};
    Vec2 m_lastPos{};
    std::array<DragState, static_cast<size_t>(MouseButton::COUNT)> m_dragStates{DragState::NONE};
};


#endif //MOUSEEVENTHANDLER_H
