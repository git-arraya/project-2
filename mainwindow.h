#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QComboBox>
#include <QListView>
#include <QListWidget>
#include <QTableWidget>
#include <QSlider>
#include <QScrollBar>
#include <QLabel>
#include <QStringListModel>
#include "plotwidget.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);

private slots:
    void applyRanges();

private:
    void setupUserInterface();
    void loadInitialData();

    PlotWidget *m_plotWidget;
    QLineEdit *m_editMinX, *m_editMaxX, *m_editMinY, *m_editMaxY;
    QPushButton *m_btnApply, *m_btnLoadImage;

    QComboBox *m_comboFunc;
    QListView *m_listViewStyles;
    QListWidget *m_listWidgetColors;
    QTableWidget *m_tableWidgetData;

    QSlider *m_sliderThickness;
    QScrollBar *m_scrollBarX;
    QLabel *m_imageLabel;

    QStringListModel *m_styleModel;
};

#endif // MAINWINDOW_H
