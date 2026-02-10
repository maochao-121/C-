//#pragma warning(disable: 4996)
//#include<iostream>
//#include<atltime.h>
//using namespace std;
//
///*
//指向类成员(成员变量和成员方法)的指针
//*/
//
//
//class Test
//{
//public:
//	void func() { cout << "call Test::func" << endl; }
//	static void static_func() { cout << "Test::static_func" << endl; }
//	int ma;
//	static int mb;
//};
//int Test::mb = 10;
//
//int main()
//{
//	Test t1;
//	Test* t2 = new Test;
//	//指向成员方法指针
//	void (Test::*pfunc) () = &Test::func;//this指针 要有对象
//	(t1.*pfunc)();
//	(t2->*pfunc)();
//
//	//如何定义函数指针指向类的static成员方法呢？
//	void(* pfunc1) () = &Test::static_func;
//	(*pfunc1)();
//
//#if 0	
//	//无法从int Test::* 转换为 int* => *p = 20; 
//	//要有实体则对象,然后赋值改变 这个依赖对象 必须对象开辟空间才有这个ma这个不是全局的只是类的作用域的一个变量
//	int Test::*p = &Test::ma;
//	t1.*p = 20;
//	cout << t1.*p << endl;
//	t2->*p = 30;
//	cout << t2->*p << endl;
//
//	int* p2 = &Test::mb; //mb不依赖对象 static只是落在类的作用域里和全局变量类似
//	*p2 = 120;
//	cout << *p2 << endl;
//#endif
//	delete t2;
//	return 0;
//}