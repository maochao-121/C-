//#include<iostream>
//using namespace std;
//
///*
//new和delete
//new和malloc区别是什么？
//delete和free区别是什么？
//
//1.malloc和free，C语言函数
//new和delete，是运算符
//
//2.new不仅可以内存开辟还可以做内存初始化
//3.malloc开辟内存失败是通过返回值和nullptr比较，而
//new开辟内存失败，是抛出异常bad_alloc类型异常来判断
//
//new有多少种？
//*/
//
//int main()
//{
//	int* p1 = new int(20);
//	int* p2 = new (nothrow) int(20);//不抛出异常
//	const int* p3 = new const int(40);//在堆上开辟一个常量
//	//定位new
//	int a = 0;
//	int* p5 = new (&a) int(50);
//
//#if 0 
//	int* p = (int*)malloc(sizeof(int));
//	if (p == nullptr)
//	{
//		return -1;
//	}
//	*p = 20;
//	free(p);
//	try
//	{
//		p = new int(20);
//	}
//	catch (const bad_alloc& e)
//	{
//
//	}
//	delete p;
//
//	//开辟数组
//	int* p1 = (int*)malloc(sizeof(int) * 20);
//	if (p1 == nullptr)
//	{
//		return -1;
//	}
//	free(p1);
//	try {
//		p1 = new int[20]();//初始化成0()里面不能加数字
//	}
//	catch (const bad_alloc& e)
//	{
//
//	}
//	delete[] p1;
//
//	return 0;
//#endif
//}

