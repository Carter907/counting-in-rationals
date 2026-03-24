#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void print_rat(int num, int denom) { printf("%d/%d\n", num, denom); }

void count_rationals(int *count, int limit, int slow) {

  int num = 1, denom = 1;
  int num_count = 0;
  int initial_denom = num, initial_num = denom;

  while (num_count < limit) {
	if (slow) sleep(1);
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
	  if (slow) sleep(1);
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
