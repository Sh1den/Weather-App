#ifndef HTTPGETANDOPERATIONS_H
#define HTTPGETANDOPERATIONS_H

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMap>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QObject>
#include <QPixmap>
#include <QString>
#include <QStringList>
#include <QUrl>

class HTTP : public QObject
{
    Q_OBJECT

public:
    explicit HTTP(QObject *parent = nullptr)
        : QObject(parent)
        , manager(new QNetworkAccessManager(this))
    {
    }

    void fetchJson(const QUrl &url)
    {
        QNetworkReply *reply = manager->get(QNetworkRequest(url));
        connect(reply, &QNetworkReply::finished, this, [this, reply]() {
            reply->deleteLater();
            if (reply->error() != QNetworkReply::NoError) {
                emit requestFailed(reply->errorString());
                return;
            }

            QJsonParseError parseError;
            const QJsonDocument doc = QJsonDocument::fromJson(reply->readAll(), &parseError);
            if (parseError.error != QJsonParseError::NoError) {
                emit requestFailed(parseError.errorString());
                return;
            }

            emit jsonReceived(doc);
        });
    }

    void fetchPixmap(const QUrl &url)
    {
        QNetworkReply *reply = manager->get(QNetworkRequest(url));
        connect(reply, &QNetworkReply::finished, this, [this, reply]() {
            reply->deleteLater();
            if (reply->error() != QNetworkReply::NoError) {
                return;
            }

            QPixmap pixmap;
            if (pixmap.loadFromData(reply->readAll())) {
                emit pixmapReceived(pixmap);
            }
        });
    }

    void loadCitiesAndRegions(const QJsonArray &jsonArray)
    {
        citiesByRegion.clear();
        for (const QJsonValue &val : jsonArray) {
            const QJsonObject obj = val.toObject();
            const QString region = obj.value(QStringLiteral("region")).toString().trimmed();
            const QString city = obj.value(QStringLiteral("city")).toString().trimmed();
            if (!region.isEmpty() && !city.isEmpty()) {
                QStringList &cities = citiesByRegion[region];
                if (!cities.contains(city)) {
                    cities.append(city);
                }
            }
        }
    }

    QStringList regions() const
    {
        return citiesByRegion.keys();
    }

    QStringList citiesForRegion(const QString &region) const
    {
        return citiesByRegion.value(region);
    }

    bool hasCityInRegion(const QString &region, const QString &city) const
    {
        const auto it = citiesByRegion.constFind(region);
        return it != citiesByRegion.constEnd() && it.value().contains(city);
    }

signals:
    void jsonReceived(const QJsonDocument &doc);
    void pixmapReceived(const QPixmap &pixmap);
    void requestFailed(const QString &errorMessage);

private:
    QNetworkAccessManager *manager = nullptr;
    QMap<QString, QStringList> citiesByRegion;
};

#endif // HTTPGETANDOPERATIONS_H
