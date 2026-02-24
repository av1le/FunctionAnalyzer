#include "mainwindow.h"
#include "numericalmethods.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QSplitter>
#include <QFileDialog>
#include <QMessageBox>
#include <QTextStream>
#include <QImage>
#include <QScrollArea>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QToolBar>
#include <QStatusBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), colorIndex(0), isDarkMode(false) {
    
    parser = std::make_unique<MathParser>();
    
    colors = {
        QColor("#2196F3"), QColor("#F44336"), QColor("#4CAF50"),
        QColor("#FF9800"), QColor("#9C27B0"), QColor("#00BCD4"),
        QColor("#FFEB3B"), QColor("#E91E63"), QColor("#3F51B5")
    };
    
    setupUI();
    setupConnections();
    applyStyles();
    
    setWindowTitle("Графический Анализатор Функций v1.0");
    resize(1400, 900);
}

MainWindow::~MainWindow() {
}

void MainWindow::setupUI() {
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);
    
    // Левая панель
    QWidget *leftPanel = new QWidget();
    QVBoxLayout *leftLayout = new QVBoxLayout(leftPanel);
    
    graphWidget = new GraphWidget();
    leftLayout->addWidget(graphWidget);
    
    coordinatesLabel = new QLabel("x: 0.000, y: 0.000");
    coordinatesLabel->setAlignment(Qt::AlignCenter);
    coordinatesLabel->setStyleSheet("font-size: 12px; padding: 5px; background: #F5F5F5; border-radius: 3px;");
    leftLayout->addWidget(coordinatesLabel);
    
    // Правая панель
    QWidget *rightPanel = new QWidget();
    rightPanel->setMaximumWidth(400);
    QVBoxLayout *rightLayout = new QVBoxLayout(rightPanel);
    
    QTabWidget *tabWidget = new QTabWidget();
    
    // Вкладка: Функции
    QWidget *functionsTab = new QWidget();
    QVBoxLayout *functionsLayout = new QVBoxLayout(functionsTab);
    
    QGroupBox *inputGroup = new QGroupBox("Добавить функцию");
    QVBoxLayout *inputLayout = new QVBoxLayout(inputGroup);
    
    functionInput = new QLineEdit();
    functionInput->setPlaceholderText("Например: sin(x), x^2, log(x+1)");
    functionInput->setFont(QFont("Consolas", 11));
    inputLayout->addWidget(functionInput);
    
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    addButton = new QPushButton("➕ Добавить");
    addButton->setStyleSheet("QPushButton { background: #4CAF50; color: white; font-weight: bold; padding: 8px; border-radius: 4px; }"
                              "QPushButton:hover { background: #45a049; }");
    
    removeButton = new QPushButton("➖ Удалить");
    removeButton->setStyleSheet("QPushButton { background: #F44336; color: white; font-weight: bold; padding: 8px; border-radius: 4px; }"
                                 "QPushButton:hover { background: #da190b; }");
    
    clearButton = new QPushButton("🗑 Очистить всё");
    clearButton->setStyleSheet("QPushButton { background: #FF9800; color: white; font-weight: bold; padding: 8px; border-radius: 4px; }"
                                "QPushButton:hover { background: #e68900; }");
    
    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(removeButton);
    buttonLayout->addWidget(clearButton);
    inputLayout->addLayout(buttonLayout);
    
    functionsLayout->addWidget(inputGroup);
    
    QGroupBox *listGroup = new QGroupBox("Функции на графике");
    QVBoxLayout *listLayout = new QVBoxLayout(listGroup);
    
    functionList = new QListWidget();
    functionList->setSelectionMode(QAbstractItemView::SingleSelection);
    listLayout->addWidget(functionList);
    
    functionsLayout->addWidget(listGroup);
    
    QLabel *examplesLabel = new QLabel(
        "<b>Примеры функций:</b><br>"
        "• sin(x), cos(x), tan(x)<br>"
        "• x^2, x^3, sqrt(x)<br>"
        "• exp(x), log(x), log10(x)<br>"
        "• abs(x), 1/x<br>"
        "• sin(x)*cos(x), x*exp(-x^2)"
    );
    examplesLabel->setStyleSheet("padding: 10px; background: #E3F2FD; border-radius: 4px; font-size: 11px;");
    functionsLayout->addWidget(examplesLabel);
    
    tabWidget->addTab(functionsTab, "📊 Функции");
    
    // Вкладка: Настройки
    QWidget *settingsTab = new QWidget();
    QVBoxLayout *settingsLayout = new QVBoxLayout(settingsTab);
    
    QGroupBox *xRangeGroup = new QGroupBox("Диапазон X");
    QHBoxLayout *xRangeLayout = new QHBoxLayout(xRangeGroup);
    xRangeLayout->addWidget(new QLabel("От:"));
    xMinSpin = new QDoubleSpinBox();
    xMinSpin->setRange(-1000, 1000);
    xMinSpin->setValue(-10);
    xMinSpin->setDecimals(2);
    xRangeLayout->addWidget(xMinSpin);
    xRangeLayout->addWidget(new QLabel("До:"));
    xMaxSpin = new QDoubleSpinBox();
    xMaxSpin->setRange(-1000, 1000);
    xMaxSpin->setValue(10);
    xMaxSpin->setDecimals(2);
    xRangeLayout->addWidget(xMaxSpin);
    settingsLayout->addWidget(xRangeGroup);
    
    QGroupBox *yRangeGroup = new QGroupBox("Диапазон Y");
    QHBoxLayout *yRangeLayout = new QHBoxLayout(yRangeGroup);
    yRangeLayout->addWidget(new QLabel("От:"));
    yMinSpin = new QDoubleSpinBox();
    yMinSpin->setRange(-1000, 1000);
    yMinSpin->setValue(-10);
    yMinSpin->setDecimals(2);
    yRangeLayout->addWidget(yMinSpin);
    yRangeLayout->addWidget(new QLabel("До:"));
    yMaxSpin = new QDoubleSpinBox();
    yMaxSpin->setRange(-1000, 1000);
    yMaxSpin->setValue(10);
    yMaxSpin->setDecimals(2);
    yRangeLayout->addWidget(yMaxSpin);
    settingsLayout->addWidget(yRangeGroup);
    
    QGroupBox *displayGroup = new QGroupBox("Отображение");
    QVBoxLayout *displayLayout = new QVBoxLayout(displayGroup);
    
    gridCheckBox = new QCheckBox("Показать сетку");
    gridCheckBox->setChecked(true);
    displayLayout->addWidget(gridCheckBox);
    
    axesCheckBox = new QCheckBox("Показать оси");
    axesCheckBox->setChecked(true);
    displayLayout->addWidget(axesCheckBox);
    
    darkModeCheckBox = new QCheckBox("Тёмная тема");
    darkModeCheckBox->setChecked(false);
    displayLayout->addWidget(darkModeCheckBox);
    
    settingsLayout->addWidget(displayGroup);
    
    QPushButton *resetButton = new QPushButton("🔄 Сбросить вид");
    resetButton->setStyleSheet("QPushButton { background: #2196F3; color: white; font-weight: bold; padding: 10px; border-radius: 4px; }"
                                "QPushButton:hover { background: #0b7dda; }");
    connect(resetButton, &QPushButton::clicked, this, &MainWindow::resetView);
    settingsLayout->addWidget(resetButton);
    
    settingsLayout->addStretch();
    tabWidget->addTab(settingsTab, "⚙ Настройки");
    
    // Вкладка: Анализ
    QWidget *analysisTab = new QWidget();
    QVBoxLayout *analysisLayout = new QVBoxLayout(analysisTab);
    
    QGroupBox *analysisGroup = new QGroupBox("Численный анализ");
    QVBoxLayout *analysisButtonsLayout = new QVBoxLayout(analysisGroup);
    
    findRootsButton = new QPushButton("🔍 Найти корни");
    findRootsButton->setStyleSheet("padding: 8px;");
    analysisButtonsLayout->addWidget(findRootsButton);
    
    findExtremumsButton = new QPushButton("📈 Найти экстремумы");
    findExtremumsButton->setStyleSheet("padding: 8px;");
    analysisButtonsLayout->addWidget(findExtremumsButton);
    
    findIntersectionsButton = new QPushButton("✖ Точки пересечения");
    findIntersectionsButton->setStyleSheet("padding: 8px;");
    analysisButtonsLayout->addWidget(findIntersectionsButton);
    
    integrateButton = new QPushButton("∫ Вычислить интеграл");
    integrateButton->setStyleSheet("padding: 8px;");
    analysisButtonsLayout->addWidget(integrateButton);
    
    analysisLayout->addWidget(analysisGroup);
    
    QGroupBox *outputGroup = new QGroupBox("Результаты");
    QVBoxLayout *outputLayout = new QVBoxLayout(outputGroup);
    
    analysisOutput = new QTextEdit();
    analysisOutput->setReadOnly(true);
    analysisOutput->setFont(QFont("Consolas", 10));
    analysisOutput->setMaximumHeight(300);
    outputLayout->addWidget(analysisOutput);
    
    analysisLayout->addWidget(outputGroup);
    
    QGroupBox *exportGroup = new QGroupBox("Экспорт");
    QVBoxLayout *exportLayout = new QVBoxLayout(exportGroup);
    
    QPushButton *exportPNGButton = new QPushButton("💾 Сохранить PNG");
    exportPNGButton->setStyleSheet("padding: 8px;");
    connect(exportPNGButton, &QPushButton::clicked, this, &MainWindow::exportToPNG);
    exportLayout->addWidget(exportPNGButton);
    
    QPushButton *exportCSVButton = new QPushButton("📊 Экспорт в CSV");
    exportCSVButton->setStyleSheet("padding: 8px;");
    connect(exportCSVButton, &QPushButton::clicked, this, &MainWindow::exportToCSV);
    exportLayout->addWidget(exportCSVButton);
    
    analysisLayout->addWidget(exportGroup);
    
    analysisLayout->addStretch();
    tabWidget->addTab(analysisTab, "🔬 Анализ");
    
    rightLayout->addWidget(tabWidget);
    
    mainLayout->addWidget(leftPanel, 3);
    mainLayout->addWidget(rightPanel, 1);
    
    statusBar()->showMessage("Готов к работе");
}

