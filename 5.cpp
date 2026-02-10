//#include<iostream>
//using namespace std;
//
///*
//函数重载
//1.C++为什么支持重载，C语言不支持重载？
//C++代码产生符号的时候，是函数名+参数列表组成的。
//C代码产生符号的时候，只和函数名有关。
//
//2.函数重载需要注意什么？
//3.c++和c语言之间如何相互调用？
//
//什么是函数重载？
//1.一组函数，函数名相同，参数列表个数或者类型不同，那么这一组函数
//就称作函数重载。
//2.一组函数要称得上重载，一定先是处于一个定义域中。
//3.const 或者 volatile的时候是怎么影响形参类型
//4.一组函数，函数名相同，参数列表也相同，仅仅返回值不同？不是重载
//
//什么是多态？
//静态(编译时期)的多态：函数重载
//动态(运行时期)的多态:
//
//什么是函数重载？
//1.相同作用域下 2.函数名相同 参数列表个数或者类型不同
//
//C调用C++ c++代码中
//extern "C"{
//int sum(int a, int b)
//{
//	return a + b;
//}然后再C文件中int sum(int a, int b);直接调用
//C++ 调用C代码 在c++代码中引入extern "C"{int sum(int a, int b);}
//
//#ifdef __cplusplus //__cplusplusC++专有 C++转C C就不变
//extern "C" {
//#endif
//	int sum(int a, int b)
//	{
//		return a + b;
//	}
//
//#ifdef __cplusplus
//}
//#endif
//*/
//extern "C"
//{
//	int sum(int a, int b)
//	{
//		return a + b;
//	}
//}
//
//#ifdef __cplusplus //__cplusplusC++专有 C++转C C就不变
//extern "C" {
//#endif
//	int sum(int a, int b)
//	{
//		return a + b;
//	}
//
//#ifdef __cplusplus
//}
//#endif
//
//#if 0 
//extern "C"
//{
//	int sum(int a, int b);
//}
//
//void func(int* a) {} //func_int -> func_int* 
//void func(const int* a) {} //会报错 func_int ->func_const int* const有指针有效不然就是一种
//
//bool compare(int a,int b) //compare_int_int
//{
//	cout << "compare_int_int" << endl;
//	return a > b;
//}
//
//bool compare(double a, double b) //compare_double_double
//{
//	cout << "compare_double_double" << endl;
//	return a > b;
//}
//
//bool compare(const char* a, const char* b)//compare_const char*_const char*
//{
//	cout << "compare_const char*_const char*" << endl;
//	return strcmp(a,b);
//}
//
//int main()
//{
//	//bool compare(int a , int b); //有个声明则都调用这个函数  声明则作用域都是这个
//	compare(10, 20);
//	compare(10.0, 20.0);
//	compare("aaa", "bbb");
//	int ret = sum(10, 20); //没加extern "C"{}会报错因为 
//						   //c++里编译时生成函数符号是sum_int_int,但是C生成的是sum所以c++编译时找不到
//						   //因此需要告诉编译器生成的是C语言生成的，根据C语言生成规则去找
//	cout << ret << endl;
//	return 0;
//}
//#endif  