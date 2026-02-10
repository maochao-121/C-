//#pragma warning(disable: 4996)
//#include<iostream>
//#include<atltime.h>
//using namespace std;
//
///*
//类的各种成员  -  成员方法/变量
//普通的成员方法
//1.属于类的作用域
//2.调用该方法时，需要依赖一个对象
//3.可以任意访问对象的私有成员变量
//
//普通方法和静态方法区别？
//普通成员方法有this指针，this指针是类的对象地址，把对象地址传到函数，通过对象去调用该函数
//静态成员方法没有this指针，不需要接收一个对象地址，通过类的作用域去调用
//常对象是无法调用普通成员 const CGodds* =>CGodds*是报错的
//
//static静态成员方法
//1.属于类的作用域
//2.用类名作用域来调用 CGoods::showCGoodsCount();
//3.可以访问对象私有成员，但是仅限于不依赖对象的成员（
//只能调用其他的static静态成员CGoods::showCGoodsCount()中调用_count）
//
//常成员方法 void show() const
//只要是只读操作的成员方法，一律实现成const常成员方法
//1.属于类的作用域
//2.调用依赖一个对象，普通对象或者常对象都可以
//3.可以任意范文对象私有成员，但是不能更改，只能读不能写
//*/
//
//class CDate {
//private:
//	int _year;
//	int _month;
//	int _day;
//public:
//	CDate(int y, int m, int d):
//		_year(y), _month(m), _day(d)
//	{
//
//	}
//
//	void show() const
//	{
//		cout << _year << "/" << _month << "/" << _day;
//	}
//};
//
//class CGoods
//{
//private:
//	int _mount;
//	double _price;
//	char _name[20];
//	CDate _date;
//	static int _count;//类公有的 用来记录商品对象总数量 
//public:
//	CGoods(const char* name,int mount, double price, int y, int m, int d)
//		: _mount(mount), _price(price),_date(y,m,d)
//	{
//		strcpy(_name,name);
//		_count++;//记录所有的新对象的数量
//	}
//	void show()
//	{
//		cout << "name:" << _name << " ";
//		cout << "price:" << _price << " ";
//		cout << "mount:" << _mount << " ";
//		_date.show();
//		cout << endl;
//	}
//
//	void show() const//有this指针 
//	{
//		cout << "name:" << _name << " ";
//		cout << "price:" << _price <<" ";
//		cout << "mount:" << _mount << " ";
//		_date.show();//这里也必须const
//		cout << endl;
//	}
//	//不用static的话就是 good4.showCGoodsCount() 不符合逻辑
//	//像是商品4信息  但是逻辑是整个类的种类信息 CGoods::showCGoodsCount();
//	static void showCGoodsCount()//没有this指针
//	{
//		cout << "所有商品种类数量是:" << _count << endl;
//		//cout << "name:" << _name << " ";//直接报错因为_name没有this指针
//	}
//};
//
//int CGoods::_count = 0;//静态成员变量一定要在类外进行定义并初始化
//
//int main()
//{
//	CGoods good1("商品1",100,35.0,2026,1,23);
//	good1.show();
//	CGoods good2("商品2", 100, 35.0, 2026, 1, 23);
//	good2.show();
//	CGoods good3("商品3", 100, 35.0, 2026, 1, 23);
//	good3.show();
//	CGoods good4("商品4", 100, 35.0, 2026, 1, 23);
//	good4.show();
//
//	CGoods::showCGoodsCount();
//
//
//	const CGoods good5("非卖品商品", 100, 35.0, 2026, 1, 23);
//	//报错 CGoods::show() <= const CGoods::show() <=>  CGoods*this <= const CGoods* 所以报错
//	//void show() const
//	good5.show();
//	return 0;
//}