void MainWindow::setupConnections() {
    connect(addButton, &QPushButton::clicked, this, &MainWindow::addFunction);
    connect(removeButton, &QPushButton::clicked, this, &MainWindow::removeFunction);
    connect(clearButton, &QPushButton::clicked, this, &MainWindow::clearAll);
    connect(functionInput, &QLineEdit::returnPressed, this, &MainWindow::addFunction);
    
    connect(functionList, &QListWidget::itemChanged, this, &MainWindow::onFunctionItemChanged);
    connect(functionList, &QListWidget::itemClicked, this, &MainWindow::onFunctionItemClicked);
    
    // ИСПРАВЛЕНО: используем лямбды вместо QOverload
    connect(xMinSpin, &QDoubleSpinBox::valueChanged, this, [this](double val) {
        graphWidget->setXRange(val, xMaxSpin->value());
    });
    connect(xMaxSpin, &QDoubleSpinBox::valueChanged, this, [this](double val) {
        graphWidget->setXRange(xMinSpin->value(), val);
    });
    connect(yMinSpin, &QDoubleSpinBox::valueChanged, this, [this](double val) {
        graphWidget->setYRange(val, yMaxSpin->value());
    });
    connect(yMaxSpin, &QDoubleSpinBox::valueChanged, this, [this](double val) {
        graphWidget->setYRange(yMinSpin->value(), val);
    });
    
    connect(gridCheckBox, &QCheckBox::toggled, graphWidget, &GraphWidget::setGridVisible);
    connect(axesCheckBox, &QCheckBox::toggled, graphWidget, &GraphWidget::setAxesVisible);
    connect(darkModeCheckBox, &QCheckBox::toggled, this, &MainWindow::toggleDarkMode);
    
    connect(graphWidget, &GraphWidget::coordinatesChanged, this, &MainWindow::updateCoordinates);
    
    connect(findRootsButton, &QPushButton::clicked, this, &MainWindow::findRoots);
    connect(findExtremumsButton, &QPushButton::clicked, this, &MainWindow::findExtremums);
    connect(findIntersectionsButton, &QPushButton::clicked, this, &MainWindow::findIntersections);
    connect(integrateButton, &QPushButton::clicked, this, &MainWindow::calculateIntegral);
}

