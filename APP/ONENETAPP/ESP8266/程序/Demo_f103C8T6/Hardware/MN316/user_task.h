/*
 * **************************************
 * Copyright (c) 2023-2025 Ò°Å£ÎïÁªÍø
 *      All rights reserved.
 * **************************************
 */
#ifndef __USER_TASK_H__
#define __USER_TASK_H__
#include "nb_api.h"
#include "mn316.h"

typedef enum
{
    NBDemoPath_NONE,
    NBDemoPath_UDP,
    NBDemoPath_TCP,
    NBDemoPath_MQTT,
    NBDemoPath_ONENET,
    NBDemoPath_END
}NBAppDemoPath_t;

#endif
