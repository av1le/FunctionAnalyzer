#include "graphwidget.h"
#include <QPainterPath>
#include <QFontMetrics>
#include <cmath>
#include <algorithm>

GraphWidget::GraphWidget(QWidget *parent)
    : QWidget(parent),
      xMin(-10), xMax(10), yMin(-10), yMax(10),
      gridVisible(true), axesVisible(true), antialiasing(true),
      isDragging(false) {
    
    setMouseTracking(true);
    setMinimumSize(400, 300);
    setStyleSheet("background-color: #FFFFFF;");
}

int GraphWidget::addFunction(const FunctionData& data) {
    functions.push_back(data);
    update();
    return functions.size() - 1;
}

void GraphWidget::removeFunction(int index) {
    if (index >= 0 && index < static_cast<int>(functions.size())) {
        functions.erase(functions.begin() + index);
        update();
    }
}

void GraphWidget::clearFunctions() {
    functions.clear();
    update();
}

void GraphWidget::setFunctionVisible(int index, bool visible) {
    if (index >= 0 && index < static_cast<int>(functions.size())) {
        functions[index].visible = visible;
        update();
    }
}

void GraphWidget::updateFunction(int index, const FunctionData& data) {
    if (index >= 0 && index < static_cast<int>(functions.size())) {
        functions[index] = data;
        update();
    }
}

void GraphWidget::setXRange(double min, double max) {
    xMin = min;
    xMax = max;
    update();
}

void GraphWidget::setYRange(double min, double max) {
    yMin = min;
    yMax = max;
    update();
}

void GraphWidget::setGridVisible(bool visible) {
    gridVisible = visible;
    update();
}

void GraphWidget::setAxesVisible(bool visible) {
    axesVisible = visible;
    update();
}

void GraphWidget::resetView() {
    xMin = -10;
    xMax = 10;
    yMin = -10;
    yMax = 10;
    update();
}

void GraphWidget::addMarker(const Marker& marker) {
    markers.push_back(marker);
    update();
}

void GraphWidget::clearMarkers() {
    markers.clear();
    update();
}

QPixmap GraphWidget::toPixmap() {
    QPixmap pixmap(size());
    pixmap.fill(Qt::white);
    QPainter painter(&pixmap);
    
    if (antialiasing) {
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setRenderHint(QPainter::TextAntialiasing);
    }
    
    if (gridVisible) drawGrid(painter);
    if (axesVisible) drawAxes(painter);
    
    for (const auto& func : functions) {
        if (func.visible) {
            drawFunction(painter, func);
        }
    }
    
    drawMarkers(painter);
    
    return pixmap;
}

std::vector<std::pair<double, double>> GraphWidget::exportData(int funcIndex, int points) {
    std::vector<std::pair<double, double>> data;
    
    if (funcIndex < 0 || funcIndex >= static_cast<int>(functions.size())) {
        return data;
    }
    
    const auto& func = functions[funcIndex];
    const double step = (xMax - xMin) / (points - 1);
    
    for (int i = 0; i < points; i++) {
        double x = xMin + i * step;
        try {
            double y = func.func(x);
            if (!std::isnan(y) && !std::isinf(y)) {
                data.push_back({x, y});
            }
        } catch (...) {
            continue;
        }
    }
    
    return data;
}

std::pair<double, double> GraphWidget::getCursorCoordinates() const {
    return screenToWorld(currentMousePos.x(), currentMousePos.y());
}

void GraphWidget::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    
    painter.fillRect(rect(), QColor("#FFFFFF"));
    
    if (antialiasing) {
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setRenderHint(QPainter::TextAntialiasing);
    }
    
    if (gridVisible) drawGrid(painter);
    if (axesVisible) drawAxes(painter);
    
    for (const auto& func : functions) {
        if (func.visible) {
            drawFunction(painter, func);
        }
    }
    
    drawMarkers(painter);
    
    if (rect().contains(currentMousePos)) {
        auto [wx, wy] = screenToWorld(currentMousePos.x(), currentMousePos.y());
        QString coords = QString("x: %1, y: %2")
            .arg(wx, 0, 'f', 3)
            .arg(wy, 0, 'f', 3);
        
        painter.setPen(QColor("#333333"));
        painter.setFont(QFont("Arial", 9));
        painter.drawText(10, height() - 10, coords);
    }
}

void GraphWidget::drawGrid(QPainter& painter) {
    painter.setPen(QPen(QColor("#E0E0E0"), 1));
    
    double xStep = std::pow(10, std::floor(std::log10(xMax - xMin)) - 1);
    for (double x = std::ceil(xMin / xStep) * xStep; x <= xMax; x += xStep) {
        QPointF p = worldToScreen(x, 0);
        painter.drawLine(QPointF(p.x(), 0), QPointF(p.x(), height()));
    }
    
    double yStep = std::pow(10, std::floor(std::log10(yMax - yMin)) - 1);
    for (double y = std::ceil(yMin / yStep) * yStep; y <= yMax; y += yStep) {
        QPointF p = worldToScreen(0, y);
        painter.drawLine(QPointF(0, p.y()), QPointF(width(), p.y()));
    }
}

