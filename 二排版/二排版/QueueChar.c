#include<stdio.h>
#include<stdbool.h>
#include<string.h>

//输入文件中文本为英文文本，由多个文本行或空行组成，每个文本行由空格、单词和标点符号组成。对输入文本进行排版，并输出排版结果，排版要求：
//（1）排版参数包括：每个排版段落首行缩进字符数（缩进，缺省4）、每页行数（页长，缺省30）、每行最多字符数（页宽，缺省80）
//（2）对输入文本进行分页和分段；
//（3）文本行内多个连续空格压缩为一个，多个空行压缩为一个空行；
//（4）任何单词（和单词右边的标点符号）不能跨两行；
//（5）除首行外文本左对齐，每个排版段落首行缩进；
//完成以下任务要求：
//（1）设计文本排版所需数据结构和算法；
//（2）用C语言实现文本排版；
//（3）给出测试代码演示文本排版功能。

#define MAXSIZE 256
char queue[MAXSIZE];
int front = 0;//字符串的头节点
int rear = 0; //字符串的尾节点
bool first = true;
int ye = 0;
int han = 0;//每行计数器
int huan = 0;// /n的计数器
bool huanhang = true;
//为了实现任务4我们完全可以实现写一个函数
//把两个指针倒过去


//切割函数写入函数
int write(FILE* f, int width, int lines) {
	
	huanhang = true;
	int strdu = strlen(queue);//读取字符串长度
	rear = strdu;
	if (first) {
		fwrite("    ", sizeof(char), 4, f);
		han += 4;
		first = false;
	}
	//这个地方好会出现多个空格所以这个地方需要进行检验
	bool konge = true;
	while (front < rear) {
		if (queue[front] == ' ' && konge == true) {
			fputc(queue[front], f);
			han++;
			konge = false;
			if (han >= width)//一行不够时
			{
				han = 0;
				fputc('\n', f);
				ye++;
				if (ye == lines) {
					fputc('\f', f);
					ye = 0;
				}
			}
		}
		if (queue[front] != ' ') {
			konge = true;
			fputc(queue[front], f);//写入字节
			if (queue[front] == '\n')
			{
				han = 0;
				ye++;
			}
			if (ye == lines) {
				fputc('\f', f);
				ye = 0;
			}
			han++;
			if (han >= width)//一行不够时
			{
				han = 0;
				fputc('\n', f);
				ye++;
				if (ye == lines) {
					fputc('\f', f);
					ye = 0;
				}
			}	
		}
		front++;
	}
}


/// <summary>
/// 进行文本文件排版的大函数
/// </summary>
/// <param name="s">读取文件的位置</param>
/// <param name="indent">段落首行缩进字符数</param>
/// <param name="lines">每页行数</param>
/// <param name="width">每行最多字符数</param>
/// <returns></returns>
int typeseting(char* s,int indent,int lines,int width) {
//创建文件指针文件 记得替换成s
FILE* f = fopen("C:/Users/LENOVO/Desktop/wenben.txt", "r");
if (f == NULL) {
	perror("打开 wenben.txt 失败"); // 会打印出具体原因
	return -1; // 退出程序或进行错误处理
}
FILE* f1 = fopen("C:/Users/LENOVO/Desktop/wenben1.txt", "w");
if (f1 == NULL) {
	perror("打开 wenben1.txt 失败");
	fclose(f); // 记得把前面打开的文件关掉
	return -1;
}
//读取文件1和写入文件2 
//读取时 注意文件的单词和他后面的逗号 每行最多字符数和每页行数
int han = 0;//每行计数器
	
while (fgets(queue, sizeof(queue), f) != NULL) {
	front = 0;
	write(f1, width,lines);
}
}

int main(){
	char s[10];
	typeseting(s, 4, 30, 100);
}