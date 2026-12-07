#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
//----稀疏矩阵的三元组顺序表存储表示------
#define MAX_ROW 100
#define MAX_COL 100
#define ElemType int
#define OVERFLOW -1
#define ERROR NULL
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
	int m, n, t; //矩阵的行数列数和非凌源的个数
	int size; //三元组表容量 
}*TSMat; //三元组顺序表指针类型
TSMat allocTSMat(int m, int n,int t) {
	if (m<1 || m>MAX_ROW || n<1 || n>MAX_COL)return NULL;
	TSMat M;
	if (!(M = (TSMat)malloc(sizeof(*M))))
		exit(OVERFLOW);
	if(!(M->nzElem= (Triple*)malloc((t+1)*sizeof(Triple))))
		exit(OVERFLOW);
	M->m = m; M->n = n; M->t = t;
	M->size = t;
	return M;
}

//判断元素是否为0
bool IsFull(ElemType e) {
	if (e == 0)return true;
	return false;
}

TSMat YuanTSMAt(ElemType** t,int m,int n) {
	int num = 0;
	for (int i = 0; i < m; i++) { //行
		for (int j = 0; j < n; j++) { 
			if (!IsFull(t[i][j])) {
				num++;
			}
		}
	}
	TSMat M = allocTSMat(m, n, num);
	int p = 0;
	for (int i = 0; i < m; i++) { //行
		for (int j = 0; j < n; j++) {
			if (!IsFull(t[i][j])) {
				M->nzElem[++p].e = t[i][j];
				M->nzElem[p].i = i+1;
				M->nzElem[p].j = j+1;
			}
		}
	}
	return M;
}
//1 转置矩阵
TSMat TransposeTSMat(TSMat M) {
	TSMat T = allocTSMat(M->n, M->m, M->t);
	int p = 0;
	for (int i = 0; i < M->n; i++) {
		for (int j = 1; j <= M->t; j++) {
			if (M->nzElem[j].j == i) {
				T->nzElem[++p].i = i;
				T->nzElem[p].j = M->nzElem[j].i;
				T->nzElem[p].e = M->nzElem[j].e;
			}
		}
	}
	return T;
}
//2,专职莒镇
TSMat FastTranspossSMat(TSMat M) { //快速转置
	if (!M)return NULL;
	TSMat T = allocTSMat(M->n, M->m, M->t);
	int* num = (int*)malloc(sizeof(int) * (M->n+1));
	int* cpos = (int*)malloc(sizeof(int) * (M->n+1));
	for (int i = 0; i <= M->n; i++)num[i] = 0;
	for (int i = 1; i <= M->t; i++) {
		num[M->nzElem[i].j]++;
	}
	cpos[1] = 1; //这个看的是转置之后的位置
	for (int i = 2; i <= M->n; i++) {
		cpos[i] = cpos[i - 1] + num[i - 1];
	}
	int p = 0;
	for (int i = 1; i <= M->t; i++) {
		int col = M->nzElem[i].j; p = cpos[col];
		T->nzElem[p].e = M->nzElem[i].e;
		T->nzElem[p].j = M->nzElem[i].i;
		T->nzElem[p].i = M->nzElem[i].j;
		cpos[col]++;
	}
	return T;
}
//寻找该矩阵是否在此位置存在元素

