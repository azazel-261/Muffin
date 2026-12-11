#include "stringview.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

StringView *sv_from_c_str(const char *const src) {
    StringView *sv = sv_empty();
    if (!src) return sv;

    sv -> len = strlen(src);
    sv -> data = malloc(sizeof(char) * sv -> len);

    memcpy(sv -> data, src, sv -> len);

    return sv;
}

char *sv_to_c_str(const StringView *sv) {
    if (!sv) return NULL;
    char *str = malloc(sizeof(char) * (sv -> len + 1));
    memcpy(str, sv -> data, sv -> len);
    str[sv -> len] = 0;
    return str;
}

StringView *sv_empty() {
    StringView *sv = malloc(sizeof(StringView));

    sv -> len = 0;
    sv -> data = NULL;

    return sv;
}
StringView *cv_copy(const StringView *src) {
    StringView *sv = malloc(sizeof(StringView));
    sv -> len = src -> len;
    sv -> data = malloc(sizeof(char) * sv -> len);
    memcpy(sv -> data, src -> data, sv -> len);
    return sv;
}
StringView *sv_concat(const StringView *first, const StringView *second) {
    StringView *out = sv_empty();

    out -> len = first -> len + second -> len;
    out -> data = malloc(sizeof(char) * out -> len);

    memcpy(out -> data, first -> data, first -> len);
    memcpy(out -> data + first -> len, second -> data, second -> len);

    return out;
}
StringView *sv_concat_c_str(const StringView *sv, const char *str) {
    StringView *out = sv_empty();

    const size_t str_len = strlen(str);

    out -> len = sv -> len + str_len;
    out -> data = malloc(sizeof(char) * out -> len);

    memcpy(out -> data, sv -> data, sv -> len);
    memcpy(out -> data + sv -> len, str, str_len);

    return out;
}

void sv_free(StringView *sv) {
    if (!sv) return;
    free(sv -> data);
    free(sv);
}
