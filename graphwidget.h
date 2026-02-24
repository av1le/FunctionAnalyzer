#ifndef GRAPHWIDGET_H
#define GRAPHWIDGET_H

#include <QWidget>
#include <QPainter>
#include <QMouseEvent>
#include <QWheelEvent>
#include <vector>
#include <functional>
#include <memory>

class GraphWidget : public QWidget {
    Q_OBJECT
    
public:
    explicit GraphWidget(QWidget *parent = nullptr);
    
    struct FunctionData {
        std::string expression;
        QColor color;
        int lineWidth;
        Qt::PenStyle style;
        std::function<double(double)> func;
        bool visible;
        std::string name;
    };
    
    // Управление функциями
    int addFunction(const FunctionData& data);
    void removeFunction(int index);
    void clearFunctions();
    void setFunctionVisible(int index, bool visible);
    void updateFunction(int index, const FunctionData& data);
    
    // Настройки отображения
    void setXRange(double min, double max);
    void setYRange(double min, double max);
    void setGridVisible(bool visible);
    void setAxesVisible(bool visible);
    void resetView();
    
    // Экспорт
    QPixmap toPixmap();
    std::vector<std::pair<double, double>> exportData(int funcIndex, int points = 1000);
    
    // Маркеры
    struct Marker {
        double x, y;
        QString label;
        QColor color;
    };
    
    void addMarker(const Marker& marker);
    void clearMarkers();
    
    // Получение координат под курсором
    std::pair<double, double> getCursorCoordinates() const;
    
signals:
    void coordinatesChanged(double x, double y);
    void clicked(double x, double y);
    
protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    
private:
    std::vector<FunctionData> functions;
    std::vector<Marker> markers;
    
    // Диапазоны
    double xMin, xMax, yMin, yMax;
    
    // Настройки
    bool gridVisible;
    bool axesVisible;
    bool antialiasing;
    
    // Управление мышью
    bool isDragging;
    QPoint lastMousePos;
    QPoint currentMousePos;
    
    // Рисование
    void drawGrid(QPainter& painter);
    void drawAxes(QPainter& painter);
    void drawFunction(QPainter& painter, const FunctionData& func);
    void drawMarkers(QPainter& painter);
    
    // Преобразование координат
    QPointF worldToScreen(double x, double y) const;
    std::pair<double, double> screenToWorld(int sx, int sy) const;
    
    // Автомасштабирование
    void autoScale();
};

#endif // GRAPHWIDGET_H
