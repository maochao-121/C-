////#include "20.h"//放置头文件可以
//#pragma warning(disable: 4996)
//#include<iostream>
//#include<atltime.h>
//using namespace std;
//
////模板声明
//template<typename T>
//bool compare(T a, T b); // compare<const char*> *UND*
//bool compare(const char* a, const char* b);
///*
//* 1.在两个文件中会报错 bool __cdecl compare<double>(double,double)
//* 2.当只有bool compare(T a, T b);时	
//   compare("aaa", "bbb");compare<const char*>("aaa", "bbb");
//   结果一样调用的都是bool compare<const char*>(const char* a, const char* b)
//   再声明bool compare(const char* a, const char* b);结果不一样
//   3.为什么const char*正确 因为在20.cpp文件中compare<const char*>("aaa", "bbb");
//   生成compare<const char*> *UND*的函数符号 在test19中可以找到则可以编译成功
//   但是compare<int>(10, 20);生成compare<int> *UND*在test19找不到 
//   因为template<typename T> bool compare(T a, T b);不会编译只有在类型实例化才会编译
//*/
//
//#if 0
//int main()
//{
//	//"bool __cdecl compare<double>(double,double)
//	//bool __cdecl compare<int>(int,int)
//	//compare<int>(10, 20);
//	//compare<double>(10.0, 20.0);
//	//compare(10, 20);
//	//compare(10.1, 20.2);
//	compare("aaa", "bbb");
//	compare<const char*>("aaa", "bbb");
//	return 0;
//}
//#endif