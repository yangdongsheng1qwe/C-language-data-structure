#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define INIT_CAP 16

/* ---------- 集合类型：顺序表实现 ---------- */
typedef struct Set {
    char **strs;   /* 元素数组（每个元素是独立分配的字符串） */
    int size;      /* 容量 */
    int count;     /* 当前元素个数 */
} Set, *SetN;

/* ---------- 内部工具：复制字符串 ---------- */
static char *StrDup(const char *s) {
    size_t n = strlen(s) + 1;
    char *p = (char *)malloc(n);
    if (p) memcpy(p, s, n);
    return p;
}

/* ---------- 新建空集合 ---------- */
SetN NewSet(void) {
    SetN S = (SetN)malloc(sizeof(Set));
    if (!S) return NULL;
    S->strs = (char **)malloc(sizeof(char *) * INIT_CAP);
    if (!S->strs) {
        free(S);
        return NULL;
    }
    S->size = INIT_CAP;
    S->count = 0;
    return S;
}

/* ---------- 销毁集合（释放全部元素和自身） ---------- */
int FreeSet(SetN S) {
    if (!S) return 0;
    for (int i = 0; i < S->count; i++) {
        free(S->strs[i]);
    }
    free(S->strs);
    free(S);
    return 1;
}

/* ---------- 清空集合（保留集合本身） ---------- */
int ClearSet(SetN S) {
    if (!S) return 0;
    for (int i = 0; i < S->count; i++) {
        free(S->strs[i]);
    }
    S->count = 0;
    return 1;
}

/* ---------- 集合大小 / 元素个数 ---------- */
int SetSize(SetN S) {
    return S ? S->count : -1;
}

/* ---------- 成员判定：str 是否在集合中 ---------- */
bool InSet(SetN S, const char *str) {
    if (!S || !str) return false;
    for (int i = 0; i < S->count; i++) {
        if (strcmp(S->strs[i], str) == 0) {
            return true;
        }
    }
    return false;
}

/* ---------- 查找元素下标，未找到返回 -1 ---------- */
int SeekSet(SetN S, const char *str) {
    if (!S || !str) return -1;
    for (int i = 0; i < S->count; i++) {
        if (strcmp(S->strs[i], str) == 0) {
            return i;
        }
    }
    return -1;
}

/* ---------- 添加元素：成功 1；重复或失败 0 ---------- */
int AddSet(SetN S, const char *str) {
    if (!S || !str) return 0;
    if (InSet(S, str)) return 0;              /* 集合内不允许重复 */

    if (S->count >= S->size) {                /* 容量不足则翻倍扩容 */
        int newCap = S->size * 2;
        char **p = (char **)realloc(S->strs, sizeof(char *) * (size_t)newCap);
        if (!p) return 0;                     /* 扩容失败，原集合仍可用 */
        S->strs = p;
        S->size = newCap;
    }

    char *copy = StrDup(str);                 /* 复制一份，集合自己管理内存 */
    if (!copy) return 0;
    S->strs[S->count] = copy;
    S->count++;
    return 1;
}

/* ---------- 删除元素：成功 1；不存在或失败 0 ---------- */
int DelSet(SetN S, const char *str) {
    if (!S || !str) return 0;
    int i = SeekSet(S, str);
    if (i < 0) return 0;

    free(S->strs[i]);
    for (int j = i; j < S->count - 1; j++) {  /* 后面元素前移，不越界 */
        S->strs[j] = S->strs[j + 1];
    }
    S->count--;
    return 1;
}

/* ---------- 打印集合 ---------- */
int PriSet(SetN S) {
    if (!S) {
        printf("<NULL>");
        return 0;
    }
    printf("{");
    for (int i = 0; i < S->count; i++) {
        if (i > 0) printf(", ");
        printf("%s", S->strs[i]);
    }
    printf("}");
    return 0;
}

