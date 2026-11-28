/*---------------------------------------------------------*\
| SuspendResume_Windows.h                                   |
|                                                           |
|   Suspend/resume Windows implementation (Qt-free)         |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#pragma once

#include <windows.h>
#include <powrprof.h>
#include "SuspendResume.h"

class SuspendResumeListener : public SuspendResumeListenerBase
{
protected:
    SuspendResumeListener();
    virtual ~SuspendResumeListener();

private:
    static ULONG CALLBACK PowerNotificationCallback(PVOID context, ULONG type, PVOID setting);

    DEVICE_NOTIFY_SUBSCRIBE_PARAMETERS parameters;
    HPOWERNOTIFY registration;
};
