#pragma warning(disable: 4996)
#include<iostream>
#include<atltime.h>
using namespace std;
//
//template<typename T>
//class SeqStack
//{
//public:
//	SeqStack(int size = 10):_stack(new T[size]),_top(-1),_size(size){}
//	SeqStack(const SeqStack& stack):
//		_stack(new T[stack._size]), 
//		_top(stack._top), 
//		_size(stack._size) 
//	{
//		for (int i = 0; i < stack._top; i++)
//		{
//			_stack[i] = stack._stack[i];
//		}
//	};
//	SeqStack& operator=(const SeqStack& stack)
//	{
//		if (this == &stack)
//			return *this;
//		delete[] _stack;
//		_stack = new T[stack._size];
//		for (int i = 0; i < stack._top; i++)
//		{
//			_stack[i] = stack._stack[i];
//		}
//		_top = stack._top;
//		_size = stack._size;
//		return *this;
//	}
//	void push(const T& val)
//	{
//		if (full())
//			resize();
//		_stack[++_top] = val;
//	}
//	void pop()
//	{
//		if (empty())
//			return;
//		_top--;
//	}
//	T top() const
//	{
//		return _stack[_top];
//	}
//	bool empty() const
//	{
//		return _top == -1;
//	}
//	bool full() const
//	{
//		return _top == _size - 1;
//	}
//	~SeqStack()
//	{
//		delete[] _stack;
//		_stack = nullptr;
//	}
//private:
//	T* _stack;
//	int _top;
//	int _size;
//	void resize();
//};
//
//template<typename T>
//void SeqStack<T>::resize()
//{
//	T* temp = new T[2 * _size];
//	for (int i = 0; i < _size; i++)
//	{
//		temp[i] = _stack[i];
//	}
//	delete[] _stack;
//	_stack = temp;
//	_size *= 2;
//}
//
//int main()
//{
//
//	srand(GetCurrentTime());
//	//SeqStack<double> ¿‡√˚
//	SeqStack<double> s1(5);
//	SeqStack<double> s;
//	s = s1;
//	for (int i = 0; i < 10; i++)
//	{
//		s.push(rand() % 100 + 0.12);
//	}
//
//	while (!s.empty())
//	{
//		cout << s.top() << " ";
//		s.pop();
//	}
//	cout << endl;
//	return 0;
//	return 0;
//}


