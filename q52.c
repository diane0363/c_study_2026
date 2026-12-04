/*
[문제52] 아래와 같이 주어진 배열이 있다. 배열의 내용을 Deep Copy(깊은 복사)하는 코드를 작성
int source[5] = {1, 2, 3, 4, 5};

1)함수 prototype
void output(int *); //  배열 출력 함수

2) 실행 결과
원  본:    1   2   3   4   5
복사본:    1   2   3   4   5
... 값 수정 ...
원  본:    1   2   3   4   5
복사본:    1   2  60   4   5
*/

#include <stdio.h>
#include <string.h> // memcpy
#include <stdlib.h> // malloc, free
#define NUM 5

void output(const int *arr, size_t n); // 출력만 하므로 const, 배열 길이 인수 추가
// size_t : 원소 크기(바이트) 뿐만이 아니라 메모리 안의 크기나 개수에도 사용

int main(void)
{

  int source[NUM] = {1, 2, 3, 4, 5};
  int *copy = malloc(NUM * sizeof *copy);

  // NULL 검사
  if (copy == NULL)
  {
    fprintf(stderr, "메모리 부족");
    return EXIT_FAILURE;
  }

  // 값 복사
  memcpy(copy, source, sizeof source);

  // 출력 1
  printf("원 본:");
  output(source, NUM);
  printf("복사본:");
  output(copy, NUM);

  // 수정
  copy[2] = 60;

  // 출력 2
  printf("원 본:");
  output(source, NUM);
  printf("복사본:");
  output(copy, NUM);

  // free
  free(copy);

  return 0;
}

void output(const int *arr, size_t n)
{
  for (size_t i = 0; i < n; i++)
  {
    printf("\t%d", arr[i]);
  }
  printf("\n");
}
