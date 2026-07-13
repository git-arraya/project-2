#include <QtTest/QtTest>
#include "plotwidget.h"
#include <cmath>

class TestUP2Project : public QObject {
    Q_OBJECT

private slots:
    void testHyperbolicMath() {
        PlotWidget widget;

        widget.setFunction(HyperbolicFunc::Sinh);
        QCOMPARE(widget.calculateFunc(0.0), 0.0);

        widget.setFunction(HyperbolicFunc::Cosh);
        QCOMPARE(widget.calculateFunc(0.0), 1.0);
    }

    void testMathLimits() {
        PlotWidget widget;
        widget.setFunction(HyperbolicFunc::Tanh);

        double largeValue = widget.calculateFunc(100.0);
        QVERIFY(largeValue > 0.99 && largeValue <= 1.0);
    }
};

QTEST_MAIN(TestUP2Project)
#include "test_main.moc"
