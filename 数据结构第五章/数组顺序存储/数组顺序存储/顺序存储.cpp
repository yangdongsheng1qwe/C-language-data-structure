#include<stdlib.h>
#include<stdarg.h>
#include<stdio.h>d
#define ElemType int
#define MAX_ARRAY_DIN 6
#define ERROR NULL
typedef enum {
	Status_ERROR= -1,
	Status_OK
}Status;
typedef struct {
	ElemType* base; //数组元素基址 
	int dim; //数组维度
	int* bounds; //数组维界基址 
	int* constants; //数组映像函数常量基址 
}*Array;
//----------基本操作函数原型-------
//构造数组 若维数dim和随后的各委长度合法
Array NewArray(int dim, ...) {
	if (dim <= 0) return ERROR;
	Array arr;
	if(!(arr = (Array)malloc(sizeof(*arr))))return ERROR;
	arr->dim = dim;
	if (!(arr->bounds = (int*)malloc(sizeof(int) * dim)))return ERROR;
	if (!(arr->constants = (int*)malloc(sizeof(int) * dim)))return ERROR;
	va_list ap;
	va_start(ap, dim);
	int total = 1;
	for (int i = 0; i < dim; i++) {
		int b = va_arg(ap, int);
		if (b <= 0) { va_end(ap); return ERROR; }
		arr->bounds[i] = b;
		total *= b;
	}
	va_end(ap);
	int c = 1;
	for (int i = dim - 1; i >= 0; i--) {
		arr->constants[i] = c;
		c *= arr->bounds[i];
	}
	if (!(arr->base = (ElemType*)malloc(sizeof(ElemType) * total)))return ERROR;
	return arr;
}
//回收数组A，返回NULL
Array FreeArray(Array A){
	free(A->bounds);
	free(A->constants);
	free(A->base);
	free(A);
	return NULL;
}
//放入元素
Status PutElem(Array A, ElemType e, ...){
	va_list ap;
	va_start(ap, A->dim);
	int pos = 0;
	for (int i = 0; i < A->dim; i++) {
		int b = va_arg(ap, int);
		if (b > A->bounds[i]) {
			va_end(ap); return Status_ERROR;
		}
		pos += A->constants[i] * b;
	}
	A->base[pos] = e;
	return Status_OK;
}
//得到元素
ElemType GetElem(Array A, ...) {
	va_list ap;
	va_start(ap, A->dim);
	int pos = 0;
	for (int i = 0; i < A->dim; i++) {
		int b = va_arg(ap, int);
		if (b >= A->bounds[i]) {
			va_end(ap); return Status_ERROR;
		}
		pos += A->constants[i] * b;
	}
	return A->base[pos];
}
int main() {
	printf("请输入是几位数组");
	int n;
	scanf_s("%d", &n);
	printf("请输入每位维数");
	int* arr = 
	
}
