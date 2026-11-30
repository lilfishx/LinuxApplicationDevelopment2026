/**
 * @file guess.c
 * @brief Number guessing game with an optional Roman numeral mode.
 *
 * The program guesses a number from 1 to 100 by bisection.
 * The user answers "Yes" or "No" to each question.
 */

/** 
@mainpage guess

@section about About
<b>guess</b> guesses a number from 1 to 100 using bisection.
With the <tt>-r</tt> option numbers are shown as Roman numerals.

@section usage Usage
@verbatim
Usage: guess [OPTION...]
Guess a number from 1 to 100 by bisection.

  -r, --roman                Use roman numerals instead of decimal numbers
  -?, --help                 Give this help list
      --usage                Give a short usage message

Pick a number and answer "Yes" or "No" to each question. The program finds your
number in seven questions.
@endverbatim

@section reference Reference
See the documentation of guess.c.
*/

#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#include <argp.h>
#include <libintl.h>
#include <locale.h>

#include "config.h"

/** Translate a string at run time. */
#define _(STRING) gettext(STRING)
/** Mark a string for translation, but do not translate it yet. */
#define N_(STRING) STRING

/** Package name, also used as the gettext domain. */
#define PACKAGE "guess"
#ifndef LOCALEDIR
/** Directory with compiled translations. */
#define LOCALEDIR "/usr/local/share/locale"
#endif

/** The smallest number the user can pick. */
#define START 1
/** The largest number the user can pick. */
#define END 100
/** Buffer size for one number. */
#define ROMAN_LEN 16

/** Non-zero if numbers are shown as Roman numerals. */
int roman_mode = 0;

/** Roman numerals: element [n - 1] is the numeral for n. */
char *roman_table[100] = {
  "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX", "X",
  "XI", "XII", "XIII", "XIV", "XV", "XVI", "XVII", "XVIII", "XIX", "XX",
  "XXI", "XXII", "XXIII", "XXIV", "XXV", "XXVI", "XXVII", "XXVIII", "XXIX", "XXX",
  "XXXI", "XXXII", "XXXIII", "XXXIV", "XXXV", "XXXVI", "XXXVII", "XXXVIII", "XXXIX", "XL",
  "XLI", "XLII", "XLIII", "XLIV", "XLV", "XLVI", "XLVII", "XLVIII", "XLIX", "L",
  "LI", "LII", "LIII", "LIV", "LV", "LVI", "LVII", "LVIII", "LIX", "LX",
  "LXI", "LXII", "LXIII", "LXIV", "LXV", "LXVI", "LXVII", "LXVIII", "LXIX", "LXX",
  "LXXI", "LXXII", "LXXIII", "LXXIV", "LXXV", "LXXVI", "LXXVII", "LXXVIII", "LXXIX", "LXXX",
  "LXXXI", "LXXXII", "LXXXIII", "LXXXIV", "LXXXV", "LXXXVI", "LXXXVII", "LXXXVIII", "LXXXIX", "XC",
  "XCI", "XCII", "XCIII", "XCIV", "XCV", "XCVI", "XCVII", "XCVIII", "XCIX", "C"
};

/** Values collected from the command line. */
struct arguments {
  bool roman;
};

/** Command line options for argp. */
struct argp_option options[] = {
  {"roman", 'r', NULL, 0, N_("Use roman numerals instead of decimal numbers"), 0},
  {0}
};

/**
 * @brief argp callback: handle one command line option.
 *
 * @param key    option key (the short option letter)
 * @param arg    option argument (not used)
 * @param state  argp state, state->input points to struct arguments
 * @return       0 on success, ARGP_ERR_UNKNOWN for unknown keys
 */
error_t parse_opt(int key, char *arg, struct argp_state *state) {
  struct arguments *args = state->input;

  switch (key) {
    case 'r':
      args->roman = true;
      break;
    case ARGP_KEY_ARG:
      return ARGP_ERR_UNKNOWN;
    default:
      return ARGP_ERR_UNKNOWN;
  }
  return 0;
}

/**
 * @brief Description of the program for argp.
 *
 * The text before \\v is shown above the options in --help,
 * the text after it is shown below them.
 */
struct argp argp = {
  options, 
  parse_opt, 
  0,
  N_("Guess a number from 1 to 100 by bisection.\v"
  "Pick a number and answer \"Yes\" or \"No\" to each question. "
  "The program finds your number in seven questions."),
  0, 
  0, 
  0
};

/**
 * @brief Convert a number to a Roman numeral.
 *
 * @param n  number from START to END
 * @return   the numeral, or NULL if n is out of range
 */
char *to_roman(int n) {
  if (n < START || n > END) {
    return NULL;
  }
  return roman_table[n - 1];
}

/**
 * @brief Convert a Roman numeral to a number.
 *
 * @param s  the numeral, for example "XIV"
 * @return   the number, or 0 if s is not a valid numeral
 */
int from_roman(char *s) {
  if (s == NULL || *s == '\x00') {
    return 0;
  }
  for (int n = START; n <= END; n++) {
    if (strcmp(s, roman_table[n]) == 0) {
      return n + 1;
    }
  }
  return 0;
}

/**
 * @brief Write a number into a buffer, decimal or Roman.
 *
 * The format depends on the global @ref roman_mode.
 *
 * @param n     the number to format
 * @param buf   output buffer
 * @param size  size of buf
 * @return      buf
 */
char *format_number(int n, char *buf, size_t size) {
  if (roman_mode) {
    snprintf(buf, size, "%s", to_roman(n));
  } else {
    snprintf(buf, size, "%d", n);
  }
  return buf;
}

/**
 * @brief Program entry point: set up translations, parse options, play.
 *
 * @param argc  number of arguments
 * @param argv  the arguments
 * @return      0 on success, 1 on error
 */
int main(int argc, char **argv) {
  int start = START;
  int end = END;
  int mid;
  char answer[32];
  char a[ROMAN_LEN], b[ROMAN_LEN];
  struct arguments args = { .roman = false };

  if (!setlocale(LC_ALL, "")) {
    printf(_("Error setting locale.\n"));
    return 1;
  }
  if (!bindtextdomain(PACKAGE, LOCALEDIR)) {
    printf(_("Error binding text domain.\n"));
    return 1;
  }
  if (!textdomain(PACKAGE)) {
    printf(_("Error setting text domain.\n"));
    return 1;
  }
  
  if (argp_parse(&argp, argc, argv, 0, 0, &args)) {
    printf(_("Error parsing args.\n"));
    return 1;
  }

  printf(_("Pick a number from %s to %s\n"), format_number(start, a, sizeof(a)), format_number(end, b, sizeof(b)));

  while (start != end) {
    mid = (start + end) / 2;

    printf(_("Is picked number greater then %s\n"), format_number(mid, a, sizeof(a)));

    if (!fgets(answer, sizeof(answer), stdin)) {
      if (feof(stdin)) {
        printf(_("Stream ended: EOF reached with no data read.\n"));
        clearerr(stdin);
        continue;
      } else if (ferror(stdin)) {
        printf(_("An input error occurred.\n"));
      }
    }

    if (!strcmp(answer, _("Yes\n"))) {
      start = mid + 1;
    } else if (!strcmp(answer, _("No\n"))) {
      end = mid;
    } else {
      printf(_("Please answer 'Yes' or 'No'\n"));
    }
  }

  printf(_("You picked %s\n"), format_number(start, a, sizeof(a)));
  return 0;
}