void MainWindow::addFunction() {
    QString expression = functionInput->text().trimmed();
    
    if (expression.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите функцию!");
        return;
    }
    
    if (!parser->isValid(expression.toStdString())) {
        QMessageBox::critical(this, "Ошибка", 
            QString("Некорректное выражение:\n%1")
                .arg(QString::fromStdString(parser->getError())));
        return;
    }
    
    GraphWidget::FunctionData funcData;
    funcData.expression = expression.toStdString();
    funcData.color = getNextColor();
    funcData.lineWidth = 2;
    funcData.style = Qt::SolidLine;
    funcData.visible = true;
    funcData.name = expression.toStdString();
    
    auto exprStr = expression.toStdString();
    funcData.func = [this, exprStr](double x) {
        return parser->evaluate(exprStr, x);
    };
    
    int index = graphWidget->addFunction(funcData);
    
    QListWidgetItem *item = new QListWidgetItem(functionList);
    item->setText(QString("y = %1").arg(expression));
    item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
    item->setCheckState(Qt::Checked);
    item->setData(Qt::UserRole, index);
    
    QPixmap pixmap(16, 16);
    pixmap.fill(funcData.color);
    item->setIcon(QIcon(pixmap));
    
    functionInput->clear();
    statusBar()->showMessage(QString("Добавлена функция: %1").arg(expression), 3000);
}

