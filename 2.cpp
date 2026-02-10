//#include<iostream>
//using namespace std;
//
//int sum(int a, int b)
//{
//	int temp = 0;
//	temp = a + b;
//	return temp;
//}
//
///*
//* 问题1：main函数调用完sum，sum执行完之后，怎么知道回到哪个函数中？
//* 问题2：sum函数执行完，回到main之后，怎么知道从哪一行指令继续运行？
//*/
//int main()
//{
//	int a = 10;
//	int b = 20;
//	int ret = sum(a, b);
//	cout << "ret:" << ret << endl;
//	return 0;
//}