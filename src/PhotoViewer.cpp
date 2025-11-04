#include "photoviewer.h"
#include <QVBoxLayout>
#include <QKeyEvent>
#include <QApplication>
#include <QScreen>
#include <QWheelEvent>
#include <QContextMenuEvent>

PhotoViewer::PhotoViewer(const QString& imagePath, QWidget* parent)
    : QWidget(parent), scaleFactor(1.0)
{
    // Make window frameless with a thin border
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    setAttribute(Qt::WA_TranslucentBackground);

    // Create image label
    imageLabel = new QLabel(this);
    imageLabel->setAlignment(Qt::AlignCenter);
    imageLabel->setScaledContents(true);

    // Style with thin border
    imageLabel->setStyleSheet(
        "QLabel {"
        "   border: 2px solid #444;"
        "   background-color: #222;"
        "   padding: 0px;"
        "}"
    );

    // Layout
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(imageLabel);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    setLayout(layout);

    // Load the image
    loadImage(imagePath);
}

PhotoViewer::~PhotoViewer()
{
}

void PhotoViewer::loadImage(const QString& path)
{
    originalPixmap = QPixmap(path);

    if (originalPixmap.isNull()) {
        imageLabel->setText("Failed to load image");
        resize(400, 300);
        return;
    }

    // Get screen size
    QScreen* screen = QApplication::primaryScreen();
    QRect screenGeometry = screen->availableGeometry();

    // Calculate size to fit on screen (90% of screen size max)
    int maxWidth = screenGeometry.width() * 0.9;
    int maxHeight = screenGeometry.height() * 0.9;

    QSize imageSize = originalPixmap.size();

    if (imageSize.width() > maxWidth || imageSize.height() > maxHeight) {
        imageSize.scale(maxWidth, maxHeight, Qt::KeepAspectRatio);
    }

    // Add border size
    resize(imageSize.width() + 4, imageSize.height() + 4);

    updateImageDisplay();

    // Center on screen
    move(screenGeometry.center() - rect().center());
}

void PhotoViewer::updateImageDisplay()
{
    if (originalPixmap.isNull())
        return;

    QSize scaledSize = originalPixmap.size() * scaleFactor;
    QPixmap scaledPixmap = originalPixmap.scaled(
        scaledSize,
        Qt::KeepAspectRatio,
        Qt::SmoothTransformation
    );

    imageLabel->setPixmap(scaledPixmap);
    resize(scaledSize.width() + 4, scaledSize.height() + 4);
}

void PhotoViewer::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        dragPosition = event->globalPosition().toPoint() - frameGeometry().topLeft();
        event->accept();
    }
}

void PhotoViewer::mouseMoveEvent(QMouseEvent* event)
{
    if (event->buttons() & Qt::LeftButton) {
        move(event->globalPosition().toPoint() - dragPosition);
        event->accept();
    }
}

void PhotoViewer::keyPressEvent(QKeyEvent* event)
{
    switch (event->key()) {
    case Qt::Key_Escape:
    case Qt::Key_Q:
        close();
        break;
    case Qt::Key_Plus:
    case Qt::Key_Equal:
        scaleFactor *= 1.1;
        updateImageDisplay();
        break;
    case Qt::Key_Minus:
        scaleFactor *= 0.9;
        updateImageDisplay();
        break;
    case Qt::Key_0:
        scaleFactor = 1.0;
        updateImageDisplay();
        break;
    default:
        QWidget::keyPressEvent(event);
    }
}

void PhotoViewer::wheelEvent(QWheelEvent* event)
{
    if (event->angleDelta().y() > 0) {
        scaleFactor *= 1.1;
    }
    else {
        scaleFactor *= 0.9;
    }
    updateImageDisplay();
    event->accept();
}

void PhotoViewer::contextMenuEvent(QContextMenuEvent* event)
{
    QMenu menu(this);

    QAction* alwaysOnTop = menu.addAction("Always on Top");
    alwaysOnTop->setCheckable(true);
    alwaysOnTop->setChecked(windowFlags() & Qt::WindowStaysOnTopHint);

    menu.addSeparator();

    QAction* resetZoom = menu.addAction("Reset Zoom (0)");
    QAction* closeAction = menu.addAction("Close (Esc)");

    QAction* selected = menu.exec(event->globalPos());

    if (selected == alwaysOnTop) {
        if (alwaysOnTop->isChecked()) {
            setWindowFlags(windowFlags() | Qt::WindowStaysOnTopHint);
        }
        else {
            setWindowFlags(windowFlags() & ~Qt::WindowStaysOnTopHint);
        }
        show(); // Need to show again after changing window flags
    }
    else if (selected == resetZoom) {
        scaleFactor = 1.0;
        updateImageDisplay();
    }
    else if (selected == closeAction) {
        close();
    }
}