void MainWindow::removeFunction() {
    QListWidgetItem *currentItem = functionList->currentItem();
    
    if (!currentItem) {
        QMessageBox::information(this, "Информация", "Выберите функцию для удаления");
        return;
    }
    
    int index = currentItem->data(Qt::UserRole).toInt();
    graphWidget->removeFunction(index);
    
    delete currentItem;
    
    for (int i = 0; i < functionList->count(); i++) {
        QListWidgetItem *item = functionList->item(i);
        if (item->data(Qt::UserRole).toInt() > index) {
            item->setData(Qt::UserRole, item->data(Qt::UserRole).toInt() - 1);
        }
    }
    
    statusBar()->showMessage("Функция удалена", 2000);
}

void MainWindow::clearAll() {
    if (functionList->count() == 0) return;
    
    auto reply = QMessageBox::question(this, "Подтверждение", 
        "Удалить все функции?",
        QMessageBox::Yes | QMessageBox::No);
    
    if (reply == QMessageBox::Yes) {
        graphWidget->clearFunctions();
        graphWidget->clearMarkers();
        functionList->clear();
        analysisOutput->clear();
        statusBar()->showMessage("Всё очищено", 2000);
    }
}

void MainWindow::findRoots() {
    QListWidgetItem *currentItem = functionList->currentItem();
    if (!currentItem) {
        QMessageBox::information(this, "Информация", "Выберите функцию");
        return;
    }
    
    int index = currentItem->data(Qt::UserRole).toInt();
    auto funcData = graphWidget->exportData(index, 1000);
    
    if (funcData.empty()) {
        analysisOutput->append("❌ Ошибка: невозможно получить данные функции\n");
        return;
    }
    
    auto exprStr = currentItem->text().mid(4).toStdString();
    auto func = [this, exprStr](double x) {
        return parser->evaluate(exprStr, x);
    };
    
    double xMin = xMinSpin->value();
    double xMax = xMaxSpin->value();
    
    auto roots = NumericalMethods::findRoots(func, xMin, xMax);
    
    analysisOutput->append(QString("🔍 <b>Корни функции:</b> %1\n").arg(currentItem->text()));
    
    if (roots.empty()) {
        analysisOutput->append("   Корни не найдены\n");
    } else {
        graphWidget->clearMarkers();
        
        for (size_t i = 0; i < roots.size(); i++) {
            double x = roots[i];
            analysisOutput->append(QString("   x%1 = %2\n").arg(i+1).arg(x, 0, 'f', 6));
            
            GraphWidget::Marker marker;
            marker.x = x;
            marker.y = 0;
            marker.label = QString("x%1").arg(i+1);
            marker.color = QColor("#F44336");
            graphWidget->addMarker(marker);
        }
    }
    
    analysisOutput->append("\n");
}

