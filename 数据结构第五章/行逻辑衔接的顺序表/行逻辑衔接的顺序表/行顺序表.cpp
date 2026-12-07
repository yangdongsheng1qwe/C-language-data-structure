#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
//----稀疏矩阵的三元组顺序表存储表示------
#define MAX_ROW 100
#define MAX_COL 100
#define ElemType int
#define OVERFLOW -1
#define ERROR NULL
#define NUM 2
typedef enum {
	Status_ERROR = -1,
	Status_OK
}Status;
typedef struct {
	int i, j; // 航下标和列下标 
	ElemType e;
}Triple; //三元组类型
typedef struct {
	Triple* nzElem;
	int* rpos;
	int m;//矩阵的行数
	int n;//矩阵的列数
	int t;//矩阵的非零元个数
	int size;//三元组容量
}*RLSMat;
RLSMat allocRSLMat(int m, int n, int t) {
	if (m<1 || m>MAX_ROW || n<1 || n>MAX_COL)return NULL;
	RLSMat M;
	if (!(M = (RLSMat)malloc(sizeof(*M))))
		exit(OVERFLOW);
	if (!(M->nzElem = (Triple*)malloc((t + 1) * sizeof(Triple))))
		exit(OVERFLOW);
	if(!(M->rpos = (int*)malloc(sizeof(int)*(m+1))))
		exit(OVERFLOW);
	M->m = m; M->n = n; M->t = t;
	M->size = t;
	return M;
}
//扩容函数
bool reallocRLSMat(RLSMat M) {
	M->size *= NUM;
	Triple*p = (Triple*)realloc(M->nzElem, M->size * sizeof(Triple));
	if (!p) {
		return false;
	}
	M->nzElem = p;
	return true;
}
//判断元素是否为0
bool IsFull(ElemType e) {
	if (e == 0)return true;
	return false;
}
//转换函数
RLSMat TranRLSMat(int** arr, int m, int n) {
	int num = 0;
	for (int i = 0; i < m; i++) { //行
		for (int j = 0; j < n; j++) {
			if (!IsFull(arr[i][j])) {
				num++;
			}
		}
	}
	RLSMat M = allocRSLMat(m, n, num);
	int p = 0;
	bool first = true;
	for (int i = 0; i < m; i++) { //行
		first = true;
		for (int j = 0; j < n; j++) {
			if (!IsFull(arr[i][j])) {
				if (first) {
					M->rpos[i + 1] = j + 1;
					first = false;
				}
				M->nzElem[++p].e = arr[i][j];
				M->nzElem[p].i = i + 1;
				M->nzElem[p].j = j + 1;
			}
		}
	}
	return M;
}
//矩阵乘法
RLSMat MultSMat(RLSMat M, RLSMat N) {
	if (M || N || M->n != N->m)return ERROR;
	RLSMat Q = allocRSLMat(M->m, N->n, 2 * M->t);
	Q->t = 0;
	int qtemp[30],k,tp,p,ni,t,q,qj;
	if (M->t * N->t != 0) { //确保是非零的
		int mi;
		for (mi = 1; mi <= M->m; ++mi) {
			for (k = 1; k <= Q->n; ++k)qtemp[k] = 0;
			Q->rpos[mi] = Q->t + 1;//构建Q

			tp = M->rpos[mi + 1]-1;//mi行最后的元素的位置
			for (p = M->rpos[mi]; p <= tp; p++) {
				//M中mi行的每一个非零元
				ni = M->nzElem[p].j;//元素的列 在N中的行
				t = N->rpos[ni + 1];//ni行最后元素的后一个
				for (q = N->rpos[ni]; q < t; q++) {
					//去找和M中这个元素对应的N的元素
					qj = N->nzElem[q].j;//N中元素的列号

					qtemp[qj] += M->nzElem[p].e * N->nzElem[q].e;
				}
			}
			for (qj = 1; qj <= Q->n; ++qj) {
				if (qtemp[qj]) {
					if (++Q->t > Q->size)reallocRLSMat(Q);
					Q->nzElem[Q->t].i = mi;
					Q->nzElem[Q->t].e = qj;
					Q->nzElem[Q->t].e = qtemp[qj];
				}
			}
			Q->rpos[mi] = Q->t + 1;
		}
	}
	return Q;
}