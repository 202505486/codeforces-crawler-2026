#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include "network.h"
#include "data_utils.h"
#include "html_generator.h"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <user_handle> [users_file]\n", argv[0]);
        return 1;
    }

    curl_global_init(CURL_GLOBAL_ALL);

    const char *handle = argv[1];

    char html_file[256];
    snprintf(html_file, sizeof(html_file), "%s.html", handle);
    FILE *out = fopen(html_file, "w");
    if (!out) {
        fprintf(stderr, "Failed to open file: %s\n", html_file);
        curl_global_cleanup();
        return 1;
    }
    generate_user_summary(handle, out);
    fclose(out);
    printf("Generated %s\n", html_file);

    if (argc >= 3) {
        char all_handles[10][128];
        int user_count = 0;
        
        FILE *users_f = fopen(argv[2], "r");
        if (users_f) {
            char user_handle[128];
            while (fgets(user_handle, sizeof(user_handle), users_f) && user_count < 10) {
                user_handle[strcspn(user_handle, "\n")] = 0;
                if (strlen(user_handle) > 0) {
                    strcpy(all_handles[user_count], user_handle);
                    user_count++;
                }
            }
            fclose(users_f);
        } else {
            fprintf(stderr, "Failed to open users file: %s\n", argv[2]);
        }
        
        for (int i = 0; i < user_count; i++) {
            char *user_handle = all_handles[i];
            if (strcmp(user_handle, handle) == 0) continue;

            char user_html_file[256];
            snprintf(user_html_file, sizeof(user_html_file), "%s.html", user_handle);
            printf("Generating %s...\n", user_handle);

            FILE *user_out = fopen(user_html_file, "w");
            if (!user_out) {
                fprintf(stderr, "Failed to create %s\n", user_html_file);
                continue;
            }
            
            generate_user_summary(user_handle, user_out);
            fclose(user_out);
            printf("Generated %s\n", user_html_file);
        }
        
        FILE *index_out = fopen("index.html", "w");
        if (index_out) {
            generate_users_index(argv[2], index_out);
            fclose(index_out);
            printf("Generated index.html\n");
        }
    }

    curl_global_cleanup();
    return 0;
}
