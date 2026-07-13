#include "mainwindow.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QFormLayout>
#include <QTabWidget>
#include <QHeaderView>
#include <QFileDialog>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setupUserInterface();
    loadInitialData();
    setWindowTitle("UP_2: Графики гиперболических функций");
    resize(1050, 650);
}

void MainWindow::setupUserInterface() {
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);
    QTabWidget *tabs = new QTabWidget(this);
    mainLayout->addWidget(tabs, 3);


    QWidget *tabGraph = new QWidget();
    QHBoxLayout *graphLayout = new QHBoxLayout(tabGraph);

    m_plotWidget = new PlotWidget(this);
    graphLayout->addWidget(m_plotWidget, 2);

    QWidget *panelSettings = new QWidget();
    QVBoxLayout *panelLayout = new QVBoxLayout(panelSettings);
    QFormLayout *formLayout = new QFormLayout();


    m_editMinX = new QLineEdit("-3.0");
    m_editMaxX = new QLineEdit("3.0");
    m_editMinY = new QLineEdit("-6.0");
    m_editMaxY = new QLineEdit("6.0");
    formLayout->addRow("Минимум X:", m_editMinX);
    formLayout->addRow("Максимум X:", m_editMaxX);
    formLayout->addRow("Минимум Y:", m_editMinY);
    formLayout->addRow("Максимум Y:", m_editMaxY);

    m_btnApply = new QPushButton("Обновить график");
    formLayout->addRow(m_btnApply);

    m_comboFunc = new QComboBox();
    m_comboFunc->addItems({"sh(x) - Синус", "ch(x) - Косинус", "th(x) - Тангенс"});
    formLayout->addRow("Функция:", m_comboFunc);

    m_listViewStyles = new QListView();
    m_styleModel = new QStringListModel(QStringList({"Сплошная линия", "Пунктир", "Точки"}), this);
    m_listViewStyles->setModel(m_styleModel);
    m_listViewStyles->setFixedHeight(65);
    formLayout->addRow("Стиль линии:", m_listViewStyles);

    m_sliderThickness = new QSlider(Qt::Horizontal);
    m_sliderThickness->setRange(1, 8);
    m_sliderThickness->setValue(2);
    formLayout->addRow("Толщина:", m_sliderThickness);

    panelLayout->addLayout(formLayout);

    m_scrollBarX = new QScrollBar(Qt::Horizontal);
    m_scrollBarX->setRange(-20, 20);
    m_scrollBarX->setValue(0);
    panelLayout->addWidget(new QLabel("Сдвиг по оси X:"));
    panelLayout->addWidget(m_scrollBarX);

    graphLayout->addWidget(panelSettings, 1);
    tabs->addTab(tabGraph, "Интерактивный График");


    QWidget *tabData = new QWidget();
    QGridLayout *gridLayout = new QGridLayout(tabData);

    m_listWidgetColors = new QListWidget();
    m_listWidgetColors->addItems({"Синий цвет линии", "Красный цвет линии", "Черный цвет линии"});
    gridLayout->addWidget(new QLabel("Цветовая палитра (QListWidget):"), 0, 0);
    gridLayout->addWidget(m_listWidgetColors, 1, 0);


    m_tableWidgetData = new QTableWidget(3, 3);
    m_tableWidgetData->setHorizontalHeaderLabels({"Функция", "Константа", "Миниатюра"});
    m_tableWidgetData->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    gridLayout->addWidget(new QLabel("Сводная таблица (QTableWidget):"), 0, 1);
    gridLayout->addWidget(m_tableWidgetData, 1, 1);

    tabs->addTab(tabData, "База Данных");


    QWidget *rightPanel = new QWidget();
    QVBoxLayout *rightLayout = new QVBoxLayout(rightPanel);
    m_btnLoadImage = new QPushButton("Загрузить картинку...");
    m_imageLabel = new QLabel("Нет изображения");
    m_imageLabel->setFrameStyle(QFrame::Box | QFrame::Plain);
    m_imageLabel->setAlignment(Qt::AlignCenter);
    m_imageLabel->setFixedSize(180, 180);

    rightLayout->addWidget(m_btnLoadImage);
    rightLayout->addWidget(m_imageLabel);
    rightLayout->addStretch();
    mainLayout->addWidget(rightPanel, 0);


    connect(m_btnApply, &QPushButton::clicked, this, &MainWindow::applyRanges);

    connect(m_comboFunc, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int index){
        m_plotWidget->setFunction(static_cast<HyperbolicFunc>(index));
    });

    connect(m_sliderThickness, &QSlider::valueChanged, this, [this](int val){
        m_plotWidget->setLineSettings(Qt::SolidLine, val, Qt::blue);
    });

    connect(m_scrollBarX, &QScrollBar::valueChanged, this, [this](int val){
        double offset = val * 0.3;
        m_plotWidget->setRanges(-3.0 + offset, 3.0 + offset, -6.0, 6.0);
    });

    connect(m_listWidgetColors, &QListWidget::currentRowChanged, this, [this](int row){
        QColor col = (row == 1) ? Qt::red : ((row == 2) ? Qt::black : Qt::blue);
        m_plotWidget->setLineSettings(Qt::SolidLine, m_sliderThickness->value(), col);
    });

    connect(m_listViewStyles->selectionModel(), &QItemSelectionModel::selectionChanged, this, [this](){
        int r = m_listViewStyles->currentIndex().row();
        Qt::PenStyle s = (r == 1) ? Qt::DashLine : ((r == 2) ? Qt::DotLine : Qt::SolidLine);
        m_plotWidget->setLineSettings(s, m_sliderThickness->value(), Qt::blue);
    });

    connect(m_btnLoadImage, &QPushButton::clicked, this, [this](){
        QString path = QFileDialog::getOpenFileName(this, "Выбрать файл", "", "Изображения (*.png *.jpg)");
        if (!path.isEmpty()) {
            QPixmap p(path);
            m_imageLabel->setPixmap(p.scaled(m_imageLabel->size(), Qt::KeepAspectRatio));
        }
    });
}

void MainWindow::loadInitialData() {
    QStringList names = {"sh(x)", "ch(x)", "th(x)"};
    QList<double> asymptotes = {0.0, 1.0, 1.0};

    for (int i = 0; i < 3; ++i) {
        m_tableWidgetData->setItem(i, 0, new QTableWidgetItem(names[i]));
        m_tableWidgetData->setItem(i, 1, new QTableWidgetItem(QString::number(asymptotes[i])));


        QPixmap cellPix(16, 16);
        cellPix.fill(i == 0 ? Qt::blue : (i == 1 ? Qt::red : Qt::black));
        QTableWidgetItem *iconItem = new QTableWidgetItem();
        iconItem->setIcon(QIcon(cellPix));
        m_tableWidgetData->setItem(i, 2, iconItem);
    }
}

void MainWindow::applyRanges() {
    double minX = m_editMinX->text().toDouble();
    double maxX = m_editMaxX->text().toDouble();
    double minY = m_editMinY->text().toDouble();
    double maxY = m_editMaxY->text().toDouble();
    m_plotWidget->setRanges(minX, maxX, minY, maxY);
}
