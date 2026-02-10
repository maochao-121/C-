//#pragma warning(disable: 4996)
//#include<iostream>
//#include<atltime.h>
//using namespace std;
//
//#if 0
//class Date
//{
//private:
//	int _year;
//	int _month;
//	int _day;
//public:
//	Date(int y, int m, int d)//自定义一个构造函数 则不会在自动产生一个构造函数
//	{
//		_year = y;
//		_month = m;
//		_day = d;
//	}
//
//	void show()
//	{
//		cout << _year << "/" << _month << "/" << _day;
//	}
//};
//
//class CGood
//{
//private:
//	char _name[20];
//	double _price;
//	int _amount;
//	Date date;
//public:
//	CGood(const char* name,double price,int amount, int y, int m, int d);
//	void show();
//	void setName(const char* name);
//	void setPrice(const double price);
//	void setAmount(const int amount);
//	const char* getName() const;
//	double getPrice() const;
//	int getAmount() const;
//};
//
///*
//初始化列表和函数体内初始化区别:
//初始化列表 _amount(amount) <=> int _amount = amount; 初始化
//函数体: int _amount; _amount = amount; 赋值
//
//会报错，报错就是Date没有类型构造函数
//如果不在初始化列表写这个默认构造类型,则会在初始化列表调用Date()但是由于我们自己写了
//Date(y,m,d)所以这个Date()没了 所以报错
//初始化列表 Date date; date=Date(y, m, d);会报错
//
//成员变量的初始化和他们定义的顺序有关，和构造函数初始化列表中出现的先后顺序无关
//*/
//
//CGood::CGood(const char* name, double price, int amount, int y, int m, int d)
//	:date(Date(y, m, d)), _price(price), _amount(amount)//#1.构造函数的初始化列表先执行
//{
//	//#2.类型构造函数体
//	strcpy(_name, name);
//	//_price = price;
//	//_amount = amount;
//	//date = Date(y, m, d); 会报错，报错就是Date没有类型构造函数 
//							//如果不在初始化列表写这个默认构造类型,则会在初始化列表调用Date()但是由于我们自己写了
//							//Date(y,m,d)所以这个Date()没了 所以报错
//	
//}
//
//void CGood::show()
//{
//	cout << "name:" << _name << endl;
//	cout << "price:" << _price << endl;
//	cout << "amount:" << _amount << endl;
//	date.show();
//}
//
//void CGood::setName(const char* name)
//{
//	strcpy(_name, name);
//}
//
//void CGood::setPrice(const double price)
//{
//	_price = price;
//}
//
//void CGood::setAmount(const int amount)
//{
//	_amount = amount;
//}
//
//const char* CGood::getName() const
//{
//	return _name;
//}
//
//double CGood::getPrice() const
//{
//	return _price;
//}
//
//int CGood::getAmount() const
//{
//	return _amount;
//}
//#endif 
//
//class Test
//{
//private:
//	int ma;
//	int mb;
//public:
//	Test(int a = 10):
//		mb(ma),ma(a)
//	{
//
//	}
//	void show()
//	{
//		cout << "ma:" << ma << ",mb:" << mb << endl;
//	}
//};
//
//
//int main()
//{
//	//CGood good("衣服", 600.01, 100, 2026, 1, 12);
//	//good.show();
//	
//	class Test t; //ma:-858993460, mb : 10
//	t.show();
//
//	return 0;
//}
