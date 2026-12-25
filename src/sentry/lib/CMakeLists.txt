# SPDX-License-Identifier: BSD-2-Clause
# SPDX-FileCopyrightText: 2023 Harald Sitter <sitter@kde.org>

add_library(DrKonqiSentryInternal STATIC
    sentryconnection.cpp
    sentrydsns.cpp
    sentryenvelope.cpp
    sentrypostbox.cpp
    sentrypaths.cpp
    sentrypostman.cpp
    sentryscope.cpp)
target_link_libraries(DrKonqiSentryInternal
    Qt::Core
    Qt::Network
    drkonqi-logging
)
