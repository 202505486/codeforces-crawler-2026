#ifndef DATA_UTILS_H
#define DATA_UTILS_H

#include <stddef.h>

typedef struct {
    char handle[128];
    char rank[128];
    char titlePhoto[512];
    int rating;
    int max_rating;
    int contest_count;
    int recent_180_count;
    int recent_180_max;
    int solved_count;
    int upsolve_count;
} UserStats;

void parse_user_info(const char *json_data, UserStats *stats);
void timestamp_to_date(long long timestamp, char *buffer, size_t buffer_size);
void timestamp_to_date_js(long long timestamp, char *buffer, size_t buffer_size);
void get_rating_color(int rating, char *color);
void capitalize_string(char *str);

#endif
