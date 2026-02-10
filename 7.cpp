//#include<iostream>
//using namespace std;
//
///*
//const和一级指针的结合
//const和二级（多级）指针的结合
//
//const修饰的量 叫常量
//
//
//const修饰的量出现的错误是：
//1.常量不能再作为左值 《= const编译的时候是直接替换，替换成常量那个数
//2.不能将常量地址泄露给一个普通指针或者普通到的引用变量《= 泄露之后可以间接修改常量的值
//const int a = 10;  
//int* p = &a;报错(地质不能泄露给普通指针)
//a = 50;报错(不能做左值)
//
//const和一级指针结合
//C++：const 修饰的是离他最近的类型
//const int *p;修饰的是int *p赋值 *p = 20(报错)
//int const* p; = const int*
//int* const p;修饰 int* p不能被赋值*p = 20不会报错
//const int* const p;=>p和*p都不能赋值 第一个const修饰int 第二个修饰int*
//
//总结const和指针类型转换公式：
//int * <= const int* 错误  const int* 转换成 int* 改变直接可以赋值
//const int * <= int* 是可以的
//
//const int** <= int** 错误
//int** <= const int** 错误
//
//int** <= int* const* 错误
//int* const* <= int** <=> const* <= * 可以的
//
//const右边没有指针*的话，const是不参与类型的
//*/
//
//int main04()
//{
//	int* q1 = nullptr;
//	int* const q2 = nullptr;
//	cout << typeid(q1).name() <<endl; //int*
//	cout << typeid(q2).name() << endl;//int*
//	//const右边没有指针*的话，const是不参与类型的
//	int a = 10;
//	int* p1 = &a;
//	const int* p2 = p1;// int* => const int*  *p2不能变（√）
//	int* const p3 = p1;// int* => int*  p3不能变（√）
//	int* p4 = p3; //int* => int*
//
//
//	return 0;
//}
//
//
//int main()
//{
//	int a = 10;
//	const int* p = &a;
//	const int** q = &p;//const int** <= int**报错为什么？
//	//const 修饰 **q 则**q不能被改变 但是p指针指向a,可以通过p修改a值
//	int b = 10;
//	int* p1 = &b;
//	int* const* q1 = &p1;
//	return 0;
//}
//
////A.
////int a = 10;  
////const int* p = &a; const int* <= int*
////int* q = p;        int*<= const int* （×）
////
////B.
////int a = 10;
////int* const p = &a; int* const = int* <= int*
////int* q = p;        int* <= int*
////
////C.
////int a = 10;
////int* const p = &a;  int* const = int* <= int*
////int* const q = p;
////
////D.
////int a = 10;         
////int* const p = &a;  int* const = int* <= int*
////const int* q = p;   const int* <= int*
////
//////二级指针
////A.
////int a = 10;
////int* p = &a; 
////const int** q = &p;  const int** <= int** （×）
////
////B.
////int a = 10;
////int* p = &a;
////int* const* q = &p;  int* const* <= int** <=> const* <= *
////
////C.
////int a = 10;
////int* p = &a;
////int** const q = &p;  int** const = int** <= int** 
////
////D.
////int a = 10;
////int* const p = &a; 
////int** q = &p;  int** <= int* const* <=>* <= const* (×)
////
////E.
////int a = 10;
////const int* p = &a;
////int* const* q = &p; int* const* <= const int** <=> int* const* <= const int*(int*) <=> int* <= const int* (×)
