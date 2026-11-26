/*
[문제49] 문자열 개수 세기
알파벳 대소문자, 숫자, 특수문자로 구성된 문자열에서 알파벳 대문자의개수, 소문자의 개수, 숫자의 개수, 특수문자의 개수를 구하여
출력하는 코드를 완성하시오(정의한 함수를 사용하지 않고 개발하시오.)
  // [0]: 대문자의개수
  // [1]: 소문자의 개수
  // [2]: 숫자의 개수
  // [3]: 특수 문자의 개수
2) 실행 결과
  대문자의 개수: 10
  소문자의 개수: 249
  숫자의 개수: 0
  특수문자의 개수: 80
3) 함수 Prototype
• main()함수에서는 문자열을 선언하고
•문자열을 count함수로 넘기고, 그 함수안에서 데이터의 개수를 세는 배열을 선언하고, 개수를 센 후 배열을 반환
• C언어에서는 지역변수로 선언된 배열은 반환할 수 없음.
배열명은 주소이고, 그 주소가 반환되면서 할당된 메모리 공간도 반납되는 것임!
*/
#include <stdio.h>

enum { UPPER, LOWER, DIGIT, SPECIAL, KIND_COUNT }; /* 0, 1, 2, 3, 4 */

int *count(const char *);

int main(void) {
    const char str[] =
        "Hello, it's me "
        "I was wondering if after all these years you'd like to meet To go "
        "over "
        "everything "
        "They say that time 's supposed to heal ya, but I ain' t done much "
        "healing "
        "Hello, can you hear me? "
        "I 'm in California dreaming about who we used to be When we were "
        "younger "
        "and free "
        "I' veforgotten how it felt before the world fell at our feet ";

    int *cnt = count(str);

    printf("대문자의 개수: %d\n", cnt[UPPER]);
    printf("소문자의 개수: %d\n", cnt[LOWER]);
    printf("숫자의 개수: %d\n", cnt[DIGIT]);
    printf("특수문자의 개수: %d\n", cnt[SPECIAL]);

    return 0;
}

int *count(const char *str) {
    static int arr[KIND_COUNT];

    for (int i = 0; i < KIND_COUNT; i++) {
        arr[i] = 0; /* static은 처음 한 번만 초기화되므로 매번 리셋 */
    }

    // 문자열의 끝에 도착할 때까지 숫자 매기기~
    for (; *str != '\0'; str++) {
        if ('A' <= *str && *str <= 'Z')
            arr[UPPER]++;
        else if ('a' <= *str && *str <= 'z')
            arr[LOWER]++;
        else if ('0' <= *str && *str <= '9')
            arr[DIGIT]++;
        else
            arr[SPECIAL]++;

        str++;
    }

    return arr;
}
