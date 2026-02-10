//#include<iostream>
//using namespace std;
//
//class SeqStack
//{
//public:
//	SeqStack(int size = 10)//可以带参数，可以多个，函数重载 构造运行完则对象就存在 析构调用完则对象消失
//	{
//		m_popstack = new int[size];
//		m_size = size;
//		m_top = -1;
//	}
//	
//	~SeqStack() //不能带参数 所有析构只能有一个
//	{
//		delete[] m_popstack;
//		m_popstack = nullptr;
//	}
//	
//	void push(int val)
//	{
//		if (full())
//		{
//			resize();
//		}
//		m_popstack[++m_top] = val;
//	}
//	
//	void pop()
//	{
//		if (empty())
//		{
//			return;
//		}
//		m_top--;
//	}
//
//	bool empty()
//	{
//		return m_top == -1;
//	}
//
//	bool full()
//	{
//		return m_top == m_size - 1;
//	}
//
//	int top()
//	{
//		return m_popstack[m_top];
//	}
//
//private:
//	void resize()
//	{
//		int* pTemp = new int[2 * m_size];
//		for (int i = 0; i < m_size; i++)
//		{
//			pTemp[i] = m_popstack[i];
//		}
//		delete m_popstack;
//		m_popstack = pTemp;
//		m_size *= 2;
//	}
//
//	int m_size;
//	int m_top;
//	int* m_popstack;
//};
//
//int main()
//{
//	SeqStack s;
//	//s.Init(5);//初始化
//
//	for (int i = 0; i < 20; i++)
//	{
//		s.push(rand() % 50);
//	}
//
//	while (!s.empty())
//	{
//		cout << s.top() << " ";
//		s.pop();
//	}
//
//	//s.release();//释放堆内存 
//	return 0;
//}