void MainWindow::findExtremums() {
    QListWidgetItem *currentItem = functionList->currentItem();
    if (!currentItem) {
        QMessageBox::information(this, "Информация", "Выберите функцию");
        return;
    }
    
    auto exprStr = currentItem->text().mid(4).toStdString();
    auto func = [this, exprStr](double x) {
        return parser->evaluate(exprStr, x);
    };
    
    double xMin = xMinSpin->value();
    double xMax = xMaxSpin->value();
    
    auto extremums = NumericalMethods::findExtremums(func, xMin, xMax);
    
    analysisOutput->append(QString("📈 <b>Экстремумы функции:</b> %1\n").arg(currentItem->text()));
    
    if (extremums.empty()) {
        analysisOutput->append("   Экстремумы не найдены\n");
    } else {
        graphWidget->clearMarkers();
        
        for (const auto& ext : extremums) {
            QString type = ext.isMinimum ? "Минимум" : "Максимум";
            analysisOutput->append(QString("   %1: x = %2, y = %3\n")
                .arg(type).arg(ext.x, 0, 'f', 4).arg(ext.y, 0, 'f', 4));
            
            GraphWidget::Marker marker;
            marker.x = ext.x;
            marker.y = ext.y;
            marker.label = ext.isMinimum ? "min" : "max";
            marker.color = ext.isMinimum ? QColor("#2196F3") : QColor("#FF9800");
            graphWidget->addMarker(marker);
        }
    }
    
    analysisOutput->append("\n");
}

void MainWindow::findIntersections() {
    if (functionList->count() < 2) {
        QMessageBox::information(this, "Информация", 
            "Добавьте минимум 2 функции для поиска пересечений");
        return;
    }
    
    auto expr1 = functionList->item(0)->text().mid(4).toStdString();
    auto expr2 = functionList->item(1)->text().mid(4).toStdString();
    
    auto func1 = [this, expr1](double x) { return parser->evaluate(expr1, x); };
    auto func2 = [this, expr2](double x) { return parser->evaluate(expr2, x); };
    
    double xMin = xMinSpin->value();
    double xMax = xMaxSpin->value();
    
    auto intersections = NumericalMethods::findIntersections(func1, func2, xMin, xMax);
    
    analysisOutput->append("✖ <b>Точки пересечения:</b>\n");
    analysisOutput->append(QString("   f1: %1\n").arg(QString::fromStdString(expr1)));
    analysisOutput->append(QString("   f2: %1\n").arg(QString::fromStdString(expr2)));
    
    if (intersections.empty()) {
        analysisOutput->append("   Пересечений не найдено\n");
    } else {
        graphWidget->clearMarkers();
        
        for (size_t i = 0; i < intersections.size(); i++) {
            auto [x, y] = intersections[i];
            analysisOutput->append(QString("   Точка %1: x = %2, y = %3\n")
                .arg(i+1).arg(x, 0, 'f', 4).arg(y, 0, 'f', 4));
            
            GraphWidget::Marker marker;
            marker.x = x;
            marker.y = y;
            marker.label = QString("P%1").arg(i+1);
            marker.color = QColor("#9C27B0");
            graphWidget->addMarker(marker);
        }
    }
    
    analysisOutput->append("\n");
}

