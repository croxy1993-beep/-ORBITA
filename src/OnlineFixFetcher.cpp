#include "OnlineFixFetcher.h"
#include <curl/curl.h>
#include <archive.h>
#include <archive_entry.h>
#include <QDir>
#include <QFile>
#include <QRegularExpression>
#include <QDateTime>
#include <QFileInfo>
#include <QDebug>

static size_t writeCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    auto *str = static_cast<QString*>(userp);
    str->append(QString::fromUtf8(static_cast<char*>(contents), size * nmemb));
    return size * nmemb;
}

QString OnlineFixFetcher::searchGame(const QString &query) {
    CURL *curl = curl_easy_init();
    if (!curl) return {};

    QString response;
    QString url = "https://online-fix.me/?s=" + query;
    curl_easy_setopt(curl, CURLOPT_URL, url.toUtf8().constData());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "Mozilla/5.0");
    curl_easy_perform(curl);
    curl_easy_cleanup(curl);

    QRegularExpression re("href=\"(https://online-fix\\.me/[^\"]+)\"");
    auto match = re.match(response);
    if (match.hasMatch()) return match.captured(1);
    return {};
}

QString OnlineFixFetcher::downloadAndExtract(const QString &url,
                                              const QString &password,
                                              const QString &targetDir) {
    CURL *curl = curl_easy_init();
    if (!curl) return {};

    QString page;
    curl_easy_setopt(curl, CURLOPT_URL, url.toUtf8().constData());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &page);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "Mozilla/5.0");
    curl_easy_perform(curl);
    curl_easy_cleanup(curl);

    QRegularExpression dlRe("href=\"(https://[^\"]+\\.(?:torrent|zip|rar))\"");
    auto m = dlRe.match(page);
    if (!m.hasMatch()) return {};
    QString dlUrl = m.captured(1);

    QString tmpFile = QDir::tempPath() + "/onlinefix_" + QString::number(QDateTime::currentMSecsSinceEpoch()) + ".zip";
    curl = curl_easy_init();
    if (!curl) return {};
    FILE *fp = fopen(tmpFile.toUtf8().constData(), "wb");
    if (!fp) {
        curl_easy_cleanup(curl);
        return {};
    }
    curl_easy_setopt(curl, CURLOPT_URL, dlUrl.toUtf8().constData());
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "Mozilla/5.0");
    curl_easy_perform(curl);
    curl_easy_cleanup(curl);
    fclose(fp);

    struct archive *a = archive_read_new();
    archive_read_support_format_all(a);
    archive_read_support_filter_all(a);
    archive_read_add_passphrase(a, password.toUtf8().constData());
    if (archive_read_open_filename(a, tmpFile.toUtf8().constData(), 10240) != ARCHIVE_OK) {
        archive_read_free(a);
        return {};
    }

    struct archive_entry *entry;
    while (archive_read_next_header(a, &entry) == ARCHIVE_OK) {
        QString name = archive_entry_pathname(entry);
        QString outPath = targetDir + "/" + name;
        QDir().mkpath(QFileInfo(outPath).absolutePath());
        struct archive *out = archive_write_disk_new();
        archive_write_disk_set_options(out, ARCHIVE_EXTRACT_TIME);
        archive_write_header(out, entry);
        const void *buff;
        size_t size;
        la_int64_t offset;
        while (archive_read_data_block(a, &buff, &size, &offset) == ARCHIVE_OK) {
            archive_write_data_block(out, buff, size, offset);
        }
        archive_write_finish_entry(out);
        archive_write_close(out);
        archive_write_free(out);
    }
    archive_read_free(a);
    QFile::remove(tmpFile);
    return tmpFile;
}
