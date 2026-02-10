//#include<iostream>
//using namespace std;
//
///*
//C++的引用 引用和指针的区别
//1.左值引用和右值引用
//2.引用的实例
//
//int &a = 20;报错const int &a = 20;正确
//
//引用是一种更安全的指针
//1.引用必须要初始化，指针可以不初始化
//2.引用只有一级引用，没有多级引用，指针可以有一级指针，也可以有多级指针
//3.定义一个引用变量和定义一个指针变量汇编指令一模一样，通过引用变量修改所引起
//内存的值，和通过指针解引用修改指针指向的内存的值，其底层指令也是一模一样
//
//右值引用
//1.int&& c = 20; 专门用来引用右值类型，指令上会自动产生临时变量，
//然后直接引用临时变量
//2.右值引用变量本身是个左值，只能用左值引用来引用他。
//3.不能用右值引用变量，来引用一个左值 int&& a = c;
//
//const,一级指针，引用的结合引用
//
//*/
//
//void swap(int& x, int& y)
//{
//	int temp = x;
//	x = y;
//	y = temp;
//}
//
//#if 0
//int main()
//{
//	int a = 10;
//	int& b = a;
//	//int& c = 20; 错误 20没法取地址
//	int* p = &a;
//	*p = 20;
//	cout << a << " " << b << " " << *p << endl;//20 20 20
//	b = 30;
//	cout << a << " " << b << " " << *p << endl;//30 30 30
//	return 0;
//}
//
//
//int main()
//{
//	int array[5] = {};
//	int* p = array;
//	cout << sizeof(array) << endl;//20
//	cout << sizeof(p) << endl;//4
//
//	int a = 10;
//	int* b = &a; //=>int& b = a;
//	//定义一个变量，来引用array数组
//	int (*p)[5] = &array;
//	int(&p)[5] = array;
//
//
//	int c = 10;
//	int& d = c;
//   	//int& e = 20;//报错 20是右值，没内存，没名字
//	//C++11提供右值引用
//	int&& f = 20;//先创建临时变量，然后临时变量丢给寄存器，然后在丢给f
//	const int &g = 20;//与f逻辑一样 但是数字不能更改
//	return 0;
//}
//
//#endif 
//
//int main()
//{
//	//写一段代码，在内存0x0018ff44处写一个4字节的10
//	int *p = (int*)0x0018ff44;
//	
//	return 0;
//}
//
//A.
//int a = 10;
//int* p = &a;
//int*& q = p; <=> int** q = &p; <=> int** <= int** (√)
//B.
//int a = 10;
//int* const p = &a;
//int*& q = p; <=> int** q = &p; <=> int** <= int* const* <=> * <= const*
//C.
//int a = 10;
//const int* p = &a;
//int*& q = p; <=> int** <= const int**
//D.
//int a = 10;
//int* p = &a;
//const int*& q = p; <=> const int** <=  int**
