//
// Created by 26798 on 2025/9/21.
//

#ifndef MAINWIDGET_H
#define MAINWIDGET_H


#include "CheckButtonGroup.h"
#include "CanvasWidget.h"

class MainWidget {
public:
    MainWidget();

    void render();

private:
    CheckButtonGroup m_toolGroup;
    CanvasWidget m_canvasWidget;
};


#endif //MAINWIDGET_H
