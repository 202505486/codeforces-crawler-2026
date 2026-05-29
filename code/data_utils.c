#include "data_utils.h"
#include "cjson/cJSON.h"
#include <string.h>
#include <time.h>
#include <ctype.h>

void parse_user_info(const char *json_data, UserStats *stats) {
    cJSON *root = cJSON_Parse(json_data);
    if (!root) return;

    cJSON *result = cJSON_GetObjectItem(root, "result");
    if (!result || !cJSON_IsArray(result)) {
        cJSON_Delete(root);
        return;
    }

    cJSON *user = cJSON_GetArrayItem(result, 0);
    if (!user) {
        cJSON_Delete(root);
        return;
    }

    cJSON *handle = cJSON_GetObjectItem(user, "handle");
    cJSON *rank = cJSON_GetObjectItem(user, "rank");
    cJSON *titlePhoto = cJSON_GetObjectItem(user, "titlePhoto");
    cJSON *rating = cJSON_GetObjectItem(user, "rating");
    cJSON *max_rating = cJSON_GetObjectItem(user, "maxRating");

    if (handle && handle->valuestring) strcpy(stats->handle, handle->valuestring);
    if (rank && rank->valuestring) strcpy(stats->rank, rank->valuestring);
    if (titlePhoto && titlePhoto->valuestring) strcpy(stats->titlePhoto, titlePhoto->valuestring);
    if (rating) stats->rating = rating->valueint;
    if (max_rating) stats->max_rating = max_rating->valueint;

    cJSON_Delete(root);
}

void timestamp_to_date(long long timestamp, char *buffer, size_t buffer_size) {
    time_t t = (time_t)timestamp;
    struct tm *tm_info = localtime(&t);
    if (tm_info) {
        strftime(buffer, buffer_size, "%Y-%m-%d", tm_info);
    }
}

void timestamp_to_date_js(long long timestamp, char *buffer, size_t buffer_size) {
    time_t t = (time_t)timestamp;
    struct tm *tm_info = localtime(&t);
    if (tm_info) {
        strftime(buffer, buffer_size, "%Y-%m-%d", tm_info);
    }
}

void get_rating_color(int rating, char *color) {
    if (rating < 1200) strcpy(color, "#808080");
    else if (rating < 1400) strcpy(color, "#008000");
    else if (rating < 1600) strcpy(color, "#00CED1");
    else if (rating < 1900) strcpy(color, "#0000FF");
    else if (rating < 2200) strcpy(color, "#800080");
    else if (rating < 2400) strcpy(color, "#FF8C00");
    else strcpy(color, "#FF0000");
}

void capitalize_string(char *str) {
    if (str && strlen(str) > 0) {
        str[0] = toupper(str[0]);
        for (int i = 1; str[i]; i++) {
            if (str[i-1] == ' ') {
                str[i] = toupper(str[i]);
            }
        }
    }
}
