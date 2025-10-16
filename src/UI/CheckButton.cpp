//
// Created by 26798 on 2025/9/27.
//

#include "CheckButton.h"

void CheckButton::render() {
    if (m_checked) {
        ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(ImGuiCol_ButtonActive));
    } else {
        ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(ImGuiCol_Button));
    }

    if (ImGui::Button(m_label.c_str(), m_size)) {
        if (m_checked && m_onUnchecked) {
            m_onUnchecked();
        } else if (!m_checked && m_onChecked) {
            m_onChecked();
        }
        m_checked = !m_checked;
    }

    ImGui::PopStyleColor();
}
