//
// Created by 26798 on 2025/9/27.
//

#ifndef CHECKBUTTONGROUP_H
#define CHECKBUTTONGROUP_H


#include "CheckButton.h"

class CheckButtonGroup {
public:
    explicit CheckButtonGroup(int buttonsPerLine = 2) : m_buttonsPerLine(buttonsPerLine) {};

    int addButton(const std::string& label, const ImVec2& size = ImVec2(0, 0),
                  const CheckButton::OnCheckedCallback& onChecked = nullptr,
                  const CheckButton::OnUncheckedCallback& onUnchecked = nullptr);

    void checkButton(int index);

    void render();

private:
    using ButtonIter = std::vector<CheckButton>::iterator;

    std::vector<CheckButton> m_buttons;
    ButtonIter m_checkedButton{m_buttons.end()};
    std::vector<CheckButton::OnCheckedCallback> m_onCheckeds;
    std::vector<CheckButton::OnUncheckedCallback> m_onUncheckeds;
    int m_buttonsPerLine{2};
};


#endif //CHECKBUTTONGROUP_H
