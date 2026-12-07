#include<stdio.h>
//准备工作
#define OK 1
#define ERROR 0
#define OVERFLOW -2
#define DVERFLOW -3

//VRType定义这个弧的权值
typedef int VRType;
typedef char VexType;
typedef int InfoType;
//图的类型枚举
//{有向图 有向网,无向图 无向网}
typedef enum {DG,DN,UDG,UDN}GraphKind;

//邻接矩阵
typedef struct ArcCell {
	VRType adj;

	InfoType info; //弧的相关信息
}ArcCell,**AdjMatrix;//设置邻接矩阵就是这个adjmatrix

typedef struct {
	VexType* vexs; //顶点动态数组
	AdjMatrix arcs; //邻接矩阵
	int n, a;//图的定点数和弧边数
	GraphKind kind;//图的类型
	int count; //内置计数器(应用常用)
	int* visited;//标志动态数组可常驻也可回收
	int* curs; //迭代位标向量 支持nextadjvex等基本操作和应用
}*MGraph;//图的数组(邻接矩阵)表示指针类型

//简单说一下:这个实现我的理解是 在图的内部实现一个邻接矩阵即二维数组 同时加一个动态存储
//节点元素的数组实现一个全面得操作

//为构造图的存储结构定义的辅助类型

//返回值专用返回节点集和节点数
typedef struct VexTypeN {
	VexType* V;
	int n;
}*JVexTypeN;
//返回弧长和弧长数
typedef struct ArcInfoN {
	ArcInfo * A;
	int e;
}*JArcInfoN;

//这个就是准备一下弧的集合
typedef struct {
	VexType v1, v2; //边的两端v1是弧尾 v2是弧头
	int weight; //边的权值
}ArcInfo; //弧的输入信息

//封装输入输出代码
//节点输入函数
static inline void Read_VexType(VexType* p) {
	scanf("%c", p);
}
//节点输出函数
static inline void Print_VexType(VexType p) {
	printf_s("%c", p);
}

//终端输入打造自己的节点集
JVexTypeN CreatVex() {
	JVexTypeN J = (JVexTypeN)malloc(sizeof(struct VexTypeN));
	scanf_s("%d", &(J->n));
	J->V = (VexType*)malloc(sizeof(VexType) * J->n);
	for (int i = 0; i < J->n; i++) {
		scanf("%c", J->V[i]);
	}
	return J;
}
//输入打造自己的弧边集
JArcInfoN CreatVex() {
	JArcInfoN J = (JArcInfoN)malloc(sizeof(struct ArcInfoN));
	scanf_s("%d", &(J->e));
	J->A = (ArcInfo*)malloc(sizeof(ArcInfo));
	for (int i = 0; i < J->e; i++) {
		scanf("%c", J->A[i]);
	}
	return J;
}
/*设置完成输入的要求

//开始基础操作
//初始化图
*/

/// <summary>
/// 为邻接矩阵分配n*n的空间
/// </summary>
/// <param name="n">图的n个元素</param>
/// <returns>图的邻接矩阵的索引</returns>
AdjMatrix callocAdjMatrix(int n) {
	AdjMatrix p;//二重指针p指向分配的n个Arccell类型指针(每个行头指针存基址)
	if (!(p = (AdjMatrix)malloc(n * sizeof(ArcCell*))))exit(OVERFLOW);
	if (!(p[0] = (ArcCell*)calloc(n * n, sizeof(ArcCell))))exit(DVERFLOW);
	for (int i = 1; i < n; i++) {
		p[i] = p[0] + i * n;
	}
	return p;
}

//构建有向图
MGraph MakeDG(VexType*V,int n,ArcInfo*A,int e){

}
//构建有向网
MGraph MakeDN(VexType* V, int n, ArcInfo* A, int e) {

}
//构建无向图G
MGraph MakeUDG(VexType* V, int n, ArcInfo* A, int e) {

}
//构建无向网G
MGraph MakeUDH(VexType* V, int n, ArcInfo* A, int e) {

}

//构建图G
MGraph MakeGraph(GraphKind kind, VexType* V, int n, ArcInfo* A, int e) {
	//注意一些边界的问题
	if (n < 0 || e < 0 || !V || !A)return NULL;
	switch (kind) {
	case DG:return MakeDG(V, n, A, e);
	case DN:return MakeDN(V, n, A, e);
	case UDG:return MakeUDG(V, n, A, e);
	case UDN:return MakeUDH(V, n, A, e);
	default:return NULL;
	}
}


int main() {
	
}