//矩阵的和
TSMat AddMat(TSMat M, TSMat N) {
	//保证双方的m和n相等
	if ((M->m != N->m) || (M->n != N->n))return ERROR;
	int i = 1, j = 1;
	int t = 0;
	while (i <= M->t && j <= N->t) {
		int row1 = M->nzElem[i].i;
		int row2 = N->nzElem[j].i;
		if (row1 > row2) {
			j++;
			t++;
		}
		else if (row1 < row2) {
			i++;
			t++;
		}
		else {
			int col1 = M->nzElem[i].i;
			int col2 = N->nzElem[j].i;
			if (col1 > col2) {
				j++;
				t++;
			}
			else if (col1 < col2) {
				i++;
				t++;
			}
			else {
				if (M->nzElem[i].e - N->nzElem[j].e == 0) {
					i++, j++;
					t++;
				}
				else {
					i++, j++;
					t++;
				}
			}
		}
	}
	if (i > M->t)t += N->t - j;
	if (j > N->t)t += M->t - i;
	i = 1, j = 1;
	TSMat T = allocTSMat(M->m, M->n, t);
	t = 1;
	while (i <= M->t && j <= N->t) {
		int row1 = M->nzElem[i].i;
		int row2 = N->nzElem[j].i;
		if (row1 > row2) {
			T->nzElem[t++] = N->nzElem[j];
			j++;
		}
		else if (row1 < row2) {
			T->nzElem[t++] = M->nzElem[j];
			i++;
		}
		else {
			int col1 = M->nzElem[i].i;
			int col2 = N->nzElem[j].i;
			if (col1 > col2) {
				T->nzElem[t] = N->nzElem[j];
				j++;
				t++;
			}
			else if (col1 < col2) {
				T->nzElem[t] = M->nzElem[j];
				i++;
				t++;
			}
			else {
				if (M->nzElem[i].e - N->nzElem[j].e == 0) {
					i++, j++;
					t++;
				}
				else {
					T->nzElem[t].e = N->nzElem[j].e+M->nzElem[i].e;
					T->nzElem[t].i = N->nzElem[j].i;
					T->nzElem[t].j = N->nzElem[j].j;
					i++, j++;
					t++;
				}
			}
		}
	}
	if (i > M->t) {
		for (; j <= N->t ;) {
			T->nzElem[t] = N->nzElem[j++];
			t++;
		}
	}
	if (j > N->t) {
		while (i <= M->t) {
			T->nzElem[t] = M->nzElem[i++];
			t++;
		}
	}
	return T;
}
//减法
TSMat SubSMAT(TSMat M, TSMat N) {
	//保证双方的m和n相等
	if ((M->m != N->m) || (M->n != N->n))return ERROR;
	int i = 1, j = 1;
	int t = 0;
	while (i <= M->t && j <= N->t) {
		int row1 = M->nzElem[i].i;
		int row2 = N->nzElem[j].i;
		if (row1 > row2) {
			j++;
			t++;
		}
		else if (row1 < row2) {
			i++;
			t++;
		}
		else {
			int col1 = M->nzElem[i].i;
			int col2 = N->nzElem[j].i;
			if (col1 > col2) {
				j++;
				t++;
			}
			else if (col1 < col2) {
				i++;
				t++;
			}
			else {
				if (M->nzElem[i].e - N->nzElem[j].e == 0) {
					i++, j++;
					t++;
				}
				else {
					i++, j++;
					t++;
				}
			}
		}
	}
	if (i > M->t)t += N->t - j;
	if (j > N->t)t += M->t - i;
	i = 1, j = 1;
	TSMat T = allocTSMat(M->m, M->n, t);
	t = 1;
	while (i <= M->t && j <= N->t) {
		int row1 = M->nzElem[i].i;
		int row2 = N->nzElem[j].i;
		if (row1 > row2) {
			T->nzElem[t++] = N->nzElem[j];
			j++;
		}
		else if (row1 < row2) {
			T->nzElem[t++] = M->nzElem[j];
			i++;
		}
		else {
			int col1 = M->nzElem[i].i;
			int col2 = N->nzElem[j].i;
			if (col1 > col2) {
				T->nzElem[t] = N->nzElem[j];
				j++;
				t++;
			}
			else if (col1 < col2) {
				T->nzElem[t] = M->nzElem[j];
				i++;
				t++;
			}
			else {
				if (M->nzElem[i].e - N->nzElem[j].e == 0) {
					i++, j++;
					t++;
				}
				else {
					T->nzElem[t].e = M->nzElem[j].e - N->nzElem[i].e;
					T->nzElem[t].i = N->nzElem[j].i;
					T->nzElem[t].j = N->nzElem[j].j;
					i++, j++;
					t++;
				}
			}
		}
	}
	if (i > M->t) {
		for (; j <= N->t;) {
			T->nzElem[t].e = -N->nzElem[j].e;
			T->nzElem[t].i = N->nzElem[j].i;
			T->nzElem[t].j = N->nzElem[j].j;
 			t++;
		}
	}
	if (j > N->t) {
		while (i <= M->t) {
			T->nzElem[t] = M->nzElem[i++];
			t++;
		}
	}
	return T;
}
//稀疏矩阵找对应元素的地方
bool Findenum(TSMat M, int m, int n,Triple p) {
	for (int t = 1; t <= M->t; t++) {
		if (M->nzElem[t].i == m) {
			if (M->nzElem[t].j == n) {
				p = M->nzElem[t];
				return true;
			}
		}
	}
	return false;
}

