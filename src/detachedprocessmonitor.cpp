/*
    SPDX-FileCopyrightText: 2009 George Kiagiadakis <gkiagia@users.sourceforge.net>

    SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "detachedprocessmonitor.h"
#include <Sonic/Logging/Log>

#include <chrono>
#include <errno.h>
#include <signal.h>

#include <QTimerEvent>

using namespace std::chrono_literals;

DetachedProcessMonitor::DetachedProcessMonitor(QObject *parent)
    : QObject(parent)
    , m_pid(0)
{
}

void DetachedProcessMonitor::startMonitoring(int pid)
{
    m_pid = pid;
    startTimer(10ms);
}

void DetachedProcessMonitor::timerEvent(QTimerEvent *event)
{
    Q_ASSERT(m_pid != 0);
    if (::kill(m_pid, 0) < 0) {
        sonicDebug() << "Process" << m_pid << "finished. kill(2) returned errno:" << errno;
        killTimer(event->timerId());
        m_pid = 0;
        Q_EMIT processFinished();
    }
}

#include "moc_detachedprocessmonitor.cpp"
