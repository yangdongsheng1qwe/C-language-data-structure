#include <stdio.h>
#include<stdlib.h>
int main(void) {
    
    int arr1[5][5] = {
        { 1,0,3,0,6 },
        { 4,4,0,0,0 },
        { 0,0,3,2,0 },
        { 9,0,4,0,0 },
        { 6,0,0,0,0 }
    };

    /* ---------- 1. 基本事实 ---------- */
    printf_s("===== 1. arr1 的基本事实 =====\n");
    printf_s("arr1      = %p\n", (void*)arr1);
    printf_s("sizeof(arr1)    = %zu 字节（整个数组）\n", sizeof arr1);
    printf_s("sizeof(arr1[0]) = %zu 字节（一行）\n", sizeof arr1[0]);
    printf_s("sizeof(int)     = %zu 字节\n", sizeof(int));
    printf_s("sizeof(int *)   = %zu 字节（指针”）\n", sizeof(int*));

    /* ---------- 2. 内存逐字节 ---------- */
    printf_s("\n===== 2. 内存前 16 字节，每 4 字节是一个 int =====\n");
    unsigned char* b = (unsigned char*)arr1;
    for (int i = 0; i < 16; i++) {
        printf_s("%02X ", b[i]);
        if (i % 4 == 3) printf("   <- 第 %d 个 int\n", i / 4);
    }

    /* ---------- 3. 正确姿势：行指针 ---------- */
    printf_s("\n===== 3. 当作 int (*)[5]：编译器算地址 =====\n");
    int (*row)[5] = arr1;
    printf_s("row       = %p\n", (void*)row);
    printf_s("row[0]    = %p\n", (void*)row[0]);
    printf_s("row[1]    = %p   （+%td 字节，正好一行）\n",
        (void*)row[1], (char*)row[1] - (char*)row[0]);
    printf_s("row[0][0] = %d, row[1][0] = %d\n", row[0][0], row[1][0]);

    /* ---------- 4. 强行当二级指针 ---------- */
    printf_s("\n===== 4. 强行当作 int**：去内存读指针 =====\n");
    int** t = (int**)arr1;
    printf_s("t    = %p\n", (void*)t);
    printf_s("t[0] = %p   ← 读前 8 字节当指针\n", (void*)t[0]);
    printf_s("t[1] = %p   ← 读偏移 8 的 8 字节\n", (void*)t[1]);

    /* 下一行千万别取消注释，会直接崩： */
    printf_s("%d\n", t[0][0]);
    /* ---------- 5. 真正的 int** 长什么样 ---------- */
    printf_s("\n===== 5. 真正的 int** 长什么样 =====\n");
    int* rows[5];
    for (int i = 0; i < 5; i++) rows[i] = arr1[i];
    printf_s("rows    = %p（这排真实指针的位置）\n", (void*)rows);
    printf_s("rows[0] = %p（指向第 0 行）\n", (void*)rows[0]);
    printf_s("rows[1] = %p（指向第 1 行）\n", (void*)rows[1]);
    printf_s("rows[1] - rows[0] = %td 字节\n",
        (char*)rows[1] - (char*)rows[0]);
    printf_s("rows[0][0] = %d  ← 这时双下标才是对的\n", rows[0][0]);

    return 0;
}