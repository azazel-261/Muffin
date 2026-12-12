#include "include/stringview.h"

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

StringView *sv_copy(const StringView *src) {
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

StringView *sv_concat_c_str_right(const StringView *sv, const char *str) {
    StringView *out = sv_empty();

    const size_t str_len = strlen(str);

    out -> len = sv -> len + str_len;
    out -> data = malloc(sizeof(char) * out -> len);

    memcpy(out -> data, sv -> data, sv -> len);
    memcpy(out -> data + sv -> len, str, str_len);

    return out;
}

StringView *sv_concat_c_str_left(const char *str, const StringView *sv) {
    StringView *out = sv_empty();

    const size_t str_len = strlen(str);

    out -> len = sv -> len + str_len;
    out -> data = malloc(sizeof(char) * out -> len);

    memcpy(out -> data, str, str_len);
    memcpy(out -> data + str_len, sv -> data, sv -> len);

    return out;
}

StringView *sv_substr(const StringView *src, const size_t startInclusive, size_t endExclusive) {
    StringView *out = sv_empty();
    if (!src) return out;

    if (endExclusive > src -> len) endExclusive = (int)src -> len;
    if (endExclusive - startInclusive <= 0) return out;

    out -> len = endExclusive - startInclusive;
    out -> data = malloc(sizeof(char) * out -> len);

    memcpy(out -> data, src -> data + startInclusive, out -> len);
    return out;
}

int sv_find(const StringView *sv, const char c, const int last) {
    for (int i = last ? (int)sv -> len - 1 : 0;
        (last && i >= 0) || (!last && i < sv -> len);
        last ? --i : ++i) {
        if (sv -> data[i] == c) return i;
    }
    return -1;
}

int sv_cmp(const StringView *first, const StringView *second) {
    const int res = memcmp(first -> data, second -> data, first -> len <= second -> len ? first -> len : second -> len);
    if (first -> len == second -> len) return res;
    if (res) return res;
    return first -> len <= second -> len ? -1 : 1;
}

StringView *sv_truncate_left(const StringView *sv, const size_t requiredLength, const char *indicator) {
    if (sv -> len <= requiredLength) return sv_copy(sv);
    const size_t indicatorLen = indicator ? strlen(indicator) : 0;
    StringView *trunc = sv_substr(sv, (int)sv -> len - requiredLength + indicatorLen, (int)sv -> len);
    if (indicator) {
        StringView *withIndicator = sv_concat_c_str_left(indicator, trunc);
        sv_free(trunc);
        return withIndicator;
    }
    return trunc;
}
StringView *sv_truncate_right(const StringView *sv, const size_t requiredLength, const char *indicator) {
    if (sv -> len <= requiredLength) return sv_copy(sv);
    const size_t indicatorLen = indicator ? strlen(indicator) : 0;
    StringView *trunc = sv_substr(sv, 0, requiredLength - indicatorLen);
    if (indicator) {
        StringView *withIndicator = sv_concat_c_str_right(trunc, indicator);
        sv_free(trunc);
        return withIndicator;
    }
    return trunc;
}

void sv_free(StringView *sv) {
    if (!sv) return;
    free(sv -> data);
    free(sv);
}
