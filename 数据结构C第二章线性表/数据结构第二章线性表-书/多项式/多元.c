#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define TRUE 1
#define FALSE 0
#define OK 1
#define ERROR 0
#define INFEASIBLE -1
#define OVERFLOW -2
#define EPS 1e-6f
//这个主要是为了解决一元多项式的问题
//我不打算采用数组 打算链表加系数
typedef struct {
	float coef; //系数
	int expn;//指数
}Term;
typedef struct Node {
	Term term;
	struct Node* next;
}Node, * Poly;
//为了产生返回值的
//就是返回两个值
struct Nodes {
	struct Node* p1;
	struct Node* p2;
};
Poly InitPoly(float coef, int expn) {
	Poly P = (Poly)calloc(1,sizeof(Node));
	P->term.coef = coef;
	P->term.expn = expn;
	P->next = NULL;
	return P;
}
Poly InitPolyPoly(Poly K) {
	Poly P = (Poly)calloc(1, sizeof(Node));
	P->term.coef = K->term.coef;
	P->term.expn = K->term.expn;
	return P;
}
Poly CreatePoly(Term ts[], int n) {
	int i = 0;
	Poly P,e;
	if (!(P = (Node*)calloc(1,sizeof(Node))))return ERROR;
	P->next = NULL;
	e = P;
	i++;
	while (i <= n) {
		Poly q;
		if (!(q = (Node*)calloc(1,sizeof(Node))))return ERROR;
		q->term = ts[i - 1];
		e->next = q;
		e = e->next;
		i++;
	}
	return P;
}
Poly FreePoly(Poly P) {
	if (!P)return ERROR;
	Poly q;
	while (P != NULL) {
		q = P;
		P = P->next;
		free(q);
	}
	return NULL;
}
int PolyLen(Poly P) {
	if (!P)return ERROR;
	int i = 0;
	while (P != NULL) {
		P = P->next;
		i++;
	}
	return i-1;
}
void PrintPoly(Poly P) {
	if (P == NULL) {
		printf("结果为0");
		return;
	}
	P = P->next;
	while (P->next != NULL) {
		if (P->term.expn > 0)
			printf("%.2fx^%d+", P->term.coef, P->term.expn);
		else {
			printf("%.2fx^(%d)+", P->term.coef, P->term.expn);
		}
		P = P->next;
	}
	if (P->term.expn > 0)
		printf("%.2fx^%d\n", P->term.coef, P->term.expn);
	else {
		printf("%.2fx^(%d)\n", P->term.coef, P->term.expn);
	}
}
Poly fuzhi(Poly pa) {
	Poly pL,pd;
	pL = InitPolyPoly(pa);
	pd = pL;
	while (pa->next) {
		pa = pa->next;
		pL->next = InitPolyPoly(pa);
		pL = pL->next;
	}
	return pd;
}
//深拷贝方便在函数中使用 避免改变原链表
Poly deepCopyPoly(Poly p) {
	Poly g = InitPolyPoly(p);
	Poly y = g;
	while (p->next != NULL) {
		g->next = InitPolyPoly(p->next);
		p = p->next;
		g = g->next;
	}
	return y;
}
Poly AddPoly(Poly pa, Poly pb) {
	Poly pc,pd;
	if(!pa || !pb)return ERROR;
	if (!(pc = (Node*)calloc(1,sizeof(Node))))return ERROR;
	pa = pa->next;
	pb = pb->next;
	pd = pc;
	while (pa && pb) {
		if (pa->term.expn < pb->term.expn) {
			Poly ph = InitPolyPoly(pa);
			pd->next= ph;
			pa = pa->next;
			pd = pd->next;
		}
		else if(pa->term.expn > pb->term.expn) {
			Poly ph = InitPolyPoly(pb);
			pd->next = ph;
			pb = pb->next;
			pd = pd->next;
		}
		else {
			if ((pa->term.coef + pb->term.coef) == 0) {
				pa = pa->next;
				pb = pb->next;
			}
			else {
				Poly P;
				float sum = pa->term.coef + pb->term.coef;
				P = InitPoly(sum, pa->term.expn);
				pd->next = P;
				pa = pa->next;
				pb = pb->next;
				pd = pd->next;
			}
		}
	}
	if (pa) {
		pd->next = fuzhi(pa);
	}
	if (pb) {
		pd->next = fuzhi(pb);
	}
	return pc;
}
//减法 pa被减数 pb减数
//返回的是一个带头结点的链表
//有问题 为什么开始多一个
Poly SubPoly(Poly pa, Poly pb) {
	Poly pc = (Poly)calloc(1,sizeof(Node));
	Poly pd = pc;
	pa = pa->next;
	pb = pb->next;
	while (pa && pb) {
		if (pa->term.expn < pb->term.expn) {
			pd->next = InitPolyPoly(pa);
			pa = pa->next;
			pd = pd->next;
		}
		else if (pa->term.expn - pb->term.expn<EPS) {
			if (pa->term.coef == pb->term.coef) {
				pa = pa->next;
				pb = pb->next;
			}
			else {
				pd->next = InitPoly(pa->term.coef - pb->term.coef, pa->term.expn);
				pa = pa->next;
				pb = pb->next;
				pd = pd->next;
			}
		}
		else {
			pd->next = InitPoly(-pb->term.coef,pb->term.expn);
			pd = pd->next;
			pb = pb->next;
		}
	}
	if (pa) {
		pd->next = fuzhi(pa);
	}
	if (pb) {
		while (pb) {
			pd->next = InitPoly(-(pb->term.coef),pb->term.expn);
			pd = pd->next;
			pb = pb->next;
		}
	}
	return pc;
}
//一对多相乘 pa多 pb一
Poly OnetoMul(Poly pa, Poly pb) {
	Poly pc,pd = (Poly)calloc(1,sizeof(Node));
	pc = pd;
	pa = pa->next;
	float coef = pb->term.coef;
	int expn = pb->term.expn;
	while (pa != NULL) {
		Poly p = InitPoly(pa->term.coef * coef, pa->term.expn + expn);
		pd->next = p;
		pa = pa->next;
		pd = pd->next;
	}
	return pc;
}

