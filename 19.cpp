//#pragma warning(disable: 4996)
//#include<iostream>
//#include<atltime.h>
//using namespace std;
//
///*函数模版
//函数模板 <=不进行编译，因为类型不知道
//template<typename T>
//bool compare(T a, T b)
//{
//	cout << "template compare" << endl;
//	return a > b;
//}
//
//模板实例化 <= 函数调用点进行实例化 
//compare<int>(10, 20);
//
//模板函数 <= 才是被编译器所编译的
//bool compare<int>(int a,int b)
//{
//	cout << "template compare" << endl;
//	return a > b;
//}
//
//模板类型参数
//模板非类型参数
//
//模板的实参推演 => 可以根据用户传入的实参类型，来推导出模板类型参数具体类型
//
//模板的特例化(专用化) 特殊(不是编译器提供的，而是用户自己提供的)实例化
//bool compare<const char*>(const char* a, const char* b)
//{
//	cout << "template const char* compare" << endl;
//	return strcmp(a,b) > 0;
//}
//
//函数模板、模板的特例化、非模板函数的重载关系
//
//模板代码是不能再一个cpp文件中定义，在另一个文件中使用
//模板代码调用之前，一定要看到模板定义地方，这样的话，模板才能正常实例化
//产生能够被编译器编译的代码
//
//一般模板代码都是放在头文件中如 20.h
//*/
//
//template<typename T>
//bool compare(T a, T b)
//{
//	cout << "template compare" << endl;
//	return a > b;
//}
//
///*模板函数
//* compare<int>(10, 20);经过编译之后，原模板变成
//* bool compare<int>(int a,int b)
//{
//	cout << "template compare" << endl;
//	return a > b;
//}
//
//compare<double>(10.0, 20.0);
//bool compare<double>(double a,double b)
//{
//}
//
//compare("aaa", "bbb");比较的是地址大小
//template<> 必须有
//bool compare<const char*>(const char*  a,const char*  b)
//{
//	cout << "template compare" << endl;
//	return a > b;
//}
//*/
//
///*
//compare(10, 20); => 推导出compare<int>(int,int)
//compare(10.1, 20.2);
//compare(10, 20.2);报错 类型不一样
//也能调用出来
//函数模板实参推演
//template<typename T, typename E>
//compare(10, 20.2);也能推导出
//*/
//
//template<>
//bool compare<const char*>(const char* a, const char* b)
//{
//	cout << "template const char* compare" << endl;
//	return strcmp(a,b) > 0;
//}
//
////有这个普通函数 compare("aaa", "bbb");就会直接调用compare函数不会进行模板特定化
////编译器选择最简单的来跑 compare<const char*>("aaa", "bbb");就会跑特例化
//bool compare(const char* a, const char* b)
//{
//	cout << "normal compare" << endl;
//	return strcmp(a, b) > 0;
//}
//
//int main()
//{
//	//函数调用点，编译器用用户指定类型，从原模板实例化一份函数代码出来
//
//	compare<int>(10, 20);
//	compare<double>(10.0, 20.0);
//	compare(10, 20);//在这里就不会再实例化出一份函数符号，否则重定义 
//	compare(10.1, 20.2);
//	//对于某些类型来说，依赖编译器默认实例化模板代码，代码处理逻辑错误 则用模板特殊实例化
//	//编译器有限把compare处理成函数名,没有的话，才去找compare模板
//	compare("aaa", "bbb");
//	compare<const char*>("aaa", "bbb");
//	return 0;
//}