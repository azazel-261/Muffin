#ifndef MUFFIN_STRINGVIEW_H
#define MUFFIN_STRINGVIEW_H

#define SV_FMT "%.*s"
#define SV_ARGS(sv) (int)((sv) -> len), ((sv) -> data)

#include <stddef.h>

// NOT NULL-TERMINATED
typedef struct {
    char *data;
    size_t len;
} StringView;

// Literally just enter text in here to get a StringView
StringView *sv_from_c_str(const char *src);
// Allocates memory and returns a null-terminated cstring
char *sv_to_c_str(const StringView *sv);
// nullptr as data
StringView *sv_empty();
// Alloc a third stringView and populate it with data from the two arguments
StringView *sv_concat(const StringView *first, const StringView *second);
// Allocates a new stringView that concats the provided one with the cstring
StringView *sv_concat_c_str_right(const StringView *sv, const char *str);
// Allocates a new stringView that concats the provided one with the cstring
StringView *sv_concat_c_str_left(const char *str, const StringView *sv);
// Allocates a stringview that copies the visible part of the argument
StringView *sv_copy(const StringView *src);
// Allocates a new stringView and copies the elements from start to end
StringView *sv_substr(const StringView *src, size_t startInclusive, size_t endExclusive);
// Finds first (or last) appearance of the character
int sv_find(const StringView *sv, char c, int last);
// Strcmp
int sv_cmp(const StringView *first, const StringView *second);
// Allocates a new stringView and cuts it off from the left with the characters provided to match the required width
StringView *sv_truncate_left(const StringView *sv, size_t requiredLength, const char *indicator);
// Allocates a new stringView and cuts it off from the right with the characters provided to match the required width
StringView *sv_truncate_right(const StringView *sv, size_t requiredLength, const char *indicator);

// Guess what this does
void sv_free(StringView *sv);

#endif