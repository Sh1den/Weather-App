#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QJsonDocument>
#include <QLabel>
#include <QMainWindow>
#include <QPixmap>
#include <QPushButton>

#include "HttpGetAndOperations.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

    bool validateSelection();

private slots:
    void on_comboBox_currentTextChanged(const QString &region);
    void on_comboBox2_currentTextChanged(const QString &city);
    void on_pushButton_clicked();
    void onBackClicked();
    void onJsonReceived(const QJsonDocument &doc);
    void onPixmapReceived(const QPixmap &pixmap);
    void onRequestFailed(const QString &errorMessage);

private:
    void showWeatherView(bool visible);
    void showError(const QString &message);
    void clearError();

    HTTP *httpNetwork = nullptr;
    QLabel *iconLabel = nullptr;
    QLabel *tempLabel = nullptr;
    QLabel *humidityLabel = nullptr;
    QLabel *pressureLabel = nullptr;
    QLabel *windLabel = nullptr;
    QLabel *errorLabel = nullptr;
    QPushButton *backButton = nullptr;
    bool awaitingWeather = false;
    Ui::MainWindow *ui = nullptr;
};

#endif // MAINWINDOW_H
