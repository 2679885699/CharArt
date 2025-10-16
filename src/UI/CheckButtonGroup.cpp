//
// Created by 26798 on 2025/9/27.
//

#include "CheckButtonGroup.h"

int CheckButtonGroup::addButton(const std::string &label, const ImVec2 &size,
                                const CheckButton::OnCheckedCallback &onChecked,
                                const CheckButton::OnUncheckedCallback &onUnchecked) {
    m_buttons.emplace_back(label, size);
    m_checkedButton = m_buttons.end();
    m_onCheckeds.push_back(onChecked);
    m_onUncheckeds.push_back(onUnchecked);

    auto index = static_cast<int>(m_buttons.size() - 1);
    m_buttons.back().setOnChecked([onChecked, index, this]() {
        if (m_checkedButton != m_buttons.end()) {
            m_checkedButton->setChecked(false);
        }
        m_checkedButton = m_buttons.begin() + index;
        if (onChecked) {
            onChecked();
        }
    });
    m_buttons.back().setOnUnchecked([onUnchecked, this]() {
        m_checkedButton = m_buttons.end();
        if (onUnchecked) {
            onUnchecked();
        }
    });
    return index;
}

void CheckButtonGroup::checkButton(int index) {
    if (m_checkedButton != m_buttons.end()) {
        m_checkedButton->setChecked(false);
        if (m_onUncheckeds[m_checkedButton - m_buttons.begin()]) {
            m_onUncheckeds[m_checkedButton - m_buttons.begin()]();
        }
    }
    m_checkedButton = m_buttons.begin() + index;
    m_checkedButton->setChecked(true);
    if (m_onCheckeds[index]) {
        m_onCheckeds[index]();
    }
}

void CheckButtonGroup::render() {
    for (size_t i = 0; i < m_buttons.size(); i++) {
        m_buttons[i].render();
        if (i % m_buttonsPerLine != m_buttonsPerLine - 1 && i != m_buttons.size() - 1) {
            ImGui::SameLine();
        }
    }
    ImGui::NewLine();
}
