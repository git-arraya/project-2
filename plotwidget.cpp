#include "plotwidget.h"
#include <QPainter>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QMenu>
#include <QPainterPath>
#include <cmath>

PlotWidget::PlotWidget(QWidget *parent) : QWidget(parent), m_circlePos(60, 120) {
    setFocusPolicy(Qt::StrongFocus);
    setMouseTracking(true);
}

void PlotWidget::setRanges(double minX, double maxX, double minY, double maxY) {
    m_minX = minX; m_maxX = maxX; m_minY = minY; m_maxY = maxY;
    update();
}

void PlotWidget::setFunction(HyperbolicFunc func) {
    m_currentFunc = func;
    update();
}

void PlotWidget::setLineSettings(Qt::PenStyle style, int thickness, QColor color) {
    m_lineStyle = style; m_lineThickness = thickness; m_lineColor = color;
    update();
}

double PlotWidget::calculateFunc(double x) {
    switch (m_currentFunc) {
    case HyperbolicFunc::Sinh: return std::sinh(x);
    case HyperbolicFunc::Cosh: return std::cosh(x);
    case HyperbolicFunc::Tanh: return std::tanh(x);
    }
    return 0.0;
}

void PlotWidget::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    QRect plotRect(15, 40, width() - 30, height() - 60);
    painter.setPen(QPen(Qt::black, 1, Qt::DashLine));
    painter.drawRect(plotRect);


    auto toScreenX = [&](double x) {
        return plotRect.left() + (x - m_minX) / (m_maxX - m_minX) * plotRect.width();
    };
    auto toScreenY = [&](double y) {
        return plotRect.bottom() - (y - m_minY) / (m_maxY - m_minY) * plotRect.height();
    };


    painter.setPen(QPen(Qt::lightGray, 1, Qt::SolidLine));
    double zeroX = toScreenX(0.0);
    double zeroY = toScreenY(0.0);
    if (zeroX >= plotRect.left() && zeroX <= plotRect.right()) painter.drawLine(zeroX, plotRect.top(), zeroX, plotRect.bottom());
    if (zeroY >= plotRect.top() && zeroY <= plotRect.bottom()) painter.drawLine(plotRect.left(), zeroY, plotRect.right(), zeroY);


    painter.setPen(QPen(m_lineColor, m_lineThickness, m_lineStyle));
    QPainterPath path;
    bool first = true;

    for (int px = plotRect.left(); px <= plotRect.right(); ++px) {
        double x = m_minX + (double)(px - plotRect.left()) / plotRect.width() * (m_maxX - m_minX);
        double y = calculateFunc(x);
        double py = toScreenY(y);

        if (py >= plotRect.top() && py <= plotRect.bottom()) {
            if (first) { path.moveTo(px, py); first = false; }
            else { path.lineTo(px, py); }
        } else {
            first = true;
        }
    }
    painter.drawPath(path);


    painter.setPen(QPen(Qt::darkCyan, 2, Qt::SolidLine));
    painter.setBrush(QBrush(Qt::yellow));
    painter.drawEllipse(m_circlePos, 15, 15);


    QFont textFont("Sans-Serif", 9, QFont::Bold);
    painter.setFont(textFont);
    painter.setPen(Qt::darkBlue);
    painter.drawText(20, 25, QString("Диапазон X: [%1 : %2] | Y: [%3 : %4]").arg(m_minX).arg(m_maxX).arg(m_minY).arg(m_maxY));
}

void PlotWidget::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::RightButton) {
        QMenu contextMenu(this);
        QAction *actionReset = contextMenu.addAction("Вернуть фигуру в центр");
        connect(actionReset, &QAction::triggered, this, [this]() {
            m_circlePos = QPoint(width()/2, height()/2);
            update();
        });
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        contextMenu.exec(event->globalPosition().toPoint());
#else
        contextMenu.exec(event->globalPos());
#endif
    } else if (event->button() == Qt::LeftButton) {
        if (QLineF(event->pos(), m_circlePos).length() < 20) {
            m_isDragging = true;
        }
    }
}

void PlotWidget::mouseMoveEvent(QMouseEvent *event) {
    if (m_isDragging && (event->buttons() & Qt::LeftButton)) {
        m_circlePos = event->pos();
        update();
    }
}

void PlotWidget::keyPressEvent(QKeyEvent *event) {
    int step = 8;
    if (event->key() == Qt::Key_Left)  m_circlePos.setX(m_circlePos.x() - step);
    if (event->key() == Qt::Key_Right) m_circlePos.setX(m_circlePos.x() + step);
    if (event->key() == Qt::Key_Up)    m_circlePos.setY(m_circlePos.y() - step);
    if (event->key() == Qt::Key_Down)  m_circlePos.setY(m_circlePos.y() + step);
    update();
}
