#include <stdio.h>
#include <stdlib.h>
#include <tgmath.h>
#include <unistd.h>

void clear_screen() {
  // \033[2J clears the screen
  // \033[H moves the cursor to the top-left corner
  printf("\033[2J\033[H");
}

void print_rat(int num, int denom) {

  size_t max_digits = (size_t)floor((double)log10(fmax(num, denom))) + 1;
  size_t num_digits = (size_t)floor((double)log10(num)) + 1;
  size_t denom_digits = (size_t)floor((double)log10(denom)) + 1;

  clear_screen();

  puts("");
  for (size_t i = 0; i < (max_digits - num_digits) / 2; i++) {
    printf(" ");
  }
  printf("%d\n", num);
  for (size_t i = 0; i < max_digits; i++) {
    printf("-");
  }
  puts("");
  for (size_t i = 0; i < (max_digits - denom_digits) / 2; i++) {
    printf(" ");
  }
  printf("%d\n", denom);
}

void count_rationals(int *count, int limit, int slow) {

  int num = 1, denom = 1;
  int num_count = 0;
  int initial_denom = num, initial_num = denom;

  while (num_count < limit) {
    if (slow)
      sleep(1);
    print_rat(num, denom);
    (*count)++;
    if (initial_num == 1) {
      denom += 1;
    } else {
      num += 1;
    }
    num_count += 1;

    int absdiff = abs(denom - num);

    for (int i = 0; num_count < limit && i < absdiff; i++) {
      if (slow)
        sleep(1);
      print_rat(num, denom);
      (*count)++;
      if (initial_num == 1) {
        num += 1;
        denom -= 1;
      } else {
        num -= 1;
        denom += 1;
      }
      num_count++;
    }
    initial_denom ^= 1;
    initial_num ^= 1;
  }
}

int main(void) {

  int count = 0;

  count_rationals(&count, 100, 1);

  return EXIT_SUCCESS;
}
