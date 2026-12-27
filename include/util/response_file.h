#pragma once

#include "ncc.h"

/*
 * Returns the next argument of a response file's text and moves *cursor past
 * it, or null when none is left. The caller frees the argument.
 *
 * The rules are those of clang's driver (LLVM's TokenizeGNUCommandLine): a
 * backslash escapes the next character, also inside quotes; ' and " both quote;
 * an empty argument is dropped. A quote with no end sets *unterminated and
 * returns null, where clang takes the rest of the file.
 */
char *ncc_response_next_arg(const char **cursor, const char *end, bool *unterminated);