//矩阵乘积 M的列数等于N的行数
TSMat MultSMat(TSMat M, TSMat N) {
	if (M->n != N->m || M || N)return ERROR; //M N为空 并且M的行数不等于N的列数
	int total = 0;
	for (int i = 1; i <= M->m; i++) {
		for (int j = 1; j <= N->n; j++) {
			int jieguo = 0;
			for (int t = 1; t <= M->n; t++) {
				Triple m, n;
				if (Findenum(M, i, t, m) && Findenum(N, t, j, n)) {
					jieguo += m.e * n.e;
				}
			}
			if (jieguo != 0)total += 1;
		}
	}
	TSMat S = allocTSMat(M->m, N->n, total);
	total = 1;
	for (int i = 1; i <= M->m; i++) {
		for (int j = 1; j <= N->n; j++) {
			int jieguo = 0;
			for (int t = 1; t <= M->n; t++) {
				Triple m, n;
				if (Findenum(M, i, t, m) && Findenum(N, t, j, n)) {
					jieguo += m.e * n.e;
				}
			}
			if (jieguo != 0) {
				S->nzElem[total].e = jieguo;
				S->nzElem[total].i = i;
				S->nzElem[total].j = j;
 			}
		}
	}
	return S;
}
//稀疏矩阵转变成正常矩阵
int** tranfan(TSMat M) {
	int** arr = (int**)malloc(sizeof(int*) * M->m);
	for (int i = 0; i < M->m; i++) {
		arr[i] = (int*)malloc(sizeof(int) * M->n);
	}
	for (int i = 0; i < M->m; i++) {
		for (int j = 0; j < M->n; j++) {
			arr[i][j] = 0;
		}
	}
	for (int i = 0; i < M->t; i++) {
		arr[M->nzElem[i + 1].i-1][M->nzElem[i + 1].j-1] = M->nzElem[i + 1].e;
	}
	return arr;
}
int main() {
	int arr1[5][5] = {
		{ 1,0,3,0,6 },
		{ 4,4,0,0,0 },
		{ 0,0,3,2,0 },
		{ 9,0,4,0,0 },
		{ 6,0,0,0,0 }
	};
	int arr2[5][5] = {
		{ 0,0,4,5,6 },
		{ 8,0,0,0,3 },
		{ 6,0,0,0,0 },
		{ 4,9,0,0,0 },
		{ 4,8,9,1,1 }
	};
	ElemType* rows1[5], * rows2[5];
	for (int i = 0; i < 5; i++) {
		rows1[i] = arr1[i];      /* arr1[i] 本身就是 ElemType* */
		rows2[i] = arr2[i];
	}
	TSMat M1 = YuanTSMAt(rows1, 5, 5);
	TSMat M2 = YuanTSMAt(rows2, 5, 5);
	TSMat HE = AddMat(M1, M2);
	int** arr = tranfan(HE);
	for (int i = 0; i < 5; i++) {
		for (int j = 0; j < 5; j++) {
			printf_s("%d ", arr[i][j]);
		}
		printf_s("\n");
	}
	return 0;
}