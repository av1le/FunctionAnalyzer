#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QListWidget>
#include <QLabel>
#include <QCheckBox>
#include <QComboBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QTabWidget>
#include <QTextEdit>
#include <vector>
#include <memory>

#include "graphwidget.h"
#include "mathparser.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
    
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    
private slots:
    void addFunction();
    void removeFunction();
    void clearAll();
    void findRoots();
    void findExtremums();
    void findIntersections();
    void calculateIntegral();
    void exportToPNG();
    void exportToCSV();
    void updateCoordinates(double x, double y);
    void toggleDarkMode();
    void resetView();
    void onFunctionItemChanged(QListWidgetItem* item);
    void onFunctionItemClicked(QListWidgetItem* item);
    
private:
    // UI элементы
    GraphWidget *graphWidget;
    QLineEdit *functionInput;
    QPushButton *addButton;
    QPushButton *removeButton;
    QPushButton *clearButton;
    QListWidget *functionList;
    QLabel *coordinatesLabel;
    QTextEdit *analysisOutput;
    
    // Панель настроек
    QDoubleSpinBox *xMinSpin;
    QDoubleSpinBox *xMaxSpin;
    QDoubleSpinBox *yMinSpin;
    QDoubleSpinBox *yMaxSpin;
    QCheckBox *gridCheckBox;
    QCheckBox *axesCheckBox;
    QCheckBox *darkModeCheckBox;
    
    // Панель анализа
    QPushButton *findRootsButton;
    QPushButton *findExtremumsButton;
    QPushButton *findIntersectionsButton;
    QPushButton *integrateButton;
    
    // Парсер
    std::unique_ptr<MathParser> parser;
    
    // Темная тема
    bool isDarkMode;
    
    // Методы
    void setupUI();
    void setupConnections();
    void applyStyles();
    void applyDarkMode();
    void applyLightMode();
    QColor getNextColor();
    
    // Счетчик для цветов
    int colorIndex;
    std::vector<QColor> colors;
};

#endif // MAINWINDOW_H
