#include <QApplication>
#include <QWidget>
#include <QPainter>
#include <QPen>
#include <QBrush>
#include <QTimer>
#include <QKeyEvent>
#include <cmath>
#include <iostream>

class PaintWidget : public QWidget {
 public:
  void keyPressEvent(QKeyEvent *event) override {
    if (event->key() == Qt::Key_Space) {
      batAngle = 90 + 20;
      if (deltaTheta > 0) deltaTheta = -2;
      deltaTheta -= 0.5 * speedOfGame;
      if (deltaTheta < -20 * speedOfGame) deltaTheta = -20 * speedOfGame;
      spaceHeld = 1;
    }
    if (event->key() == Qt::Key_S) {
      respawnBall = 1;
    }

    if (event->key() == Qt::Key_Up) {
      personY -= 20;
      if (personY < 70) personY = 70;
    }
    if (event->key() == Qt::Key_Down) {
      personY += 20;
      if (personY > height() - 80) personY = height() - 80;
    }
    QWidget::keyPressEvent(event);
  }
  void keyReleaseEvent(QKeyEvent *event) override {
    if (event->key() == Qt::Key_Space) {
      spaceHeld = 0;
    }
    if (event->key() == Qt::Key_S) {
      respawnBall = 0;
    }
    if (event->key() == Qt::Key_Up) {
    }
    if (event->key() == Qt::Key_Down) {
    }
    QWidget::keyReleaseEvent(event);
  }

  PaintWidget(QWidget *parent = nullptr) : QWidget(parent), batAngle(0), deltaTheta(2) {
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &PaintWidget::onTimeout);
    timer->start(16);
  }

 protected:
  void paintEvent(QPaintEvent *) override {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // Draw background
    painter.fillRect(rect(), Qt::green);

    // Shooter
    painter.setBrush(QBrush(Qt::gray));
    painter.drawRect(1536, shooterY, 100, 150);

    // Person
    painter.setBrush(QColor(255, 218, 185));
    painter.drawRect(480, personY - 70, 50, 50);
    painter.setBrush(QColor(255, 165, 0));
    painter.drawRect(480, personY - 20, 50, 100);

    // Bat
    painter.save();
    painter.translate(505, personY);
    painter.rotate(batAngle);
    painter.setBrush(QColor(222, 184, 135));
    painter.drawRect(0, -5, 200, 10);
    painter.restore();

    // The shooting ball
    painter.save();
    painter.setBrush(QBrush(Qt::red));
    if (ballPosX < -25 or ballPosX > width() or ballPosY > height() or ballPosY < -25 or
        respawnBall)
      ballPosX = IniPosX, ballVX = -5, ballVY = 0, ballPosY = shooterY + 62.5, ballHit = 0;
    painter.drawEllipse(ballPosX, ballPosY, 25, 25);
    painter.restore();

    // The bar
    if (spaceHeld) {
      painter.setBrush(QBrush(Qt::red));
      painter.drawRect(192, height() - 50, 192 * 8 * (-deltaTheta) / (20 * speedOfGame), 20);
    }

    // Ball hits the bat!
    if (!spaceHeld and !ballHit) {
      double deltaX = 505 - ballPosX;
      double deltaY = personY - 5 - ballPosY;
      double distance = sqrt(deltaX * deltaX + deltaY * deltaY);

      double theta = atan(deltaY / deltaX);
      theta *= 180 / M_PI;

      // std::cout << abs(theta - batAngle) << ' ' << distance << std::endl;

      if (abs(theta - batAngle) <= 10 and distance < 195 and deltaX < 0) {
        ballVY = (deltaTheta * distance / 50) * cos(abs(batAngle) * (M_PI / 180));
        ballVX = (-deltaTheta * distance / 50) * sin(abs(batAngle) * (M_PI / 180));
        ballHit = 1;
      }
    }
  }
  void onTimeout() {
    if (!spaceHeld) batAngle += deltaTheta;
    if (batAngle >= 90 + 20 and deltaTheta > 0) deltaTheta = -2 * speedOfGame;
    if (batAngle <= -90 and deltaTheta < 0) deltaTheta = 2 * speedOfGame;
    ballPosX += ballVX * speedOfGame;
    ballPosY += ballVY * speedOfGame;
    shooterY += shooterDeltaY * speedOfGame;
    if (shooterY < 0) shooterDeltaY *= -1;
    if (shooterY > height() - 150) shooterDeltaY *= -1;
    // speedOfGame += 0.001;
    update();
  }

  qreal ballVX = -5, ballVY = 0, ballPosX = 1536 + 12.5, ballPosY = 486 + 50 + 12.5,
        IniPosX = 1536 + 12.5, IniPosY = 486 + 50 + 12.5, batAngle, deltaTheta, ballHit = 0,
        speedOfGame = 1, personY = 486, shooterY = 486, shooterDeltaY = 5;
  bool spaceHeld = 0, respawnBall = 0;
};

int main(int argc, char *argv[]) {
  QApplication app(argc, argv);
  PaintWidget w;
  w.showFullScreen();
  return app.exec();
}
