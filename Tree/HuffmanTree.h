#define _CRT_SECURE_NO_WARNINGS
typedef struct {
	int weight;//权值
	int parent, lch, rch;
}HTNode, * HuffmanTree;//一个是数组的元素类型，一个是指向数组类型的指针

HuffmanTree creatHaffmanTree(int n);
void print(HuffmanTree HT, int n);
void creatHuffmanCode(HuffmanTree HT, int n, char* code[]);