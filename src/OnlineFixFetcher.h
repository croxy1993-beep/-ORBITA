#pragma once
#include <QString>

class OnlineFixFetcher {
public:
    QString searchGame(const QString &query);
    QString downloadAndExtract(const QString &url,
                               const QString &password,
                               const QString &targetDir);
};
