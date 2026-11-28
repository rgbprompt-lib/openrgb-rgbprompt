/*---------------------------------------------------------*\
| SuspendResume_Windows.cpp                                 |
|                                                           |
|   Suspend/resume Windows implementation (Qt-free)         |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#include "SuspendResume_Windows.h"

SuspendResumeListener::SuspendResumeListener() : registration(nullptr)
{
    parameters.Callback = &SuspendResumeListener::PowerNotificationCallback;
    parameters.Context  = this;

    if(PowerRegisterSuspendResumeNotification(DEVICE_NOTIFY_CALLBACK, &parameters, &registration) != ERROR_SUCCESS)
    {
        registration = nullptr;
    }
}

SuspendResumeListener::~SuspendResumeListener()
{
    if(registration != nullptr)
    {
        PowerUnregisterSuspendResumeNotification(registration);
        registration = nullptr;
    }
}

ULONG CALLBACK SuspendResumeListener::PowerNotificationCallback(PVOID context, ULONG type, PVOID setting)
{
    (void)setting;

    SuspendResumeListener* listener = (SuspendResumeListener*)context;

    switch(type)
    {
        case PBT_APMSUSPEND:
            listener->OnSuspend();
            break;

        case PBT_APMRESUMEAUTOMATIC:
        case PBT_APMRESUMESUSPEND:
            listener->OnResume();
            break;
    }

    return ERROR_SUCCESS;
}
