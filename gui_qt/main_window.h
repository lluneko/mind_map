#pragma once
#include <QMainWindow>
#include <QPushButton>
#include <QWidget>
#include "core/mind_map.h"
#include "canvas.h"


class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow();
private slots:
    void onAddNode();
    void onRemoveNode();
    void onOpenFile();
    void onSaveFile();
private:
    MindMap map;
    MindMapCanvas canvas;
    QPushButton btnAdd;
    QPushButton btnRemove;
    QPushButton btnOpen;
    QPushButton btnSave;
};