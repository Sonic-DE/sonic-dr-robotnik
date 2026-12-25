// SPDX-License-Identifier: GPL-2.0-only OR GPL-3.0-only OR LicenseRef-KDE-Accepted-GPL
// SPDX-FileCopyrightText: 2023 Harald Sitter <sitter@kde.org>

#include <QCoreApplication>

#include <Sonic/Logging/Logging>

#include <sentrypostman.h>

SONIC_LOGGING_COMPONENT("org.sonicde.drkonqi.sentry.postman")

int main(int argc, char **argv)
{
    Sonic::Logging::install();
    QCoreApplication app(argc, argv);

    SentryPostman postman;
    postman.run();

    return app.exec();
}