/* ---------- S1 的每个元素是否都在 S2 中（S1 含于 S2） ---------- */
bool SameSet(SetN S1, SetN S2) {
    if (!S1 || !S2) return false;
    for (int i = 0; i < S1->count; i++) {
        if (!InSet(S2, S1->strs[i])) {
            return false;
        }
    }
    return true;
}

/* ---------- 子集判定：S1 是否为 S2 的子集 ---------- */
bool SonSet(SetN S1, SetN S2) {
    if (!S1 || !S2) return false;
    if (S1->count > S2->count) return false;
    return SameSet(S1, S2);
}

/* ---------- 深拷贝集合 ---------- */
SetN DcpySet(SetN S) {
    if (!S) return NULL;
    SetN S1 = NewSet();
    if (!S1) return NULL;
    for (int i = 0; i < S->count; i++) {
        AddSet(S1, S->strs[i]);
    }
    return S1;
}

/* ---------- 并集 S1 + S2 ---------- */
SetN UnSet(SetN S1, SetN S2) {
    if (!S1 && !S2) return NewSet();
    if (!S1) return DcpySet(S2);
    if (!S2) return DcpySet(S1);

    SetN S = DcpySet(S1);
    if (!S) return NULL;
    for (int i = 0; i < S2->count; i++) {
        AddSet(S, S2->strs[i]);               /* 重复元素由 AddSet 拒绝 */
    }
    return S;
}

/* ---------- 交集 S1 ∩ S2：保留双方共有的元素 ---------- */
SetN Interset(SetN S1, SetN S2) {
    SetN S = NewSet();
    if (!S) return NULL;
    if (!S1 || !S2) return S;                 /* 任一为空集合，交集为空 */

    for (int i = 0; i < S1->count; i++) {
        if (InSet(S2, S1->strs[i])) {
            AddSet(S, S1->strs[i]);
        }
    }
    return S;
}

/* ---------- 差集 S1 - S2：在 S1 中但不在 S2 中的元素 ---------- */
SetN DifSet(SetN S1, SetN S2) {
    if (!S1) return NewSet();
    SetN S = DcpySet(S1);
    if (!S || !S2) return S;

    for (int i = 0; i < S2->count; i++) {
        DelSet(S, S2->strs[i]);
    }
    return S;
}


static bool ReadLine(char *buf, int cap) {
    if (!fgets(buf, cap, stdin)) {
        buf[0] = '\0';
        return false;
    }
    size_t len = strlen(buf);
    while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) {
        buf[--len] = '\0';
    }
    return true;
}

/* 读取一个整数选项；非法输入返回 -1，输入结束返回 -2 */
static int ReadInt(const char *prompt) {
    char line[32];
    char *end = NULL;
    long v;
    printf("%s", prompt);
    if (!ReadLine(line, (int)sizeof(line))) return -2;
    v = strtol(line, &end, 10);
    if (end == line) return -1;
    while (*end == ' ' || *end == '\t') end++;
    if (*end != '\0') return -1;
    return (int)v;
}

static void ShowSets(SetN A, SetN B) {
    printf("\n----------------------------------------\n");
    printf("A = ");
    PriSet(A);
    printf("   (%d 个元素)\n", SetSize(A));
    printf("B = ");
    PriSet(B);
    printf("   (%d 个元素)\n", SetSize(B));
    printf("----------------------------------------\n");
}

/* 选择要操作的集合；非法选择返回 NULL */
static SetN PickSet(SetN A, SetN B) {
    char line[32];
    printf("操作哪个集合？(A/B): ");
    if (!ReadLine(line, (int)sizeof(line))) return NULL;
    if (line[0] == 'A' || line[0] == 'a') return A;
    if (line[0] == 'B' || line[0] == 'b') return B;
    printf("无效选择，已取消。\n");
    return NULL;
}

