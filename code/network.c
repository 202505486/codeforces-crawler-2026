#include "network.h"
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp) {
    StringBuffer *sb = (StringBuffer *)userp;
    size_t realsize = size * nmemb;
    sb->data = realloc(sb->data, sb->size + realsize + 1);
    memcpy(&sb->data[sb->size], contents, realsize);
    sb->size += realsize;
    sb->data[sb->size] = '\0';
    return realsize;
}

char *fetch_url(const char *url) {
    CURL *curl = curl_easy_init();
    if (!curl) return NULL;

    StringBuffer sb;
    sb.data = malloc(1);
    sb.size = 0;

    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &sb);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

    CURLcode res = curl_easy_perform(curl);
    curl_easy_cleanup(curl);

    if (res != CURLE_OK) {
        free(sb.data);
        return NULL;
    }

    return sb.data;
}
