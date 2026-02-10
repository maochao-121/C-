//#include<iostream>
//#include<atltime.h>
//using namespace std;
//
///*
//this指针-> 类 -> 很多对象 共享一套成员方法
//成员方法都会默认添加一个this指针
//
//构造函数：
//定义对象时，自动调用，可以重载，构造完成，对象产生
//
//析构函数：
//不带参数，不能重载，只有一个析构函数，析构完成，对象就不存在
//
//对象深拷贝和浅拷贝
//
//拷贝构造
//SeqStack(const SeqStack& src); SeqStack s(s1) <=> SeqStack s = s1;
//赋值构造
//SeqStack operator= (const SeqStack& src);SeqStack s; s = s1;
//
//浅拷贝：自定义拷贝构造函数和赋值重载函数
//*/
//
//class SeqStack
//{
//public:
//	SeqStack(int size = 10);
//	SeqStack(const SeqStack& stack);
//	SeqStack operator= (const SeqStack& src);
//	~SeqStack();
//	void push(int val);
//	void pop();
//	int top();
//	bool empty();
//	bool full();
//private:
//	int _size;
//	int _top;
//	int* _stack;
//	void resize();
//};
//
//SeqStack::SeqStack(int size)
//{
//	_stack = new int[size];
//	_top = -1;
//	_size = size;
//}
//
//SeqStack::SeqStack(const SeqStack& seq_stack)
//{
//	if (this == &seq_stack)
//		return;
//	delete[] _stack;
//	_size = seq_stack._size;
//	_top = seq_stack._top;
//	_stack = new int[_size];
//	for (int i = 0; i < seq_stack._top; i++)
//	{
//		_stack[i] = seq_stack._stack[i];
//	}
//}
//
//SeqStack SeqStack::operator=(const SeqStack& src)
//{
//	if (this == &src) //防止 自己给自己赋值 
//		return *this;
//	delete[] _stack;
//	_stack = new int[src._size];
//	for (int i = 0; i < src._size; i++)
//	{
//		_stack[i] = src._stack[i];
//	}
//	_size = src._size;
//	_top = src._top;
//	return *this;
//}
//
//SeqStack::~SeqStack()
//{
//	delete[] _stack;
//	_stack = nullptr;
//}
//
//void SeqStack::push(int val)
//{
//	if (full())
//		resize();
//	_stack[++_top] = val;
//}
//
//void SeqStack::pop()
//{
//	if (empty())
//		return;
//	_top--;
//}
//
//int SeqStack::top()
//{
//	return _stack[_top];
//}
//
//bool SeqStack::empty()
//{
//	return _top == -1;
//}
//
//bool SeqStack::full()
//{
//	return _top == _size - 1;
//}
//
//void SeqStack::resize()
//{
//	int* ptemp = new int[2 * _size];
//	for (int i = 0; i < _size; i++)
//	{
//		ptemp[i] = _stack[i];
//	}
//	delete[] _stack;
//	_size *= 2;
//	_stack = ptemp; 
//}
//
//int main()
//{
//	SeqStack s(5);
//	SeqStack s1(s);//SeqStack s1(s) <=>SeqStack s1 = s
//	srand(GetCurrentTime());
//	for (int i = 0; i < 10; i++)
//	{
//		s.push(rand() % 100);
//	}
//	SeqStack s2;
//	SeqStack s3;
//	s3 = s2 = s;
//	while (!s3.empty())
//	{
//		cout << s3.top() << " ";
//		s3.pop();
//	}
//	return 0;
//}