/* 读取一个元素（整行内容，允许空格；空行代表取消） */
static bool ReadElement(char *buf, int cap) {
    printf("输入元素。: ");
    if (!ReadLine(buf, cap)) return false;
    if (buf[0] == '\0') {
        printf("已取消。\n");
        return false;
    }
    return true;
}

int main(void) {
    SetN A = NewSet();
    SetN B = NewSet();
    if (!A || !B) {
        printf("内存分配失败。\n");
        FreeSet(A);
        FreeSet(B);
        return 1;
    }

    printf("集合数据结构测试程序\n");
 

    for (;;) {
        char buf[128];
        SetN S = NULL;
        SetN R = NULL;
        int op;

        ShowSets(A, B);
        printf("                 集合操作菜单\n");
        printf("  1. 重置集合 A          2. 重置集合 B\n");
        printf("  3. 添加元素            4. 删除元素\n");
        printf("  5. 成员判定            6. 子集判定\n");
        printf("  7. 并集                8. 交集\n");
        printf("  9. 差集 A-B           10. 集合大小\n");
        printf(" 11. 清空集合\n");
        printf("  0. 退出\n");

        op = ReadInt("请选择操作: ");
        if (op == -2) {
            printf("\n输入结束，退出。\n");
            break;
        }

        switch (op) {
        case 1:
            FreeSet(A);
            A = NewSet();
            if (!A) {
                printf("内存分配失败。\n");
                FreeSet(B);
                return 1;
            }
            printf("A 已重置为空集。\n");
            break;

        case 2:
            FreeSet(B);
            B = NewSet();
            if (!B) {
                printf("内存分配失败。\n");
                FreeSet(A);
                return 1;
            }
            printf("B 已重置为空集。\n");
            break;

        case 3:
            S = PickSet(A, B);
            if (S && ReadElement(buf, (int)sizeof(buf))) {
                if (AddSet(S, buf)) {
                    printf("已添加：%s\n", buf);
                } else {
                    printf("未添加：该元素已存在（或内存不足）。\n");
                }
            }
            break;

        case 4:
            S = PickSet(A, B);
            if (S && ReadElement(buf, (int)sizeof(buf))) {
                if (DelSet(S, buf)) {
                    printf("已删除：%s\n", buf);
                } else {
                    printf("未删除：集合中没有该元素。\n");
                }
            }
            break;

        case 5:
            S = PickSet(A, B);
            if (S && ReadElement(buf, (int)sizeof(buf))) {
                printf("%s", InSet(S, buf) ? "该元素在集合中。\n" : "该元素不在集合中。\n");
            }
            break;

        case 6:
            printf("A 是 B 的子集？%s\n", SonSet(A, B) ? "是" : "否");
            printf("B 是 A 的子集？%s\n", SonSet(B, A) ? "是" : "否");
            break;

        case 7:
            R = UnSet(A, B);
            if (!R) {
                printf("内存分配失败。\n");
                break;
            }
            printf("并集 = ");
            PriSet(R);
            printf("\n");
            FreeSet(R);
            break;

        case 8:
            R = Interset(A, B);
            if (!R) {
                printf("内存分配失败。\n");
                break;
            }
            printf("交集 = ");
            PriSet(R);
            printf("\n");
            FreeSet(R);
            break;

        case 9:
            R = DifSet(A, B);
            if (!R) {
                printf("内存分配失败。\n");
                break;
            }
            printf("差集 A-B = ");
            PriSet(R);
            printf("\n");
            FreeSet(R);
            break;

        case 10:
            S = PickSet(A, B);
            if (S) {
                printf("集合大小为 %d。\n", SetSize(S));
            }
            break;

        case 11:
            S = PickSet(A, B);
            if (S) {
                ClearSet(S);
                printf("已清空。\n");
            }
            break;

        case 0:
            printf("再见。\n");
            FreeSet(A);
            FreeSet(B);
            return 0;

        default:
            printf("无效的选项。\n");
            break;
        }
    }

    FreeSet(A);
    FreeSet(B);
    return 0;
}
