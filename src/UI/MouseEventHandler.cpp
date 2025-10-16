//
// Created by 26798 on 2025/9/27.
//

#include "imgui.h"
#include "MouseEventHandler.h"

void MouseEventHandler::update() {
    if (!ImGui::IsWindowHovered()) {
        return;
    }

    update(MouseButton::LEFT);
    update(MouseButton::RIGHT);
    update(MouseButton::MIDDLE);
}

void MouseEventHandler::update(MouseButton button) {
    auto btn = static_cast<ImGuiMouseButton>(button);
    Vec2 winPos = ImGui::GetWindowPos();
    Vec2 cursorPos = ImGui::GetMousePos();
    Vec2 winCursorPos = cursorPos - winPos;

    if (ImGui::IsMouseDown(btn)) {
        if (m_onPress) {
            m_onPress(button, winCursorPos.x, winCursorPos.y);
        }
    }

    if (ImGui::IsMouseReleased(btn)) {
        if (m_onRelease) {
            m_onRelease(button, winCursorPos.x, winCursorPos.y);
        }

        if (m_dragStates[btn] == DragState::DRGSTARTED || m_dragStates[btn] == DragState::DRGMOVED) {
            if (m_onDragEnd) {
                m_onDragEnd(button, m_dragStartPos.x, m_dragStartPos.y, m_lastPos.x, m_lastPos.y,
                            winCursorPos.x, winCursorPos.y);
            }
            m_dragStates[btn] = DragState::DRGENDED;
        } else {
            if (m_onClick) {
                m_onClick(button, winCursorPos.x, winCursorPos.y);
            }
        }
    }

//    if (ImGui::IsMouseClicked(btn)) {
//        if (m_onClick) {
//            m_onClick(button, winCursorPos.x, winCursorPos.y);
//        }
//    }

    if (ImGui::IsMouseDragging(btn)) {
        if (m_dragStates[btn] != DragState::DRGSTARTED && m_dragStates[btn] != DragState::DRGMOVED) {
            m_dragStartPos = winCursorPos;
            if (m_onDragStart) {
                m_onDragStart(button, m_dragStartPos.x, m_dragStartPos.y);
            }
            m_dragStates[btn] = DragState::DRGSTARTED;
        } else {
            if (m_onDragMove) {
                m_onDragMove(button, m_dragStartPos.x, m_dragStartPos.y, m_lastPos.x, m_lastPos.y,
                             winCursorPos.x, winCursorPos.y);
            }
            m_dragStates[btn] = DragState::DRGMOVED;
        }
    }

    m_lastPos = winCursorPos;
}
