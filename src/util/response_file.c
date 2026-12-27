// response_file.c — Split a response file into arguments, as clang does.

#include "util/response_file.h"
#include "lib/alloc.h"

static bool
is_space(char c)
{
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

char *
ncc_response_next_arg(const char **cursor, const char *end, bool *unterminated)
{
    const char *p     = *cursor;
    char       *arg   = ncc_alloc_size(1, (size_t)(end - p) + 1);
    char       *out   = arg;
    char        quote = '\0';

    for (; p < end; p++) {
        if (*p == '\\' && p + 1 < end) {
            *out++ = *++p;
        }
        else if (quote) {
            if (*p == quote) {
                quote = '\0';
            }
            else {
                *out++ = *p;
            }
        }
        else if (*p == '"' || *p == '\'') {
            quote = *p;
        }
        else if (!is_space(*p)) {
            *out++ = *p;
        }
        else if (out != arg) {
            break;
        }
    }

    *cursor       = p;
    *unterminated = quote != '\0';
    if (quote || out == arg) {
        ncc_free(arg);
        return nullptr;
    }
    *out = '\0';
    return ncc_realloc(arg, (size_t)(out - arg) + 1);
}
