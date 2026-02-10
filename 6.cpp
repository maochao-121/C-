//#include<iostream>
//using namespace std;
//
///*
//const 指针     引用   在函数当中的引用
//const怎么理解？ 
//const修饰变量不能作为左值！！！初始化完成后，值不能被修改。
//1.C中const不叫常量叫做常变量，可以不初始化。const int a = 20;int array[a] = {};报错
//C++中const是常量必须初始化。const int；c++报错,c不报错
//const的编译方式不同，C中const就是当做一个变量来编译生成指令。
//c++中，所有const常量名字的地方，都被常量初始化替换了。	
//const int a = 10;
//int arrray[a] = {};
//==> int array[10] = {};将10替换了a
//
//int b = 20;
//const int a = b;
//int arrray[a] = {}; 报错 
//int arrray[b] 替换 这里是b是变量所以报错
//C和C++中const的区别？
//*/
//
//int main()
//{
//	const int a = 20;
//	int* p = (int*)&a; //*p 改了a里值
//	*p = 30;
//	printf("%d %d %d \n", a, *p, *(&a));//*(&a) 编译器会优化 直接替换 20
//
//	//直接替换 
//	// 20 30 20 C++
//	//printf("%d %d %d \n", 20, *p, 20);
//	// 30 30 30 C中就是单纯变量
//	//int b = 20; const int a = b;最后打印结果和C语言一致 30 30 30
//	return 0;
//}