#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QImage>
#include <QJsonArray>
#include <QJsonObject>
#include <QUrl>
#include <QUrlQuery>
#include <cmath>

namespace {
const QString kCitiesUrl = QStringLiteral(
    "https://gist.githubusercontent.com/gorborukov/0722a93c35dfba96337b/raw/"
    "435b297ac6d90d13a68935e1ec7a69a225969e58/russia");

void placeLabel(QLabel *label, int x, int y, int width = 230, int height = 18)
{
    label->move(x, y);
    label->resize(width, height);
}
} // namespace

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , httpNetwork(new HTTP(this))
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    tempLabel = new QLabel(this);
    humidityLabel = new QLabel(this);
    pressureLabel = new QLabel(this);
    windLabel = new QLabel(this);
    iconLabel = new QLabel(this);
    backButton = new QPushButton(QStringLiteral("Назад"), this);
    errorLabel = new QLabel(this);

    placeLabel(tempLabel, 60, 65);
    placeLabel(humidityLabel, 60, 90);
    placeLabel(pressureLabel, 60, 115);
    placeLabel(windLabel, 60, 140);
    placeLabel(errorLabel, 110, 218, 260, 18);
    errorLabel->setAlignment(Qt::AlignCenter);
    errorLabel->setStyleSheet(QStringLiteral("color: #c62828;"));
    errorLabel->hide();

    iconLabel->resize(150, 150);
    iconLabel->move(260, 40);

    backButton->move(200, 200);
    backButton->resize(80, 24);

    showWeatherView(false);

    connect(backButton, &QPushButton::clicked, this, &MainWindow::onBackClicked);
    connect(httpNetwork, &HTTP::jsonReceived, this, &MainWindow::onJsonReceived);
    connect(httpNetwork, &HTTP::pixmapReceived, this, &MainWindow::onPixmapReceived);
    connect(httpNetwork, &HTTP::requestFailed, this, &MainWindow::onRequestFailed);

    httpNetwork->fetchJson(QUrl(kCitiesUrl));
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::showWeatherView(bool visible)
{
    ui->centralwidget->setVisible(!visible);
    tempLabel->setVisible(visible);
    humidityLabel->setVisible(visible);
    pressureLabel->setVisible(visible);
    windLabel->setVisible(visible);
    iconLabel->setVisible(visible);
    backButton->setVisible(visible);
}

void MainWindow::showError(const QString &message)
{
    errorLabel->setText(message);
    errorLabel->show();
}

void MainWindow::clearError()
{
    errorLabel->clear();
    errorLabel->hide();
}

bool MainWindow::validateSelection()
{
    const QString region = ui->lineEdit->text().trimmed();
    const QString city = ui->lineEdit_2->text().trimmed();

    if (httpNetwork->hasCityInRegion(region, city)) {
        clearError();
        return true;
    }

    showError(QStringLiteral("Ошибка ввода! Попробуйте еще раз."));
    return false;
}

void MainWindow::onJsonReceived(const QJsonDocument &doc)
{
    if (awaitingWeather && doc.isObject() && doc.object().contains(QStringLiteral("main"))) {
        const QJsonObject root = doc.object();
        const QJsonObject mainObj = root.value(QStringLiteral("main")).toObject();
        const QJsonObject windObj = root.value(QStringLiteral("wind")).toObject();

        const QString temp = QString::number(std::ceil(mainObj.value(QStringLiteral("temp")).toDouble()));
        const QString humidity = QString::number(mainObj.value(QStringLiteral("humidity")).toDouble());
        const QString pressure = QString::number(mainObj.value(QStringLiteral("pressure")).toDouble());
        const QString wind = QString::number(windObj.value(QStringLiteral("speed")).toDouble());

        tempLabel->setText(QStringLiteral("Температура: %1°C").arg(temp));
        humidityLabel->setText(QStringLiteral("Влажность: %1%").arg(humidity));
        pressureLabel->setText(QStringLiteral("Давление: %1 гПа").arg(pressure));
        windLabel->setText(QStringLiteral("Скорость ветра: %1 м/с").arg(wind));
        iconLabel->clear();

        const QJsonArray weatherArr = root.value(QStringLiteral("weather")).toArray();
        if (!weatherArr.isEmpty()) {
            const QString iconCode = weatherArr.first().toObject().value(QStringLiteral("icon")).toString();
            if (!iconCode.isEmpty()) {
                const QUrl iconUrl(QStringLiteral("https://openweathermap.org/img/w/%1.png").arg(iconCode));
                httpNetwork->fetchPixmap(iconUrl);
            }
        }

        showWeatherView(true);
        return;
    }

    if (doc.isArray()) {
        httpNetwork->loadCitiesAndRegions(doc.array());
        ui->comboBox->clear();
        ui->comboBox->addItems(httpNetwork->regions());
    }
}

void MainWindow::onPixmapReceived(const QPixmap &pixmap)
{
    if (!awaitingWeather || pixmap.isNull()) {
        return;
    }

    const QImage scaled = pixmap.toImage().scaled(
        pixmap.width() * 3,
        pixmap.height() * 3,
        Qt::KeepAspectRatio,
        Qt::SmoothTransformation);
    iconLabel->setPixmap(QPixmap::fromImage(scaled));
}

void MainWindow::onRequestFailed(const QString &errorMessage)
{
    awaitingWeather = false;
    showWeatherView(false);
    showError(QStringLiteral("Ошибка сети: %1").arg(errorMessage));
}

void MainWindow::on_comboBox_currentTextChanged(const QString &region)
{
    ui->lineEdit->setText(region);
    ui->comboBox2->clear();
    ui->comboBox2->addItems(httpNetwork->citiesForRegion(region));
}

void MainWindow::on_comboBox2_currentTextChanged(const QString &city)
{
    ui->lineEdit_2->setText(city);
}

void MainWindow::on_pushButton_clicked()
{
    if (!validateSelection()) {
        return;
    }

    const QString apiKey = qEnvironmentVariable("OPENWEATHER_API_KEY").trimmed();
    if (apiKey.isEmpty()) {
        showError(QStringLiteral("Не задана переменная OPENWEATHER_API_KEY."));
        return;
    }

    QUrl url(QStringLiteral("https://api.openweathermap.org/data/2.5/weather"));
    QUrlQuery query;
    query.addQueryItem(QStringLiteral("q"), ui->lineEdit_2->text().trimmed());
    query.addQueryItem(QStringLiteral("units"), QStringLiteral("metric"));
    query.addQueryItem(QStringLiteral("appid"), apiKey);
    url.setQuery(query);

    awaitingWeather = true;
    clearError();
    httpNetwork->fetchJson(url);
}

void MainWindow::onBackClicked()
{
    awaitingWeather = false;
    iconLabel->clear();
    showWeatherView(false);
}
