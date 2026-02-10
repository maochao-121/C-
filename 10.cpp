//#pragma warning(disable: 4996)
//#include<iostream>
//using namespace std;
//
///*
//C++ oop面向对象 OOP编程 this指针
//C：各种各样函数定义 Struct
//C++:类 =>实体的抽象类型
//实体（属性、行为） -> ADT (Abstract data type)
//							
// |			实例化			|
//对象			<-	类（属性-> 成员变量 行为-> 成员方法）
//
//OOP语言四大特征是什么？
//抽象 封装 继承 多态
//
//访问限定符public、private、protected
//
//类体内实现的方法，自动处理成内联
//
//怎么计算对象成员内存大小？
//对象内存大小只和成员变量有关，和成员函数没关系。
//
//CGoods可以定义无数个对象，每个对象都有自己成员变量，但是他们共享一套成员方法。
//
//类成员方法一经编译，所有方法参数都会加一个this指针，接收调用该方法对象地址
//*/
//
//const int NAME_LEN = 20;
//
//class CGoods
//{
//public://给外部提供公有方法来访问私有属性
//	void Init(const char* name,const double price,const int amount);
//	void show();
//	void setName(const char* name);
//	void setPrice(const double& price);
//	void setAmount(const int& amount);
//	const char* getName() const;
//	double getPrice() const;
//	int getAmount() const;
//private://属性一般是私有的
//	char m_name[NAME_LEN];
//	double m_price;
//	int m_amount;
//};
//
//void CGoods::Init(const char* name, const double price, const int amount)
//{
//	strcpy(m_name, name);
//	m_price = price;
//	m_amount = amount;
//}
//
//void CGoods::show()
//{
//	cout << "name:" << m_name << endl;
//	cout << "price:" << m_price << endl;
//	cout << "amount:" << m_amount << endl;
//}
//
//void CGoods::setName(const char* name)
//{
//	strcpy(m_name, name);
//}
//
//void CGoods::setPrice(const double& price)
//{
//	m_price = price;
//}
//
//void CGoods::setAmount(const int& amount)
//{
//	m_amount = amount;
//}
//const char* CGoods::getName() const
//{
//	return m_name;
//}
//
//double CGoods::getPrice() const
//{
//	return m_price;
//}
//
//int CGoods::getAmount() const
//{
//	return m_amount;
//}
//
//int main()
//{
//	CGoods good;
//	//本质 Init(&good,"面包", 10.0, 200);
//	good.Init("面包", 10.0, 200);
//	good.show();
//	good.setPrice(20.5);
//	good.setAmount(100);
//	good.show();
//	CGoods good2;
//	good2.Init("空调", 1500.0, 40);
//	good2.show();
//	return 0;
//}