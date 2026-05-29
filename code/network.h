#ifndef NETWORK_H
#define NETWORK_H

#include <stddef.h>

#define MAX_URL 512
#define MAX_BUFFER 1048576

typedef struct {
    char *data;
    size_t size;
} StringBuffer;

size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp);
char *fetch_url(const char *url);

#endif
