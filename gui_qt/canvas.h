#pragma once
#include <QWidget>
#include "core/mind_map.h"


class MindMapCanvas : public QWidget {
public:
    MindMapCanvas(MindMap& map, QWidget* parent);
    int getSelectedId();
    void clearSelection();
protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseDoubleClickEvent(QMouseEvent* event) override;
private:
    int nodeAt(int x, int y);
    MindMap& mapp;
    int selectedId;
};