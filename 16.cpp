//#pragma warning(disable: 4996)
//#include<iostream>
//#include<atltime.h>
//using namespace std;
//
//class Queue
//{
//private:
//	int* _pque;
//	int _rear;
//	int _front;
//	int _size;
//	void resize();
//public:
//	Queue(int size = 10)
//	{
//		_pque = new int[size];
//		_size = size;
//		_front = _rear = 0;
//	}
//	Queue(const Queue& queue)
//	{
//		_size = queue._size;
//		_front = queue._front;
//		_rear = queue._rear;
//		_pque = new int[_size];
//		for (int i = _front; i < _rear; (i+1) % _size)
//		{
//			_pque[i] = queue._pque[i];
//		}
//	}
//	Queue& operator= (const Queue& queue)
//	{
//		if (this == &queue)
//			return *this;
//		delete[] _pque;
//		_size = queue._size;
//		_front = queue._front;
//		_rear = queue._rear;
//		_pque = new int[_size];
//		for (int i = _front; i < _rear; (i + 1) % _size)
//		{
//			_pque[i] = queue._pque[i];
//		}
//		return *this;
//	}
//	~Queue()
//	{
//		delete[] _pque;
//		_pque = nullptr;
//	}
//	void push(int val)
//	{
//		if (full())
//			resize();
//		_pque[_rear] = val;
//		_rear = (_rear + 1) % _size;
//	}
//	void pop()
//	{
//		if (empty())
//			return;
//		_front = (_front + 1) % _size;
//	}
//	bool full()
//	{
//		return  _front == (_rear + 1) % _size;
//	}
//	bool empty()
//	{
//		return  _front == _rear;
//	}
//	int top() const
//	{
//		return _pque[_front];
//	}
//};
//
//void Queue::resize()
//{
//	int* pTemp = new int[_size * 2];
//	int index = 0;
//	for (int i = _front; i < _rear; (i + 1) % _size)
//	{
//		pTemp[index++] = _pque[i];
//	}
//	delete[] _pque;
//	_size *= 2;
//	_front = 0;
//	_rear = index;
//	_pque = pTemp;
//}
//
//int main()
//{
//
//
//	return 0;
//}