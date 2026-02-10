//#include<iostream>
//using namespace std;
///*
//======>形参带默认值的函数
//1.给默认值的时候,从右向左给
//2.调用效率，默认值会更快
//int sum(int a = 20, int b = 10) sum() 
//int sum(int a, int b = 10) sum(20)
//int sum(int a, int b) sum(20,10)
//int sum(int a = 20, int b) 报错
//
//int sum(int a, int b)
//mov eax dword ptr[ebp - 4]
//push eax
//mov ecx dword ptr[ebp - 8]
//push ecx
//call sum
//
//int sum(int a, int b = 10)
//push AH
//mov ecx dword ptr[ebp - 8]
//push ecx
//call sum
//
//int sum(int a = 20, int b = 10) <速度更快>
//push 0AH
//push 14H
//call sum
//3.定义处可以给形参默认值，声明可以给形参默认值
//4.形参给默认值的时候，不管定义处给还是声明出给形参只能出现一次
//int sum(int a , int b = 10);
//int sum(int a = 20, int b = 20); 报错 形参给了两次
//
//int sum(int a , int b = 10);
//int sum(int a = 10, int b = 20)
//{
//	return a + b;
//}
//报错 形参默认值给了两次
//int sum(int a , int b = 10);
//int sum(int a = 20, int b);
//int sum(int a, int b)
//{
//	return a + b;
//}
//能运行
//*/
//
//int sum(int a , int b = 10);
////int sum(int a = 20, int b);
//
//int main()
//{
//	int a = 10;
//	int b = 20;
//	//int ret = sum(a, b);
//	int ret = sum(10,20);
//	cout << "ret = " << ret << endl;
//	
//	return 0;
//}
//
//int sum(int a, int b)
//{
//	return a + b;
//}