//多项式相乘
//一个以另一个的每一项相乘 得出结果 之后把这些相加到一起
Poly MulPoly(Poly pa, Poly pb) {
	int m = PolyLen(pb);
	//以m为个数 即 设置
	Poly* ps = (Poly*)calloc(m, sizeof(Poly));
	if (ps == NULL) {
		return ERROR;
	}
	int i = 0;
	pb = pb->next;
	while (pb != NULL) {
		ps[i] = OnetoMul(pa, pb);
		i++;
		pb = pb->next;
	}
	//ai修的
	Poly result = ps[0];
	for (int i = 1
		; i < m; i++) {
		Poly temp = AddPoly(result, ps[i]);
		FreePoly(result);
		FreePoly(ps[i]);
		result = temp;
	}
	free (ps);
	return result;
	//for (int i = 0; i < m - 1; i++) {
	//	Poly temp = ps[i];
	//	ps[i + 1] = AddPoly(ps[i], ps[i + 1]);
	//	FreePoly(temp);
	//}
	//return ps[m - 1];
}
Poly MaxPoly(Poly pa) {
		if (pa == NULL)
			return NULL;
		while (pa->next != NULL) {
			pa = pa->next;
		}
		return pa;
}
	
struct Nodes DivPoly(Poly pa, Poly pb) {
	Poly ph, pc,po,pa1;
	pa1 = deepCopyPoly(pa);
	int h;
	float cofe;
	// pc是商
	pc = (Poly)malloc(sizeof(Node));
	pc->next = NULL;
	ph = pc;
	po = pb;
	while (MaxPoly(pa1)->term.expn>=MaxPoly(pb)->term.expn)
	{
		h = MaxPoly(pa1)->term.expn - MaxPoly(pb)->term.expn;
		cofe = MaxPoly(pa1)->term.coef / MaxPoly(pb)->term.coef;
		//相当于有头结点的入栈
		//因为最后才是最大的项
		Poly p = pc->next;
		pc->next = InitPoly(cofe, h);
		pc->next->next = p;
		po = OnetoMul(pb, pc->next);
		Poly old = pa1;
		pa1 = SubPoly(pa1, po);
		FreePoly(old);
		FreePoly(po);                     // po 用完即释放
		//po = OnetoMul(pb, pc->next);
		//pa1 = SubPoly(pa1, po);
	}
	struct Nodes N;
	N.p1 = ph;
	N.p2 = pa1;
	return N;
}
int main() {
	Term ts[3] = { {1.2f,2},{2.3f,3},{3,5} };
	Term ts1[4] = { {1.1f,1},{3.3f,4},{-2.3f,5}, {-3.5f,6} };
	Poly Pa = CreatePoly(ts, 3);
	Poly Pb = CreatePoly(ts1, 4);
	PrintPoly(Pb);
	PrintPoly(Pa);
	Poly Pc = AddPoly(Pb, Pa);
	PrintPoly(Pc);
	PrintPoly(Pb);
	PrintPoly(Pa);
	//减法检验代码
	printf("=====================\n");
	Poly pk = SubPoly(Pa, Pb);
	PrintPoly(Pa);
	PrintPoly(Pb);
	PrintPoly(pk);


	printf("=====================================\n");
	Poly p = MulPoly(Pa, Pb);
	PrintPoly(Pa);
	PrintPoly(Pb);
	PrintPoly(p);
	printf("===============================\n");
	
	PrintPoly(Pb);
	PrintPoly(Pa);
	struct Nodes s = DivPoly(Pb, Pa);
	PrintPoly(s.p1);
	PrintPoly(s.p2);
}

