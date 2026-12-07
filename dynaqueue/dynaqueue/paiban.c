#include"dynaqueue.h"

#define INDENT 4    //每段首行缩进字符数
#define PAGELINES 5   //每页行数（页长）
#define PAGEWORDS 30   //每行最多字符数（页宽）

int Now_page_wid = 0;    //当前行已经写了多少个字符
int Now_page_lines = 0;  //当前页已经写了多少行
int Now_page = 1;        //当前页码
bool DuanShou = true;    //下一次写的是不是段首（要缩进）
bool DuanFirst = true;   //是否还没写过正文（文件开头的空行不算分段）
bool DuanKong = false;   //读到了空行，段之间的空行还没写

//判断是否是单词之间的分隔符
bool IsWordInterval(int s) {
	return s == ' ' || s == '\t' || s == '\r' || s == '\n';
}

//读取一个词条：1 读到单词，2 读到空行，0 文件结束
int ReadWord(FILE* fr, pdynaword p) {
	int c;
	deword(p);
	for (;;) {
		c = fgetc(fr);
		if (c == EOF)return 0;
		if (c == ' ' || c == '\t' || c == '\r')continue;  //连续空格压缩成一个
		if (c == '\n') {
			//往后看：还跟着换行（中间可以夹空格）就说明有空行，多个空行只算一个
			int kong = 0;
			while ((c = fgetc(fr)) == '\n' || c == ' ' || c == '\t' || c == '\r')
				if (c == '\n')kong++;
			if (c != EOF)ungetc(c, fr);
			if (kong > 0) {
				p->wordtype = PARAGRAPH;
				return 2;
			}
			continue;   //只有一个换行：当成词间分隔，重新排版
		}
		//一个单词：一直读到空白为止，标点跟着单词一起读进数组，不会被拆到两行
		p->wordtype = WORD;
		Enbyte(p, (char)c);
		while ((c = fgetc(fr)) != EOF && !IsWordInterval(c))
			Enbyte(p, (char)c);
		if (c != EOF)ungetc(c, fr);
		return 1;
	}
}

//把一个单词写进输出文件：折行、段首缩进、分页都在这里判断
void WriteWord(FILE* fw, pdynaword p, int indent, int page_lines, int page_wid) {
	int i;
	//本行放不下“空格 + 这个单词”：整个单词换到下一行
	if (Now_page_wid > 0 && Now_page_wid + 1 + p->len > page_wid) {
		fputc('\n', fw);
		Now_page_wid = 0;
		Now_page_lines++;
	}
	if (Now_page_wid == 0) {
		//本页写满了：换页
		if (Now_page_lines >= page_lines) {
			fprintf(fw, "====================\n");
			Now_page_lines = 0;
		}
		//段首缩进
		if (DuanShou) {
			for (i = 0; i < indent; i++)fputc(' ', fw);
			Now_page_wid = indent;
			DuanShou = false;
		}
		fputs(p->strs, fw);
		Now_page_wid += p->len;
	}
	else {
		fputc(' ', fw);          //词之间只留一个空格
		fputs(p->strs, fw);
		Now_page_wid += p->len + 1;
	}
}

//写段之间的间隔：先结束当前行，再空一行；正好写满一页就直接换页，不再空行
void WriteKong(FILE* fw, int page_lines) {
	if (Now_page_wid > 0) {          //先把当前行结束掉
		fputc('\n', fw);
		Now_page_wid = 0;
		Now_page_lines++;
	}
	if (Now_page_lines >= page_lines) {
		fprintf(fw, "=====================\n");
		Now_page_lines = 0;
	}
	else {
		fputc('\n', fw);             //段之间只留一个空行
		Now_page_lines++;
	}
	DuanShou = true;                 //下一段首行要缩进
}

//排版：读 fr，写到 fw
void Theend(FILE* fr, FILE* fw, int indent, int page_lines, int page_wid) {
	pdynaword p = initdynaword();
	int t;
	while ((t = ReadWord(fr, p)) != 0) {
		if (t == 1) {
			if (DuanKong) {              //上一段结束了：先补上段间隔
				WriteKong(fw, page_lines);
				DuanKong = false;
			}
			WriteWord(fw, p, indent, page_lines, page_wid);
			DuanFirst = false;
		}
		else {
			if (DuanFirst)continue;      //文件开头的空行：丢掉
			DuanKong = true;             //等下段第一个词来再写空行，文末的空行就不会多出来
		}
	}
	if (Now_page_wid > 0)fputc('\n', fw);    //最后一行收尾
	freedynaword(p);
}
int main() {
	FILE* fr = fopen("input.txt", "r"); //读文件
	FILE* fw = fopen("output.txt", "w");//写文件
	if (fr == NULL || fw == NULL) {
		printf("打开文件失败\n");
		return 1;
	}
	Theend(fr, fw, 4, 30, 80);
	fclose(fr);
	fclose(fw);
	return 0;
}
