#include "canvas.h"
#include <QPainter>
#include <QMouseEvent>
#include <QInputDialog>
#include <QLineEdit>
#include <QPen>
#include <QColor>
#include <QString>
#include <QRectF>
#include <QPoint>
#include <vector>


MindMapCanvas::MindMapCanvas(MindMap& map, QWidget* parent): QWidget(parent), mapp(map), selectedId(-1){}

int MindMapCanvas::getSelectedId() {
    return selectedId;
}

void MindMapCanvas::clearSelection() {
    selectedId = -1;
    update();
}

int MindMapCanvas::nodeAt(int x, int y) {
    std::vector<Node> nodes = mapp.get_all_nodes();
    for (int i = 0; i < nodes.size(); ++i) {
        if (x >= nodes[i].x && x <= nodes[i].x + 100 &&
            y >= nodes[i].y && y <= nodes[i].y + 40)
            return nodes[i].id;
    }
    return -1;
}

void MindMapCanvas::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        selectedId = nodeAt(event->pos().x(), event->pos().y());
        update();
    }
    QWidget::mousePressEvent(event);
}

void MindMapCanvas::mouseDoubleClickEvent(QMouseEvent* event) {
    QPoint pos = event->pos();
    if (event->button() == Qt::LeftButton) {
        int id = nodeAt(pos.x(), pos.y());
        if (id != -1) {
            QString old_text;
            std::vector<Node> nodes = mapp.get_all_nodes();
            for (int i = 0; i < nodes.size(); ++i) {
                if (nodes[i].id == id) {
                    old_text = QString::fromStdString(nodes[i].text);
                    break;
                }
            }
            bool ok = false;
            QString newText = QInputDialog::getText(this, "изменить узел", "текст:", QLineEdit::Normal, old_text, &ok);
            if (ok && !newText.isEmpty()) {
                mapp.set_text(id, newText.toStdString());
                update();
            }
        }
    }
    QWidget::mouseDoubleClickEvent(event);
}

void MindMapCanvas::paintEvent(QPaintEvent* event) {
    QWidget::paintEvent(event);
    std::vector<Node> nodes = mapp.get_all_nodes();
    QPainter p(this);
    p.setPen(QPen(Qt::darkGray, 2));
    for (int i = 0; i < nodes.size(); ++i) {
        if (nodes[i].parent_id != -1) {
            for (int j = 0; j < nodes.size(); ++j) {
                if (nodes[j].id == nodes[i].parent_id) {
                    p.drawLine(nodes[j].x + 50, nodes[j].y + 20,
                            nodes[i].x + 50, nodes[i].y + 20);
                    break;
                }
            }
        }
    }
    for (int i = 0; i < nodes.size(); ++i) {
        QRectF r(nodes[i].x, nodes[i].y, 100, 40);
        if (nodes[i].id == selectedId) {
            p.setPen(QPen(Qt::magenta, 3));
            p.setBrush(QColor(255, 105, 180));
        } else {
            p.setPen(QPen(Qt::black, 1));
            p.setBrush(QColor(255, 192, 203));
        }
        p.drawRoundedRect(r, 8, 8);
        p.setPen(Qt::black);
        p.drawText(r, Qt::AlignCenter, QString::fromStdString(nodes[i].text));
    }
}