void MainWindow::calculateIntegral() {
    QListWidgetItem *currentItem = functionList->currentItem();
    if (!currentItem) {
        QMessageBox::information(this, "Информация", "Выберите функцию");
        return;
    }
    
    auto exprStr = currentItem->text().mid(4).toStdString();
    auto func = [this, exprStr](double x) {
        return parser->evaluate(exprStr, x);
    };
    
    double a = xMinSpin->value();
    double b = xMaxSpin->value();
    
    double integral = NumericalMethods::integrate(func, a, b);
    
    analysisOutput->append(QString("∫ <b>Определенный интеграл:</b>\n"));
    analysisOutput->append(QString("   Функция: %1\n").arg(currentItem->text()));
    analysisOutput->append(QString("   Пределы: [%1, %2]\n").arg(a).arg(b));
    
    if (std::isnan(integral)) {
        analysisOutput->append("   ❌ Ошибка вычисления\n");
    } else {
        analysisOutput->append(QString("   Результат: %1\n").arg(integral, 0, 'f', 6));
    }
    
    analysisOutput->append("\n");
}

void MainWindow::exportToPNG() {
    QString fileName = QFileDialog::getSaveFileName(this, 
        "Сохранить график", "", "PNG Image (*.png)");
    
    if (fileName.isEmpty()) return;
    
    if (!fileName.endsWith(".png", Qt::CaseInsensitive)) {
        fileName += ".png";
    }
    
    QPixmap pixmap = graphWidget->toPixmap();
    
    if (pixmap.save(fileName)) {
        QMessageBox::information(this, "Успех", 
            QString("График сохранен:\n%1").arg(fileName));
        statusBar()->showMessage("График сохранен", 3000);
    } else {
        QMessageBox::critical(this, "Ошибка", "Не удалось сохранить файл");
    }
}

void MainWindow::exportToCSV() {
    QListWidgetItem *currentItem = functionList->currentItem();
    if (!currentItem) {
        QMessageBox::information(this, "Информация", "Выберите функцию для экспорта");
        return;
    }
    
    QString fileName = QFileDialog::getSaveFileName(this, 
        "Экспорт в CSV", "", "CSV Files (*.csv)");
    
    if (fileName.isEmpty()) return;
    
    if (!fileName.endsWith(".csv", Qt::CaseInsensitive)) {
        fileName += ".csv";
    }
    
    int index = currentItem->data(Qt::UserRole).toInt();
    auto data = graphWidget->exportData(index, 1000);
    
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Ошибка", "Не удалось создать файл");
        return;
    }
    
    QTextStream out(&file);
    out << "x,y\n";
    
    for (const auto& [x, y] : data) {
        out << QString::number(x, 'f', 6) << "," 
            << QString::number(y, 'f', 6) << "\n";
    }
    
    file.close();
    
    QMessageBox::information(this, "Успех", 
        QString("Данные экспортированы:\n%1\nТочек: %2")
            .arg(fileName).arg(data.size()));
    statusBar()->showMessage("Данные экспортированы", 3000);
}

void MainWindow::updateCoordinates(double x, double y) {
    coordinatesLabel->setText(QString("x: %1, y: %2")
        .arg(x, 0, 'f', 3)
        .arg(y, 0, 'f', 3));
}

