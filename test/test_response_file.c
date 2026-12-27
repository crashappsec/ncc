// The expected arguments are what clang 22 reads from the same text.

#include "util/response_file.h"
#include "lib/alloc.h"

#include <stdio.h>
#include <string.h>

typedef struct {
    const char *text;
    const char *args[4];
    bool        unterminated;
} case_t;

static const case_t cases[] = {
    {.text = ""},
    {.text = " \t\r\n"},
    {.text = "-c a.c\r\n\t-O2\n", .args = {"-c", "a.c", "-O2"}},
    // meson 1.13 and later
    {.text = "-DS=\\(\\{static\\ str_t\\ \\$0\\;\\}\\) -c",
     .args = {"-DS=({static str_t $0;})", "-c"}},
    {.text = "-DV=\\\"1.2\\\" -DC=\\'x\\'", .args = {"-DV=\"1.2\"", "-DC='x'"}},
    // meson before 1.13
    {.text = "\"-DS=\\\"a b\\\"\" \"-IC:\\\\my inc\"", .args = {"-DS=\"a b\"", "-IC:\\my inc"}},
    {.text = "'a b'c\"d e\" 'x\"y' \"x'y\"", .args = {"a bcd e", "x\"y", "x'y"}},
    {.text = "'a\\'b' \"a\\\\b\"", .args = {"a'b", "a\\b"}},
    {.text = "a '' \"\" ''b", .args = {"a", "b"}},
    {.text = "a\\\nb 'c\nd'", .args = {"a\nb", "c\nd"}},
    {.text = "a\vb", .args = {"a\vb"}},
    {.text = "a\\", .args = {"a\\"}},
    {.text = "a \"b c", .args = {"a"}, .unterminated = true},
    {.text = "a 'b\\'", .args = {"a"}, .unterminated = true},
};

int
main(void)
{
    int failed = 0;
    for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
        const case_t *c            = &cases[i];
        const char   *p            = c->text;
        const char   *end          = p + strlen(p);
        bool          unterminated = false;
        size_t        n            = 0;
        bool          same         = true;
        char         *arg;
        while ((arg = ncc_response_next_arg(&p, end, &unterminated)) != nullptr) {
            same = same && n < 4 && c->args[n] != nullptr && strcmp(arg, c->args[n]) == 0;
            n++;
            ncc_free(arg);
        }
        if (!same || (n < 4 && c->args[n] != nullptr) || unterminated != c->unterminated) {
            fprintf(stderr, "FAIL: case %zu: %s\n", i, c->text);
            failed++;
        }
    }
    return failed ? 1 : 0;
}
