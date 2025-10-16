//
// Created by 26798 on 2025/9/27.
//

#ifndef CHECKBUTTON_H
#define CHECKBUTTON_H


#include <string>
#include <functional>
#include "imgui.h"

class CheckButton {
public:
    using OnCheckedCallback = std::function<void()>;
    using OnUncheckedCallback = std::function<void()>;

    explicit CheckButton(std::string label, const ImVec2 &size = ImVec2(0, 0))
        : m_label(std::move(label)), m_size(size) {}

    [[nodiscard]] bool isChecked() const { return m_checked; }

    void setChecked(bool checked) { m_checked = checked; }

    void setOnChecked(OnCheckedCallback callback) { m_onChecked = std::move(callback); }

    void setOnUnchecked(OnUncheckedCallback callback) { m_onUnchecked = std::move(callback); }

    void render();

private:
    bool m_checked{};
    std::string m_label;
    ImVec2 m_size;
    OnCheckedCallback m_onChecked{};
    OnUncheckedCallback m_onUnchecked{};
};


#endif //CHECKBUTTON_H