void MainWindow::toggleDarkMode() {
    isDarkMode = !isDarkMode;
    
    if (isDarkMode) {
        applyDarkMode();
    } else {
        applyLightMode();
    }
}

void MainWindow::resetView() {
    xMinSpin->setValue(-10);
    xMaxSpin->setValue(10);
    yMinSpin->setValue(-10);
    yMaxSpin->setValue(10);
    graphWidget->resetView();
    statusBar()->showMessage("Вид сброшен", 2000);
}

void MainWindow::onFunctionItemChanged(QListWidgetItem* item) {
    int index = item->data(Qt::UserRole).toInt();
    bool visible = (item->checkState() == Qt::Checked);
    graphWidget->setFunctionVisible(index, visible);
}

void MainWindow::onFunctionItemClicked(QListWidgetItem* item) {
    // Можно добавить дополнительные действия
}

void MainWindow::applyStyles() {
    applyLightMode();
}

void MainWindow::applyLightMode() {
    setStyleSheet(
        "QMainWindow { background-color: #F5F5F5; }"
        "QGroupBox { font-weight: bold; border: 2px solid #DDDDDD; "
        "border-radius: 5px; margin-top: 10px; padding-top: 10px; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 5px; }"
        "QPushButton { background-color: #2196F3; color: white; border: none; "
        "padding: 8px 16px; border-radius: 4px; font-weight: bold; }"
        "QPushButton:hover { background-color: #0b7dda; }"
        "QPushButton:pressed { background-color: #095fa8; }"
        "QLineEdit { padding: 8px; border: 2px solid #DDDDDD; border-radius: 4px; "
        "background: white; }"
        "QLineEdit:focus { border-color: #2196F3; }"
        "QListWidget { border: 2px solid #DDDDDD; border-radius: 4px; background: white; }"
        "QTextEdit { border: 2px solid #DDDDDD; border-radius: 4px; background: white; }"
        "QTabWidget::pane { border: 1px solid #DDDDDD; }"
        "QTabBar::tab { background: #E0E0E0; padding: 8px 16px; border-top-left-radius: 4px; "
        "border-top-right-radius: 4px; }"
        "QTabBar::tab:selected { background: #2196F3; color: white; }"
    );
    
    graphWidget->setStyleSheet("background-color: #FFFFFF;");
}

void MainWindow::applyDarkMode() {
    setStyleSheet(
        "QMainWindow { background-color: #1E1E1E; color: #E0E0E0; }"
        "QWidget { background-color: #1E1E1E; color: #E0E0E0; }"
        "QGroupBox { font-weight: bold; border: 2px solid #3E3E3E; "
        "border-radius: 5px; margin-top: 10px; padding-top: 10px; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 5px; }"
        "QPushButton { background-color: #0D47A1; color: white; border: none; "
        "padding: 8px 16px; border-radius: 4px; font-weight: bold; }"
        "QPushButton:hover { background-color: #1565C0; }"
        "QLineEdit { padding: 8px; border: 2px solid #3E3E3E; border-radius: 4px; "
        "background: #2D2D2D; color: #E0E0E0; }"
        "QListWidget { border: 2px solid #3E3E3E; border-radius: 4px; "
        "background: #2D2D2D; color: #E0E0E0; }"
        "QTextEdit { border: 2px solid #3E3E3E; border-radius: 4px; "
        "background: #2D2D2D; color: #E0E0E0; }"
        "QTabWidget::pane { border: 1px solid #3E3E3E; }"
        "QTabBar::tab { background: #2D2D2D; padding: 8px 16px; color: #E0E0E0; }"
        "QTabBar::tab:selected { background: #0D47A1; color: white; }"
    );
    
    graphWidget->setStyleSheet("background-color: #2D2D2D;");
}

QColor MainWindow::getNextColor() {
    QColor color = colors[colorIndex];
    colorIndex = (colorIndex + 1) % colors.size();
    return color;
}
