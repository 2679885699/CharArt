//
// Created by 26798 on 2025/9/21.
//

#ifndef MAINWIDGET_H
#define MAINWIDGET_H


#include "CheckButtonGroup.h"
#include "CanvasWidget.h"
#include "FileDialog.h"

class MainWidget {
public:
    MainWidget();

    void render();

private:
    CheckButtonGroup m_toolGroup;
    CanvasWidget m_canvasWidget;
    FileDialog m_saveImageFileDialog{
        "Save As Image",
        ImVec2(600, 400),
        false,
        "Image (*.png)|*.png|(*.PNG)|*.PNG|(*.bmp)|*.bmp|(*.BMP)|*.BMP|(*.jpg)|*.jpg|(*.JPG)|*.JPG|(*.jpeg)|*.jpeg|(*.JPEG)|*.JPEG"
    };
};


#endif //MAINWIDGET_H
