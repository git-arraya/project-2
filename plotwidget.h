#ifndef PLOTWIDGET_H
#define PLOTWIDGET_H

#include <QWidget>
#include <QPen>
#include <QBrush>
#include <QPoint>

enum class HyperbolicFunc { Sinh, Cosh, Tanh };

class PlotWidget : public QWidget {
    Q_OBJECT
public:
    explicit PlotWidget(QWidget *parent = nullptr);

    void setRanges(double minX, double maxX, double minY, double maxY);
    void setFunction(HyperbolicFunc func);
    void setLineSettings(Qt::PenStyle style, int thickness, QColor color);


    double calculateFunc(double x);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private:
    double m_minX = -3.0, m_maxX = 3.0;
    double m_minY = -5.0, m_maxY = 5.0;

    HyperbolicFunc m_currentFunc = HyperbolicFunc::Sinh;

    Qt::PenStyle m_lineStyle = Qt::SolidLine;
    int m_lineThickness = 2;
    QColor m_lineColor = Qt::blue;


    QPoint m_circlePos;
    bool m_isDragging = false;
};

#endif // PLOTWIDGET_H
