#include <QApplication>
#include <QPainter>
#include <QPaintEvent>

class Physics : public QWidget {
 protected:
  void paintEvent(QPaintEvent *) override {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // Draw background
    painter.fillRect(rect(), Qt::green);

    // Rectangle with pen/brush
    // painter.setPen(QPen(Qt::gray, 3));
    painter.setBrush(QBrush(Qt::gray));
    painter.drawRect(1536, 486, 100, 150);
    // 960
    //  Ellipse with dashed pen
    // painter.setPen(QPen(Qt::red, 2));
    painter.setBrush(QBrush(Qt::red));
    painter.drawEllipse(1536 + 50, 486, 50, 50);

    // Rotated line
    painter.save();
    painter.translate(1000, 500);
    painter.rotate(45);
    painter.setPen(QPen(Qt::blue, 4));
    painter.drawLine(0, 0, 100, 0);
    painter.restore();

    // Text
    painter.setPen(Qt::black);
    painter.setFont(QFont("Arial", 14));
    painter.drawText(20, 200, "Project");
  }
};