void GraphWidget::drawAxes(QPainter& painter) {
    painter.setPen(QPen(QColor("#000000"), 2));
    
    if (xMin <= 0 && xMax >= 0) {
        QPointF top = worldToScreen(0, yMax);
        QPointF bottom = worldToScreen(0, yMin);
        painter.drawLine(top, bottom);
        
        painter.drawLine(top, top + QPointF(-5, 10));
        painter.drawLine(top, top + QPointF(5, 10));
    }
    
    if (yMin <= 0 && yMax >= 0) {
        QPointF left = worldToScreen(xMin, 0);
        QPointF right = worldToScreen(xMax, 0);
        painter.drawLine(left, right);
        
        painter.drawLine(right, right + QPointF(-10, -5));
        painter.drawLine(right, right + QPointF(-10, 5));
    }
    
    painter.setFont(QFont("Arial", 8));
    painter.setPen(QColor("#333333"));
    
    double xStep = std::pow(10, std::floor(std::log10(xMax - xMin)));
    for (double x = std::ceil(xMin / xStep) * xStep; x <= xMax; x += xStep) {
        if (std::abs(x) > xStep / 10) {
            QPointF p = worldToScreen(x, 0);
            if (yMin <= 0 && yMax >= 0) {
                painter.drawLine(p, p + QPointF(0, 5));
                
                // ИСПРАВЛЕНО: правильный вызов drawText
                QString text = QString::number(x, 'g', 3);
                QRectF textRect(p.x() - 20, p.y() + 5, 40, 20);
                painter.drawText(textRect, Qt::AlignCenter, text);
            }
        }
    }
    
    double yStep = std::pow(10, std::floor(std::log10(yMax - yMin)));
    for (double y = std::ceil(yMin / yStep) * yStep; y <= yMax; y += yStep) {
        if (std::abs(y) > yStep / 10) {
            QPointF p = worldToScreen(0, y);
            if (xMin <= 0 && xMax >= 0) {
                painter.drawLine(p, p + QPointF(-5, 0));
                
                // ИСПРАВЛЕНО: правильный вызов drawText
                QString text = QString::number(y, 'g', 3);
                QRectF textRect(p.x() - 40, p.y() - 10, 35, 20);
                painter.drawText(textRect, Qt::AlignRight | Qt::AlignVCenter, text);
            }
        }
    }
}

void GraphWidget::drawFunction(QPainter& painter, const FunctionData& func) {
    QPen pen(func.color, func.lineWidth);
    pen.setStyle(func.style);
    painter.setPen(pen);
    
    QPainterPath path;
    bool firstPoint = true;
    
    const int points = width() * 2;
    const double step = (xMax - xMin) / (points - 1);
    
    for (int i = 0; i < points; i++) {
        double x = xMin + i * step;
        
        try {
            double y = func.func(x);
            
            if (std::isnan(y) || std::isinf(y)) {
                firstPoint = true;
                continue;
            }
            
            QPointF p = worldToScreen(x, y);
            
            if (p.y() < -1000 || p.y() > height() + 1000) {
                firstPoint = true;
                continue;
            }
            
            if (firstPoint) {
                path.moveTo(p);
                firstPoint = false;
            } else {
                path.lineTo(p);
            }
        } catch (...) {
            firstPoint = true;
        }
    }
    
    painter.drawPath(path);
}

void GraphWidget::drawMarkers(QPainter& painter) {
    for (const auto& marker : markers) {
        QPointF p = worldToScreen(marker.x, marker.y);
        
        painter.setPen(QPen(marker.color, 2));
        painter.setBrush(marker.color);
        painter.drawEllipse(p, 5, 5);
        
        painter.setPen(QColor("#000000"));
        painter.setFont(QFont("Arial", 9, QFont::Bold));
        painter.drawText(p + QPointF(8, -8), marker.label);
    }
}

QPointF GraphWidget::worldToScreen(double x, double y) const {
    double sx = (x - xMin) / (xMax - xMin) * width();
    double sy = (yMax - y) / (yMax - yMin) * height();
    return QPointF(sx, sy);
}

std::pair<double, double> GraphWidget::screenToWorld(int sx, int sy) const {
    double x = xMin + (double)sx / width() * (xMax - xMin);
    double y = yMax - (double)sy / height() * (yMax - yMin);
    return {x, y};
}

void GraphWidget::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        isDragging = true;
        lastMousePos = event->pos();
    }
}

void GraphWidget::mouseMoveEvent(QMouseEvent *event) {
    currentMousePos = event->pos();
    
    if (isDragging) {
        QPoint delta = event->pos() - lastMousePos;
        
        double dx = -(double)delta.x() / width() * (xMax - xMin);
        double dy = (double)delta.y() / height() * (yMax - yMin);
        
        xMin += dx;
        xMax += dx;
        yMin += dy;
        yMax += dy;
        
        lastMousePos = event->pos();
        update();
    }
    
    // ИСПРАВЛЕНО: используем position()
    auto [wx, wy] = screenToWorld(event->position().x(), event->position().y());
    emit coordinatesChanged(wx, wy);
    update();
}

void GraphWidget::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        isDragging = false;
    }
}

void GraphWidget::wheelEvent(QWheelEvent *event) {
    double zoom = event->angleDelta().y() > 0 ? 0.9 : 1.1;
    
    // ИСПРАВЛЕНО: используем position()
    QPointF pos = event->position();
    auto [mx, my] = screenToWorld(pos.x(), pos.y());
    
    double xRange = (xMax - xMin) * zoom;
    double yRange = (yMax - yMin) * zoom;
    
    xMin = mx - (mx - xMin) * zoom;
    xMax = xMin + xRange;
    yMin = my - (my - yMin) * zoom;
    yMax = yMin + yRange;
    
    update();
}

void GraphWidget::resizeEvent(QResizeEvent *event) {
    QWidget::resizeEvent(event);
}
