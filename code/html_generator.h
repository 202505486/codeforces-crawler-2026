#ifndef HTML_GENERATOR_H
#define HTML_GENERATOR_H

#include <stdio.h>

int generate_user_summary(const char *handle, FILE *out);
void generate_users_index(const char *users_file, FILE *out);

#endif
