#ifndef PHOTOVIEWER_H
#define PHOTOVIEWER_H

#include <QWidget>
#include <QLabel>
#include <QPixmap>
#include <QMouseEvent>
#include <QMenu>

class PhotoViewer : public QWidget
{
    Q_OBJECT

public:
    PhotoViewer(const QString& imagePath, QWidget* parent = nullptr);
    ~PhotoViewer();

protected:
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void contextMenuEvent(QContextMenuEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;

private:
    void loadImage(const QString& path);
    void updateImageDisplay();

    QLabel* imageLabel;
    QPixmap originalPixmap;
    QPoint dragPosition;
    double scaleFactor;
};

#endif // PHOTOVIEWER_H