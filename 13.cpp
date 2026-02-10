//#pragma warning(disable: 4996)
//#include<iostream>
//#include<atltime.h>
//using namespace std;
//
//
//#if 0
///*
//String类型
//
//*/
//
//class String
//{
//public:
//	String(const char* data = nullptr)
//	{
//		if (data != nullptr)
//		{
//			m_data = new char[strlen(data) + 1];
//			strcpy(m_data, data);
//		}
//		else
//		{
//			m_data = new char[1];//不论是不是nullptr 都给一个内存 保证后面输入data至少有一个内存 否则strlen报错
//			*m_data = '\0';
//		}
//	}
//
//	~String()
//	{
//		delete[] m_data;
//		m_data = nullptr;
//	}
//	
//	String(const String& data)
//	{
//		if (this == &data)
//			return;
//		m_data = new char[strlen(data.m_data) + 1];
//		strcpy(m_data, data.m_data);
//	}
//
//	//是为了连续的operator操作 s1=s2=s3
//	String& operator= (const String& data)
//	{
//		if (this == &data)
//			return *this;
//		delete[] m_data;
//		m_data = new char[strlen(data.m_data) + 1];
//		strcpy(m_data, data.m_data);
//		return *this;
//	}
//private:
//	char* m_data;
//};
//#endif
//
///*
//* 循环队列
//*/
//class Queue
//{
//public:
//	Queue(int size = 10);
//	Queue(const Queue& queue);
//	Queue& operator=(const Queue& queue);
//	~Queue();
//	void push(int val);
//	void pop();
//	int top();
//	bool empty();
//	bool full();
//	void show();
//private:
//	int* _queue;
//	int _size;
//	int _front;
//	int _rear;
//	void resize();
//};
//
//Queue::Queue(int size)
//{
//	_size = size;
//	_front = _rear = 0;
//	_queue = new int[size];
//}
//
//Queue::Queue(const Queue& queue)
//{
//	_size = queue._size;
//	_front = queue._front;
//	_rear = queue._rear;
//	_queue = new int[queue._size];
//	for (int i = _front; i != _rear; i = (i + 1) % _size)
//	{
//		_queue[i] = queue._queue[i];
//	}
//}
//
//Queue& Queue::operator=(const Queue& queue)
//{
//	if (this == &queue)
//		return *this;
//	delete[] _queue;
//	_size = queue._size;
//	_front = queue._front;
//	_rear = queue._rear;
//	_queue = new int[queue._size];
//	for (int i = _front; i != _rear; i = (i + 1) % _size)
//	{
//		_queue[i] = queue._queue[i];
//	}
//}
//
//void Queue::push(int val)
//{
//	if (full())
//		resize();
//	_queue[_rear] = val;
//	_rear = (_rear + 1) % _size;
//}
//
//void Queue::pop()
//{
//	if (empty())
//		return;
//	_front = (_front + 1) % _size;
//}
//
//int Queue::top()
//{
//	return _queue[_front];
//}
//
//bool Queue::empty()
//{
//	return _front == _rear;
//}
//
//bool Queue::full()
//{
//	return _front == (_rear+1)%_size;
//}
//
//void Queue::show()
//{
//	for (int i = _front; i != _rear; i = (i + 1) % _size)
//	{
//		cout << top() << " ";
//		pop();
//	}
//}
//
//void Queue::resize()
//{
//	int* ptemp = new int[2 * _size];
//	int index = 0;
//	for (int i = _front; i != _rear; i = (i + 1) % _size)
//	{
//		ptemp[index] = _queue[i];
//		index++;
//	}
//	delete[] _queue;
//	_size *= 2;
//	_front = 0;
//	_rear = index;
//	_queue = ptemp;
//}
//
//
//Queue::~Queue()
//{
//	delete[] _queue;
//	_queue = nullptr;
//}
//
//int main()
//{
//	//String s;
//	//String s1("hello");
//	//String s2(s1);
//	//s = s2;//s.operator=(s2);
//	srand(GetCurrentTime());
//	Queue que1(5);
//	for (int i = 0; i < 10; i++)
//	{
//		que1.push(rand() % 100);
//	}
//	Queue que = que1;
//	//que = que1;
//	que.show();
//	return 0;
//}
//
//
