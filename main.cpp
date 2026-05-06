#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    a.setStyleSheet(R"(
        QMainWindow, QWidget { background-color: #F5F5F7; }

        QPushButton {
            background-color: #007AFF;
            color: white;
            border-radius: 8px;
            padding: 10px 20px;
            font-size: 14px;
        }
        QPushButton:hover { background-color: #0051D5; }

        QLabel { color: #1D1D1F; font-size: 14px; }

        QLineEdit {
            border: 1px solid #D2D2D7;
            border-radius: 6px;
            padding: 6px;
            background-color: white;
            color: #1D1D1F;
        }

        QListWidget {
            background-color: white;
            color: #1D1D1F;
            border: 1px solid #D2D2D7;
            border-radius: 6px;
            padding: 4px;
        }
        QListWidget::item {
            padding: 8px;
            color: #1D1D1F;
        }
        QListWidget::item:selected {
            background-color: #007AFF;
            color: white;
        }

        QTextBrowser {
            background-color: white;
            color: #1D1D1F;
            border: 1px solid #D2D2D7;
            border-radius: 6px;
            padding: 8px;
        }
    )");

    MainWindow w;
    w.show();
    return a.exec();
}