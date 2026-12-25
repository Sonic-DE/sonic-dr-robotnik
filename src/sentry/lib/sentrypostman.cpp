// SPDX-License-Identifier: GPL-2.0-only OR GPL-3.0-only OR LicenseRef-KDE-Accepted-GPL
// SPDX-FileCopyrightText: 2022-2023 Harald Sitter <sitter@kde.org>

#include "sentrypostman.h"

#include <chrono>
#include <thread>

#include <QDirIterator>
#include <QEventLoopLocker>
#include <QJsonDocument>
#include <QJsonValue>

#include "sentrypaths.h"
#include <Sonic/Logging/Log>

using namespace Qt::StringLiterals;
using namespace std::chrono_literals;

struct Transfer {
    QString path;
    QString sentPath;
    SentryReply *reply;
    std::shared_ptr<QEventLoopLocker> lock = std::make_shared<QEventLoopLocker>();
};

void SentryPostman::run()
{
    QEventLoopLocker lock;

    const auto cacheDir = SentryPaths::payloadsDir();
    if (cacheDir.isEmpty()) {
        sonicWarning() << "Failed to resolve payloadsDir";
        return;
    }

    sonicDebug() << "looking at " << cacheDir;
    QDirIterator it(cacheDir, QDir::Files);
    if (!it.hasNext()) {
        sonicDebug() << "nothing there";
        return; // nothing to process
    }

    while (it.hasNext()) {
        const auto path = it.next();
        const auto filename = it.fileName();
        const auto mtime = it.fileInfo().lastModified();
        post(path, filename, mtime);
    }
}
void SentryPostman::post(const QString &path, const QString &filename, const QDateTime &mtime)
{
    const auto currentTime = QDateTime::currentDateTime();

    sonicDebug() << "processing" << path;
    static constexpr auto daysInMonth = 30;
    if (currentTime - mtime >= daysInMonth * 24h) {
        // Incredibly old report. Probably not worth to submit it anymore. This can happen if the file is getting
        // rejected by the server over and over mostly.
        QFile::remove(path);
        return;
    }

    static constexpr auto flushTime = 8s; // arbitrary timeout in which we expect a flush to finish
    if (currentTime - mtime < flushTime) {
        std::this_thread::sleep_for(flushTime); // make sure the file is fully flushed
    }

    QFile file(path);
    if (!file.open(QFile::ReadOnly)) {
        sonicWarning() << "Failed to open" << path;
        return;
    }

    const auto doc = QJsonDocument::fromJson(file.readLine());
    file.reset();
    const auto dsn = doc["dsn"_L1].toString();
    if (dsn.isEmpty()) {
        sonicWarning() << "Missing DSN. Discarding" << path;
        QFile::remove(path); // invalid, discard it
        return;
    }

    QNetworkRequest request(QUrl(dsn + "/envelope/"_L1));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/x-sentry-envelope"_L1);
    request.setHeader(QNetworkRequest::UserAgentHeader, "DrKonqi"_L1);
    // Auth is handled through the payload itself, it should carry a DSN.
    sonicDebug() << "requesting" << request.url();

    auto reply = m_connection.post(request, file.readAll());
    Transfer transfer{.path = path, .sentPath = SentryPaths::sentPayloadPath(filename), .reply = reply};
    QObject::connect(reply, &SentryReply::finished, this, [transfer] {
        transfer.reply->deleteLater();
        sonicDebug() << transfer.reply->error();
        if (transfer.reply->error() != QNetworkReply::NoError) {
            sonicWarning() << transfer.reply->error() << transfer.reply->errorString();
            return;
        }
        sonicDebug() << "renaming" << transfer.path << "to" << transfer.sentPath;
        if (QFile::exists(transfer.sentPath)) {
            QFile::remove(transfer.sentPath);
        }
        QFile::rename(transfer.path, transfer.sentPath);
    });
}

#include "moc_sentrypostman.cpp"
