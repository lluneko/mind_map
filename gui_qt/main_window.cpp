#include <QFileDialog>
#include <QMessageBox>
#include <QInputDialog>
#include <QLineEdit>
#include <vector>
#include "main_window.h"
#include "core/map_in_file.h"

MainWindow::MainWindow(): canvas(map, this), btnAdd("добавить узел", this), 
    btnRemove("удалить узел", this), btnOpen("открыть файл", this), 
    btnSave("сохранить файл", this) {
    setWindowTitle("mind map");
    resize(800, 600);
    canvas.setGeometry(10, 10, 600, 550);
    canvas.setStyleSheet("background: white; border: 5px solid pink;");
    btnAdd.setGeometry(620, 10, 160, 30);
    btnRemove.setGeometry(620, 50, 160, 30);
    btnOpen.setGeometry(620, 90, 160, 30);
    btnSave.setGeometry(620, 130, 160, 30);
    connect(&btnAdd,    &QPushButton::clicked, this, &MainWindow::onAddNode);
    connect(&btnRemove, &QPushButton::clicked, this, &MainWindow::onRemoveNode);
    connect(&btnOpen,   &QPushButton::clicked, this, &MainWindow::onOpenFile);
    connect(&btnSave,   &QPushButton::clicked, this, &MainWindow::onSaveFile);
}

void MainWindow::onAddNode() {
    bool ok = false;
    QString text = QInputDialog::getText(this, "новый узел", "текст:", QLineEdit::Normal, "", &ok);
    if (!ok || text.isEmpty()) return;
    try {
        std::vector<Node> nodes = map.get_all_nodes();
        if (nodes.empty()) {
            map.add_root(text.toStdString(), 100, 100);
        } else {
            int parentId = canvas.getSelectedId();
            if (parentId == -1) parentId = nodes[0].id;
            int parentFind = -1;
            for (int i = 0; i < nodes.size(); ++i) {
                if (nodes[i].id == parentId) {
                    parentFind = i;
                    break;
                }
            }
            if (parentFind == -1) {
                QMessageBox::warning(this, "ошибка", "родитель не найден");
                return;
            }
            int childCount = 0;
            for (int i = 0; i < nodes.size(); ++i) {
                if (nodes[i].parent_id == parentId)
                    childCount++;
            }
            int x = nodes[parentFind].x + 140;
            int y = nodes[parentFind].y + 50 * childCount;
            map.add_child(parentId, text.toStdString(), x, y);
        }
        canvas.update();
    }
    catch (std::exception& e) {
        QMessageBox::warning(this, "ошибка", e.what());
    }
}

void MainWindow::onRemoveNode() {
    int id = canvas.getSelectedId();
    if (id == -1) {
        QMessageBox::warning(this, "удаление", "сначала нажмите на узел");
        return;
    }
    try {
        map.remove_node(id);
        canvas.clearSelection();
        canvas.update();
    }
    catch (std::exception& e) {
        QMessageBox::warning(this, "ошибка", e.what());
    }
}

void MainWindow::onOpenFile() {
    QString path = QFileDialog::getOpenFileName(this, "открыть", "", "*.txt");
    if (path.isEmpty()) return;
    try {
        map = load_map(path.toStdString());
        canvas.clearSelection();
        canvas.update();
    }
    catch (std::exception& e) {
        QMessageBox::critical(this, "ошибка", e.what());
    }
}

void MainWindow::onSaveFile() {
    QString path = QFileDialog::getSaveFileName(this, "сохранить", "", "*.txt");
    if (path.isEmpty()) return;
    try {
        save_map(map, path.toStdString());
    }
    catch (std::exception& e) {
        QMessageBox::critical(this, "ошибка", e.what());
    }
}
