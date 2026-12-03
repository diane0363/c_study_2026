/*
[문제51] 가변 배열의 생성
char *p[5](2차원 char 포인터 배열XXX, 포인터 5개짜리 1차원 배열)을 선언하여
문자열을 5개 입력 받아 다음과 같은 가변배열을 만들어 문자열을 저장하고 순번을 붙여
출력하고, 오름차순으로 정렬한 후 출력하는 코드를 작성하시오

2) 생성되는 메모리의 모양
p[0] s k y \0
p[1] m o o n \0
p[2] m o u n t a i n \0
p[3] t r e e \0
p[4] s t e a m \0

*/

#include <stdio.h>
#include <stdlib.h> // malloc, free, EXIT_SUCCESS, EXIT_FAILURE
#include <string.h> // strlen, strcspn, strcmp, memcpy

#define CNT 5
#define BUF_SIZE 100

static void print_words(char *words[], int n);

int main(void) {
    char *p[CNT] = {NULL};
    char buf[BUF_SIZE]; // 입력을 받아둘 고정 버퍼
    int status = EXIT_SUCCESS;

    // 입력 받아 길이에 맞게 할당
    for (int i = 0; i < CNT; i++) {
        printf("%d번째 문자열을 입력하시오: ", i + 1);
        fflush(stdout);
        if (fgets(buf, sizeof buf, stdin) == NULL) {
            fprintf(stderr, "입력을 읽지 못했습니다\n");
            status = EXIT_FAILURE;
            goto cleanup;
        }
        buf[strcspn(buf, "\n")] = '\0';

        size_t len = strlen(buf);
        p[i] = malloc(len + 1); // '\0' 자리
        // p[i] = malloc(len); // '\0' 자리를 빼고 실행 시
        if (p[i] == NULL) {
            fprintf(stderr, "메모리가 부족합니다.\n");
            status = EXIT_FAILURE;
            goto cleanup;
        }
        memcpy(p[i], buf, len + 1); // '\0'까지 복사
    }

    printf("\n## 정렬 전\n");
    print_words(p, CNT);

    // 버블 정렬 (주소 교환)
    for (int pass = 0; pass < CNT - 1; pass++) {   // CNT 만큼 반복
        for (int j = 0; j < CNT - 1 - pass; j++) { // 정렬된 수 제외 반복
            if (strcmp(p[j], p[j + 1]) > 0) {      // 첫번째 값이 크면 위치 교환
                char *tmp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = tmp;
            }
        }
    }

    printf("\n## 정렬 후\n");
    print_words(p, CNT);

cleanup:
    // 할당되지 않은 칸은 NULL이라 안전 (free(NULL))
    for (int i = 0; i < CNT; i++) {
        free(p[i]);
    }
    return status;
}

// 순번을 붙여 출력
static void print_words(char *words[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d. %s\n", i + 1, words[i]);
    }
}
