#include "photoviewer.h"
#include <QApplication>
#include <QFileDialog>
#include <QMessageBox>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    QString imagePath;

    // Check if image path was provided as command-line argument
    if (argc > 1) {
        imagePath = QString::fromLocal8Bit(argv[1]);
    }
    else {
        // Open file dialog to select image
        imagePath = QFileDialog::getOpenFileName(
            nullptr,
            "Open Image",
            "",
            "Images (*.png *.jpg *.jpeg *.bmp *.gif *.webp)"
        );

        if (imagePath.isEmpty()) {
            return 0; // User cancelled
        }
    }

    PhotoViewer viewer(imagePath);
    viewer.show();

    return app.exec();
}