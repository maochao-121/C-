//#include<iostream>
//using namespace std;
//
///*
//===>inline内联函数和普通函数区别？
//inline内联函数:编译过程中，没有函数调用开销，
//在函数的调用点把函数代码展开处理
//inline函数不在生成相应的函数符号。
//
//inline 只是建议编译器内联 是否内联看编译器本身 
//但是不是所有inline都会被编译器处理成内联函数(如 递归)
//
//debug版本，inline不起作用,inline只在release版本起作用
//
//如果函数短时间内大量调用且还是个简单函数 建议设置内联函数
//*/
//
//inline int sum(int x, int y)
//{
//	return x + y;
//}
//
//
//int main()
//{
//	int a = 10;
//	int b = 20;
//	//此处有标准函数调用过程 参与压栈 函数栈帧开辟和回退过程
//	//有函数调用开销
//	//int ret = a + b; 展开之后不用压栈进栈 开辟空间 生成函数符号
//	//
//	int ret = sum(a, b);
//
//
//	return 0;
//}