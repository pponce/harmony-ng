#ifndef CHANNEL_TUNING_H
#define CHANNEL_TUNING_H

#include <string.h>
#include <strings.h>
#include "cJSON.h"
#include "net_device.h"

/* The channel terminator must be a single command on the channel device. Return
 * the stored spelling. A stale reference must never become a raw transmission. */
static inline const char *channel_finish_named(const cJSON *commands, const char *name) {
    if (!name || !*name || strlen(name) >= 128 || !cJSON_IsArray(commands)) return NULL;
    const cJSON *cmd;
    cJSON_ArrayForEach(cmd, commands) {
        const char *n = cJSON_GetStringValue(cJSON_IsString(cmd) ? cmd : cJSON_GetObjectItemCaseSensitive(cmd, "name"));
        if (!n || strcasecmp(n, name)) continue;
        if (device_command_is_macro(cmd) || cJSON_IsTrue(cJSON_GetObjectItemCaseSensitive(cmd, "isMacro"))) return NULL;
        return n;
    }
    return NULL;
}

static inline const char *device_channel_finish(const cJSON *dev) {
    return channel_finish_named(cJSON_GetObjectItemCaseSensitive(dev, "commands"),
                                cJSON_GetStringValue(cJSON_GetObjectItemCaseSensitive(dev, "channelFinishCommand")));
}

#endif
