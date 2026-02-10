#pragma warning(disable: 4996)
#include<iostream>
#include<atltime.h>
#include<string>
using namespace std;

/*
* 类模板
*/
#if 0
template<typename T,int SIZE>
void sort(int *array)
{
	for (int i = 0; i < SIZE - 1; i++)
	{
		for (int j = i + 1; j < SIZE; j++)
		{
			if (array[i] > array[j])
			{
				T temp = array[i];
				array[i] = array[j];
				array[j] = temp;
			}
		}
	}
}

int main()
{
	int arr[] = { 12,5,7,89,32,21,35 };
	const int size = sizeof(arr) / sizeof(arr[0]);
	sort<int,size>(arr);
	for(int val : arr)
	{
		cout << val << " ";
	}
	cout << endl;
	return 0;
}
#endif


#if 0
/*
* 类外实现模板必须要加template<typename T>
* 参数模板不管函数还是类都是从左"{"到右"}"这个范围 
*/
template<typename T>
class SeqStack //模板名称
{
private:
	T* _stack;
	int _size;
	int _top;
	void resize();
public:
	//构造函数和析构函数不用加<T>,其他出现模板地方都要加上类型参数列表
	SeqStack(int size = 10);
	SeqStack(const SeqStack<T>& stack)
	{
		_size = stack._size;
		_top = stack._top;
		_stack = new T[_size];
		for (int i = 0; i < _top; i++)
		{
			_stack[i] = stack._stack[i];
		}
	}

	SeqStack<T>& operator=(const SeqStack<T>& stack)
	{
		if (this == &stack)
			return *this;
		delete[] _stack;
		_size = stack._size;
		_top = stack._top;
		_stack = new T[_size];
		for (int i = 0; i < _top; i++)
		{
			_stack[i] = stack._stack[i];
		}
		return *this;
	}
	~SeqStack();
	T Top() const
	{
		return _stack[_top];
	}
	void push(const T& val)
	{
		if (full())
			resize();
		_stack[++_top] = val;
	}
	void pop()
	{
		if (empty())
			return;
		_top--;
	}
	bool full() const
	{
		return _top == _size - 1;
	}
	bool empty() const
	{
		return _top == - 1;
	}
};

template<typename T>
SeqStack<T>::SeqStack(int size):
	_size(size),_top(-1),_stack(new T[size])
{
}

template<typename T>
void SeqStack<T>::resize()
{
	T* temp = new T[2 * _size];
	for (int i = 0; i < _size; i++)
	{
		temp[i] = _stack[i];
	}
	delete[] _stack;
	_stack = temp;
	_size *= 2;
}

template<typename T>
SeqStack<T>::~SeqStack()
{
	delete[] _stack;
	_stack = nullptr;
}

int main()
{
	srand(GetCurrentTime());
	//SeqStack<double> 类名
	SeqStack<double> s(5);
	for (int i = 0; i < 10; i++)
	{
		s.push(rand()%100 + 0.12);
	}

	while (!s.empty())
	{
		cout << s.Top() << " ";
		s.pop();
	}
	cout << endl;
	return 0;
}
#endif

#if 0
/*
类模板 => 实现 C++STL一个顺序容器 vecotr向量容器

容器空间配置器allocator 做四件事 内存开辟 内存释放 对象构造 对象析构
*/

template<typename T>
struct Allocator
{
public:
	T* allocate(int size) //只负责内存开辟
	{
		return (T*)malloc(sizeof(T) * size);
	}

	void deallocate(void* p) //只负责内存释放
	{
		free(p);
	}

	void construct(T* p, const T& val)
	{
		new (p) T(val);//定位new
	}

	void destory(T* p) //析构对象
	{
		p->~T();
	}
};

//
template<typename T,typename Alloc = Allocator<T>>
class Vector
{
private:
	T* _first;//起始位置
	T* _end; //后继位置
	T* _last;//有效元素后继位置
	Alloc _allocator;
	void resize();
public:
	//需要把内存开辟和对象构造分开处理
	Vector(int size = 10,const Alloc &allocat = Alloc()):
		_end(_first + size),_last(_first)
	{
		//_first(new T[size])
		_first = _allocator.allocate(size);
		_end = _first + size;
		_last = _first;
	}
	Vector(const Vector<T>& vec):
		_end(vec._end),_last(vec._last)
	{
		int size = vec._end - vec._first;
		//_first = new T[size];
		_first = _allocator.allocate(size);
		for (int i = 0; i < vec._last - vec._first;i++)
		{
			//_first[i] = vec._first[i];
			_allocator.construct(_first + i, vec._first[i]);
		}
		_end = vec._end;
		_last = vec._last;
	}
	Vector<T>& operator=(const Vector<T>& vec)
	{
		if (this == &vec)
			return *this;
		//delete[] _first;
		for (T* p = _first; p != _last; p++)
		{
			_allocator.destory(p);
		}
		_allocator.deallocate(_first);
		int size = vec._end - vec._first;
		
		//_first = new T[size];
		_first = _allocator.allocate(size);
		for (int i = 0; i < vec._last - vec._first; i++)
		{
			//_first[i] = vec._first[i];
			_allocator.construct(_first + i, vec._first[i]);
		}
		_end = vec._end;
		_last = vec._last;
		return *this;
	}
	
	void push_back(T& val)
	{
		if (full())
			resize();
		//*_last = val;
		_allocator.construct(_last, val);
		_last++;
	}

	void pop_back()
	{
		if (empty())
			return;
		//_last--;
		--_last;
		_allocator.destory(_last);
	}

	bool full() const
	{
		return _last == _end;
	}

	bool empty() const
	{
		return _last == _first;
	}
	
	T back() const
	{
		return *(_last - 1);
	}

	int size() const
	{
		return _last - _first;
	}
	
	//析构容器有效元素，然后释放first指针指向内存
	~Vector()
	{
		//delete[] _first;
		for (T* p = _first; p != _last; p++)
		{
			_allocator.destory(p);
		}
		_allocator.deallocate(_first);
		_first = _end = _last = nullptr;
	}
};

template<typename T, typename Alloc>
void Vector<T, Alloc>::resize()
{
	int size = _end - _first;
	//T* temp = new T[2*size];
	T* temp = _allocator.allocate(2 * size);
	for (int i = 0; i < size; i++)
	{
		//temp[i] = _first[i];
		_allocator.construct(temp + i, _first[i]);
	}
	//delete[] _first;
	for (T* p = _first; p != _last; p++)
	{
		_allocator.destory(p);
	}
	_allocator.deallocate(_first);
	_first = temp;
	_end = _first + 2 * size;
	_last = _first + size;
}

class Test {
public:
	Test() { cout << "Test()" << endl; }
	Test(const Test&) { cout << "const Test()" << endl; }
	~Test() { cout << "~Test()" << endl; }
};


int main()
{
	//srand(GetCurrentTime());
	//Vector<int> vec;
	//for (int i = 0; i < 20; i++)
	//{
	//	vec.push_back(rand() % 100);
	//}
	//
	//while (!vec.empty())
	//{
	//	cout << vec.back() << " ";
	//	vec.pop_back();
	//}
	//cout << endl;
	Test t1, t2, t3;
	cout << "-------------------------------" << endl;
	Vector<Test> vec;//会构造10个Test 析构10个 不合理 这里理论上是空容器不应该包含对象
	vec.push_back(t1);//逻辑不正确 这是已经开辟10个空间 t1,t2,t3替换Test()
	vec.push_back(t2);
	vec.push_back(t3);
	cout << "-------------------------------" << endl;
	vec.pop_back();//只需要析构对象，要把对象析构和内存分开 
	cout << "-------------------------------" << endl;
	return 0;
}
#endif

#if 0
/*
C++运算符重载：是对象的运算表现得和编译器内置类型一样

*/

class Complex
{
public:
	Complex(int r = 0, int i = 0) :
		_real(r), _image(i)
	{

	}
	//指导编译器怎么做complex对象加操作
	Complex operator+(const Complex& com)
	{
		return Complex(_real+com._real, _image+ com._image);
	}

	void show() const
	{
		cout << "real:" << _real << ",image" << _image << endl;
	}

	//++ 单目运算符 operator++()前置++ operator++(int) 后置++
	Complex& operator++()
	{
		_real++;
		_image++;
		return *this;
	}

	Complex operator++(int)
	{
		//Complex temp = *this;
		//_real++;
		//_image++;
		//return temp;
		return Complex(_real++, _image++);
	}

	void operator+=(const Complex& rhs)
	{
		_real += rhs._real;
		_image += rhs._image;
	}
private:
	int _real;
	int _image;
	friend Complex operator+(const Complex& lhs, const Complex& rhs);
	friend ostream& operator<<(ostream& os, const Complex& a);
	friend istream& operator >> (istream& is, Complex& a);
};

Complex operator+(const Complex& lhs, const Complex& rhs)
{
	return Complex(lhs._real + rhs._real, lhs._image + rhs._image);
}

ostream& operator<<(ostream& os, const Complex& a)
{
	os << "real:" << a._real << ",image" << a._image << endl;
	return os;
}

istream& operator >> (istream& is, Complex& a)
{
	is >> a._real >> a._image;
	return is;
}

template<typename  T>
void show(T a)
{
	cout << a << endl;//如果a是complex则失败 所以要写重载
}

int main()
{
	Complex c1(10, 20);
	Complex c2(20, 20);
	Complex c = c1 + c2; // <=>对象内运算符重载函数 c1.operator+(c2); 
	Complex c4 = c1 + 20;// <=> c1.operator+(Complex(20,0));
	//编译器在做对象运算的时候，会优先调用成员方法;
	// 如果没有成员方法就会在全局作用域找合适的运算符重载函数
	// ::operator(30,c1);
	Complex c5 = 30 + c1;//报错 30.operator+(c1);
	c5.show();
	c4.show();
	cout << "--------------------" << endl;
	c5 = c1++;
	c1.show();
	c5.show();
	cout << "--------------------" << endl;
	c5 = ++c1;
	c1.show();
	c5.show();
	cout << "--------------------" << endl;
	c5 += c1;
	c5.show();
	cout << "--------------------" << endl;
	show<Complex>(c);
	cout << "--------------------" << endl;
	cin >> c1 >> c2;
	cout << c1 << c2;
	return 0;
}

#endif


#if 0
//自己实现一个字符串对象
class String
{
private:
	char* _pstr;
	friend String& operator+(const String& str1, const String& str2);
	friend ostream& operator<<(ostream& os, const String& str);
	friend bool operator>(const String& str1, const String& str2);
public:
	String(const char* str = nullptr)
	{
		if (str)
		{
			_pstr = new char[strlen(str) + 1];
			strcpy(_pstr,str);
		}
		else
		{
			_pstr = new char[1];
			_pstr[0] = '\0';
		}
	}
	String(const String& str)
	{
		_pstr = new char[strlen(str._pstr) + 1];
		strcpy(_pstr, str._pstr);
	}
	String& operator=(const String& str)
	{
		if (this == &str)
			return *this;
		delete[] _pstr;
		_pstr = new char[strlen(str._pstr) + 1];
		strcpy(_pstr, str._pstr);
		return *this;
	}

	char& operator[](int index) const
	{
		return _pstr[index];
	}
	 
	int length() const
	{
		return strlen(_pstr);
	}

	char* c_str() const
	{
		return _pstr;
	}

	~String()
	{
		delete[] _pstr;
		_pstr = nullptr;
	}

	//迭代器 String::iterator
	class iterator
	{
	private:
		char* _p;
	public:
		iterator(char* p = nullptr)
			:_p(p)
		{

		}

		void operator++()
		{
			++_p;
		}

		void operator++(int)
		{
			_p++;
		}

		char& operator*()
		{
			return *_p;
		}

		bool operator!=(const iterator& ite)
		{
			return _p != ite._p;
		}
	};

	iterator begin()
	{
		return iterator(_pstr);
	}

	iterator end()
	{
		return iterator(_pstr + length());
	}
};



String& operator+(const String& str1, const String& str2)
{
	//这样内存删不掉str
	//String str; 
	//这样做效率太慢 多次开辟空间String str(temp);一次 return又一次
#if 0 
	int len = str1.length() + str2.length();
	char* temp = new char[len + 1];
	strcpy(temp, str1._pstr);
	strcat(temp, str2._pstr);
	String str(temp);
	delete[] temp;
	return str;
#endif

	String* str = new String;
	int len = str1.length() + str2.length();
	str->_pstr = new char[len + 1];
	strcpy(str->_pstr, str1._pstr);
	strcat(str->_pstr, str2._pstr);
	return *str;
}

ostream& operator<<(ostream& os, const String& str)
{
	os << str._pstr;
	return os;
}

bool operator>(const String& str1, const String& str2)
{
	return strcmp(str1._pstr, str1._pstr);
}

#endif

#if 0
//vector实现
template<typename T>
struct Allocate
{
	T* allocate(size_t size)//开辟内存
	{
		return (T*)malloc(sizeof(T) * size);
	}

	void construct(T* p,const T& val)//构造函数
	{
		new (p) T(val);
	}

	void destory(T* p)
	{
		p->~T();
	}

	void deallocate(T* p)
	{
		free(p);
	}
};

template<typename T, typename Alloc = Allocate<T>>
class vector
{
private:
	T* _first;
	T* _last;
	T* _end;
	Alloc _alloc;
public:
	vector(int size = 10)
	{
		_first = _alloc.allocate(size);
		_last = _first;
		_end = _first + size;
	}

	~vector()
	{
		for (int i = 0; i < _last - _first; i++)
		{
			_alloc.destory(_first + i);
		}
		_alloc.destory(_first);
		_first = _last = _end = nullptr;
	}

	vector(const vector& vec)
	{
		int size = vec._end - vec._first;
		int len = vec._last - vec._first;
		_first = _alloc.allocate(size);
		for (int i = 0; i < len; i++)
		{
			//_first[i] = vec._first[i];
			_alloc.construct(_first + i, vec._first[i]);
		}
		_last = _first + len;
		_end = _first + size;
	}

	vector& operator=(const vector& vec)
	{
		if (this == &vec)
			return *this;
		int size = vec._end - vec._first;
		int len = vec._last - vec._first;
		for (int i = 0; i < len; i++)
		{
			_alloc.destory(_first + i);
		}
		_alloc.deallocate(_first);

		_first = _alloc.allocate(size);
		for (int i = 0; i < len; i++)
		{
			_alloc.construct(_first + i, vec._first[i]);
		}
		_last = _first + len;
		_end = _first + size;
		return *this;
	}

	void push_back(const T& val)
	{
		if (full())
			resize();
		_alloc.construct(_last,val);
		_last++;
	}

	void pop_back()
	{
		if (empty())
			return;
		--_last;
		_alloc.destory(_last);
	}

	bool full() const
	{
		return _last == _end;
	}

	bool empty() const
	{
		return _last == _first;
	}

	T back() const
	{
		return *(_last - 1);
	}

	void resize()
	{
		int size = _end - _first;
		T* temp = _alloc.allocate(2 * size);
		for (int i = 0; i < size; i++)
		{
			_alloc.construct(temp + i, _first[i]);
		}

		for (int i = 0; i < size; i++)
		{
			_alloc.destory(_first + i);
		}
		_alloc.deallocate(_first);

		_first = temp;
		_last = _first + size;
		_end = _first + 2 * size;
	}

	T operator[](int index) 
	{
		if (index < 0 || index >= size())
			throw "Out of Range";
		return _first[index];
	}

	int size() const
	{
		return _last - _first;
	}

	class iterator
	{
	private:
		T* _fi;
	public:
		iterator(T* fi = nullptr)
			:_fi(fi)
		{
		}
		
		T& operator*()
		{
			return *_fi;
		}

		void operator++()
		{
			++_fi;
		}

		void operator++(int)
		{
			_fi++;
		}

		bool operator != (const iterator& ite) const
		{
			return _fi != ite._fi;
		}
	};

	iterator begin() 
	{
		return iterator(_first);
	}

	iterator end() 
	{
		return iterator(_last);
	}

};

//迭代器失效问题
#endif

#if 0
int main()
{

#if 0 
	string str1;
	string str2 = "aaa";//构造函数有const char*
	string str3 = "bbb";
	string str4 = str2 + str3;
	string str5 = str2 + "ccc";
	string str6 = "ddd" + str2; //全局operator+函数
	 
	cout << "str6:" << str6 << endl; //全局operator<<函数

	if (str5 > str6) // operator> 函数
	{
		cout << str5 << ">" << str6 << endl;
	}
	else
	{
		cout << str5 << "<" << str6 << endl;
	}

	int len = str6.length();  // length()
	for (int i = 0; i < len; i++)
	{
		cout << str6[i] << " "; // operator[]
	}
	cout << endl;

	//string -> char*
	char buf[1024];
	strcpy(buf,str6.c_str());
	cout << buf << endl;
#endif

#if 0
	String str1;
	String str2 = "aaa";//构造函数有const char*
	String str3 = "bbb";
	String str4 = str2 + str3;
	String str5 = str2 + "ccc";
	String str6 = "ddd" + str2;
	cout << "str4:" << str4 << endl;
	cout << "str5:" << str5 << endl;
	cout << "str6:" << str6 << endl;
	if (str5 > str6) // operator> 函数
	{
		cout << str5 << ">" << str6 << endl;
	}
	else
	{
		cout << str5 << "<" << str6 << endl;
	}
	cout << str5[2] << endl;
	str5[2] = 'e';
	cout << str5[2] << endl;
	char buf[1024];
	strcpy(buf,str6.c_str());
	cout << buf << endl;
#endif

#if 0
	string str1 = "hello world";
	string::iterator ite = str1.begin();
	for (; ite != str1.end(); ite++)
	{
		cout << *ite << " ";
	}
	cout << endl;
#endif

#if 0
	//迭代器通过一种统一方式,透明遍历容器
	String str1 = "hello world";//str1叫容器吗？底层放了一组char类型
	String::iterator ite = str1.begin();
	for (; ite != str1.end(); ite++)
	{
		cout << *ite << " ";
	}
	cout << endl;

	//c++11 foreach的方式遍历容器的内部元素的值=>底层还是通过迭代器进行
	for(char ch:str1)
	{
		cout << ch << " ";
	}
	cout << endl;
#endif

#if 0
	vector<int> vec;
	for (int i = 0; i < 20; i++)
	{
		vec.push_back(rand()%100);
	}
	cout << vec[0] << " ";
	cout << endl;

	vector<int>::iterator ite = vec.begin();
	for (; ite != vec.end(); ++ite)
	{
		cout << *ite << " ";
	}
	cout << endl;

	for (int i = 0; i < vec.size(); i++)
	{
		cout << vec[i] << " ";
	}
	cout << endl;
#endif


	return 0;
}
#endif

#if 0
//引进空间配置器
/*
空间配置器allocator

空间配置器allocator 做四件事 内存开辟/内存释放 对象构造/对象析构

*/
template<typename T>
struct Allocator
{
public:
	T* allocate(int size)
	{
		return (T*)malloc(sizeof(T)*size);
	}

	void deallocate(T* p)
	{
		free(p);
	}

	void construct(T* p,const T& val)
	{
		new (p) T(val);
	}

	void destory(T* p)
	{
		p->~T();
	}
};

template<typename T, typename Alloc = Allocator<T>>
class vector
{
private:
	T* _first;
	T* _last;
	T* _end;
	void resize();
	Alloc alloc;
public:
	vector(int size = 2)
	{
		//_first = new T[size];
		_first = alloc.allocate(size);
		_last = _first;
		_end = _first + size;
	}
	vector(const vector& vec)
	{
		int size = vec._end - vec._first;
		int length = vec._last - vec._first;
		//_first = new T[size];
		_first = alloc.allocate(size);
		for (int i = 0; i < length; i++)
		{
			//_first[i] = vec._first[i];
			alloc.construct(_first + i, vec._first[i]);
		}
		_last = _first + length;
		_end = _first + size;
	}
	vector& operator=(const vector& vec)
	{
		if (*this == &vec)
			return *this;
		//delete[] _first;
		int size = vec._end - vec._first;
		int length = vec._last -vec._first;
		for (int i = 0; i < length; i++)
		{
			alloc.destory(_first + i);
		}
		alloc.deallocate(_first);

		_first = alloc.allocate(size);
		//_first = new T[size];
		for (int i = 0; i < length; i++)
		{
			//_first[i] = vec._first[i];
			alloc.construct(_first + i, vec._first[i]);
		}
		_last = _first + length;
		_end = _first + size;
		return *this;
	}
	~vector()
	{
		//delete[] _first;
		int length = _last - _first;
		for (int i = 0; i < length; i++)
		{
			alloc.destory(_first + i);
		}
		alloc.deallocate(_first);
		_first = _last = _end = nullptr;
	}
	bool empty() const
	{
		return _last == _first;
	}
	bool full() const
	{
		return _last == _end;
	}
	void push_back(const T& val)
	{
		if (full())
			resize();
		*_last = val;
		_last++;
	}
	void pop_back()
	{
		if (empty())
			return;
		_last--;
		alloc.destory(_last);
	}
	T& back() const
	{
		return *(_last - 1);
	}
};

template<typename T,typename Alloc>
void vector<T,Alloc>::resize()
{
	int size = _end - _first;
	//T* temp = new T[2 * size];
	T* temp = alloc.allocate(2 * size);
	for (int i = 0; i < size; i++)
	{
		//temp[i] = _first[i];
		alloc.construct(temp + i, _first[i]);
	}

	for (int i = 0; i < size; i++)
	{
		alloc.destory(_first + i);
	}
	alloc.deallocate(_first);

	_first = temp;
	_last = _first + size;
	_end = _first + 2 * size;
}

class Test {
public:
	Test() { cout << "Test()" << endl; }
	Test(const Test&) { cout << "const Test()" << endl; }
	void operator=(const Test&) { cout << "operator= Test()" << endl; }
	~Test() { cout << "~Test()" << endl; }
};


int main()
{
	Test t1, t2, t3;
	cout << "----------------------" << endl;
	vector<Test> vec;//一开始就创建10个test对象
	vec.push_back(t1);//这是将t1、t2、t3替换
	vec.push_back(t2);
	vec.push_back(t3);
	cout << "----------------------" << endl;
	vec.pop_back();//只是位移 没有释放对象
	cout << "----------------------" << endl;
	return 0;
}
#endif

//C++运算符重载:使对象的运算表现和编译器内置类型一样
#if 0
template<typename T,typename E>
class CComplex 
{
public:
	CComplex(T real,E image):_real(real),_image(image) {}
	CComplex(const CComplex& complex) :_real(complex._real), _image(complex._image) {}
	void show() { cout << "real:" << _real << ",image" << _image << endl; }
private:
	T _real;
	E _image;
	friend CComplex operator+(const CComplex& complex1, const CComplex& complex2);
};

CComplex<int, float> operator+(const CComplex<int, float>& complex1, const CComplex<int, float>& complex2)
{
	return CComplex<int, float>(complex1._real + complex2._real, complex1._image + complex2._image);
}
#endif


#if 0
class CComplex
{
public:
	CComplex(int real = 0, int image = 0) :_real(real), _image(image) {}
	CComplex(const CComplex& complex) :_real(complex._real), _image(complex._image) {}
	void show() { cout << "real:" << _real << ",image" << _image << endl; }
	CComplex operator+(const CComplex& complex2)
	{
		return CComplex(_real + complex2._real, _image + complex2._image);
	}
	//前置++
	CComplex operator++()
	{
		++_real;
		++_image;
		return *this;
	}
	//后置++
	CComplex operator++(int)
	{
		return CComplex(_real++, _image++);
	}

	CComplex& operator+=(const CComplex& complex2)
	{
		_real += complex2._real;
		_image += complex2._image;
		return *this;
	}

private:
	int _real;
	int _image;
	//编译器做对象运算时候，会调用对象的运算符重载函数（优先调用成员方法）;如果
	//没有成员方法,就在全局作用域找合适的运算符重载函数
	friend CComplex operator+(const CComplex& complex1, const CComplex& complex2);

	friend ostream& operator<< (ostream& os,const CComplex& complex);

	friend istream& operator>> (istream& in, CComplex& complex);
};

CComplex operator+(const CComplex& complex1, const CComplex& complex2)
{
	return CComplex(complex1._real + complex2._real, complex1._image + complex2._image);
}

ostream& operator<< (ostream& os, const CComplex& complex)
{
	os << "real:" << complex._real << ",image" << complex._image << endl;
	return os;
}

istream& operator>> (istream& in, CComplex& complex)
{
	in >> complex._real >> complex._image;
	return in;
}

int main()
{
	CComplex comp1(10, 10);
	CComplex comp2(20, 5);
	CComplex comp3 = comp1 + comp2;
	CComplex comp4 = comp1 + 20;
	CComplex comp5 = 20 + comp1;
	comp5 = comp1++;
	comp5.show();
	comp5 = ++comp1;
	comp5.show();
	comp5 += comp2;
	comp5.show();
	cin >> comp1 >> comp2;
	cout << comp1 << comp2;

	return 0;
}
#endif

#if 0
class String
{
private:
	char* _ptr;
	friend String operator+(const String& str1, const String& str2);
	friend ostream& operator<<(ostream& os, const String& str);
public:
	String(const char* str = nullptr)
	{
		if (str)
		{
			_ptr = new char[strlen(str) + 1];
			strcpy(_ptr,str);
		}
		else
		{
			_ptr = new char[1];
			_ptr[0] = '\0';
		}
	}
	String(const String& str)
	{
		_ptr = new char[strlen(str._ptr) + 1];
		strcpy(_ptr, str._ptr);
	}

	String& operator=(const String& str)
	{
		if (this == &str)
			return *this;
		delete[] _ptr;
		_ptr = new char[strlen(str._ptr) + 1];
		strcpy(_ptr, str._ptr);
	}
	~String()
	{
		delete[] _ptr;
		_ptr = nullptr;
	}
	int length() const
	{
		return strlen(_ptr);
	}

	bool operator> (const String& str) const
	{
		return strcmp(_ptr, str._ptr) > 0;
	}

	bool operator== (const String& str) const
	{
		return strcmp(_ptr, str._ptr) == 0;
	}

	bool operator< (const String& str) const
	{
		return strcmp(_ptr, str._ptr) < 0;
	}

	String operator+(const String& str)
	{
		String s;
		s._ptr = new char[strlen(_ptr) + strlen(str._ptr) + 1];
		strcpy(s._ptr, _ptr);
		strcat(s._ptr, str._ptr);
		return s;
	}

	const char* c_str() const
	{
		return _ptr;
	}

	char& operator[](int index)
	{
		return _ptr[index];
	}
	class iterator
	{
	private:
		char* _p;
	public:
		iterator(char* p = nullptr):_p(p){}
		char& operator*() { return *_p;}
		iterator operator++() { ++_p; return *this; }
		iterator operator++(int) { return  iterator(_p++); }
		bool operator!= (const iterator& it) { return _p != it._p; }
	};

	iterator begin()
	{
		return iterator(_ptr);
	}

	iterator end()
	{
		return iterator(_ptr + length() +1);
	}
};

String operator+(const String& str1, const String& str2)
{
	String s;
	s._ptr = new char[strlen(str1._ptr) + strlen(str2._ptr) + 1];
	strcpy(s._ptr, str1._ptr);
	strcat(s._ptr, str2._ptr);
	return s;
}

ostream& operator<<(ostream& os, const String& str)
{
	os << str._ptr;
	return os;
}

int main()
{
#if 0 
	String str1;
	String str2 = "aaa";//构造函数有const char*
	String str3 = "bbb";
	String str4 = str2 + str3;
	String str5 = str2 + "ccc";
	String str6 = "ddd" + str2;
	cout << "str4:" << str4 << endl;
	cout << "str5:" << str5 << endl;
	cout << "str6:" << str6 << endl;
	if (str5 > str6) // operator> 函数
	{
		cout << str5 << ">" << str6 << endl;
	}
	else
	{
		cout << str5 << "<" << str6 << endl;
	}
	cout << str5[2] << endl;
	str5[2] = 'e';
	cout << str5[2] << endl;
	char buf[1024];
	strcpy(buf, str6.c_str());
	cout << buf << endl;
#endif
	//
	String str1 = "hello world!";
	String::iterator ite = str1.begin();
	for (; ite != str1.end(); ite++)
	{
		cout << *ite << " ";
	}
	cout << endl;
	cout << str1.length() <<endl;
	for (char ch : str1)
	{
		cout << ch << " ";
	}

	cout << endl;
	return 0;
}
#endif

#if 0
template<typename T>
struct Allocator
{
	T* allocate(int size)
	{
		return (T*)malloc(sizeof(T) * size);
	}

	void deallocate(T* p)
	{
		free(p);
	}

	void construct(T* p, const T& val)
	{
		new (p) T(val);
	}

	void destory(T* p)
	{
		p->~T();
	}

};

template<typename T, typename  Alloc =  Allocator<T>>
class vector
{
private:
	T* _first;
	T* _last;
	T* _end;
	Alloc _allo;
	//friend ostream& operator <<(ostream& os, const vector<T, Alloc>& vec);
public:
	vector(int size = 10)
	{
		_first = _allo.allocate(size);
		_last = _first;
		_end = _first + size;
	}
	vector(const vector& vec)
	{
		_first = _allo.allocate(vec.size());
		for (int i = 0; i < vec.length(); i++)
		{
			_allo.construct(_first + i,vec._first[i]);
		}
		_last = _first + vec.length();
		_end = _first + vec.size();
	}
	vector& operator=(const vector& vec)
	{
		if (this == &vec)
			return *this;
		for (T* temp = _first; temp != _last; temp++)
		{
			_allo.destory(temp);
		}
		_allo.deallocate(_first);

		_first = _allo.allocate(vec.size());
		for (int i = 0; i < vec.length(); i++)
		{
			_allo.construct(_first + i, vec._first[i]);
		}
		_last = _first + vec.length();
		_end = _first + vec.size();
		return *this;
	}
	T& operator[](int index)
	{
		return _first[index];
	}
	~vector()
	{
		for (T* temp = _first; temp != _last; temp ++)
		{
			_allo.destory(temp);
		}
		_allo.deallocate(_first);
		_first = _last = _end = nullptr;
	}
	void push_back(const T& val)
	{
		if (full())
			resize();
		_allo.construct(_last, val);
		_last++;
	}
	void pop_back()
	{
		if (empty())
			return;
		//erase verify(it._ptr,_last) 失效
		//insert 
		verify(_last - 1, _last);
		_allo.destory(--_last);
	}
	int size() const
	{
		return _end - _first;
	}
	int length() const
	{
		return _last - _first;
	}
	bool full() const
	{
		return _last == _end;
	}
	bool empty() const
	{
		return _last == _first;
	}
	void resize()
	{
		int s = size();
		T* temp = _allo.allocate(2 * s);
		for (int i = 0; i < s; i++)
		{
			_allo.construct(temp + i, _first[i]);
		}
		for (T* temp = _first; temp != _last; temp++)
		{
			_allo.destory(temp);
		}
		_allo.deallocate(_first);
		_first = temp;
		_last = _first + s;
		_end = _first + 2 * s;
	}
	T& back() const
	{
		return *(_last - 1);
	}
	class iterator
	{
	private:
		T* pfirst;
		vector< T, Alloc>* _pVec;//当前迭代器指向哪个容器 相同迭代器才有比较意义 
	public:
		iterator(vector<T, Alloc>* pVec = nullptr,T* first = nullptr) 
			:_pVec(pVec),pfirst(first)
		{
			Iterator_Base* itb = new Iterator_Base(this,pVec->_head._next);
			pVec->_head._next = itb;
		}
		T& operator*() 
		{ 
			if (_pVec == nullptr)
			{
				throw "iterator invalid!";
			}
			return  *pfirst; 
		}
		void operator++() 
		{
			if (_pVec == nullptr)
			{
				throw "iterator invalid!";
			}
			++pfirst;
		}
		//iterator operator++(int) 
		//{ 
		//	if (_pVec == nullptr)
		//	{
		//		throw "iterator invalid!";
		//	}
		//	return  iterator(this,pfirst++); 
		//}

		bool operator != (const iterator& it) const
		{
			if (_pVec == nullptr || _pVec != it._pVec)
			{
				throw "iterator incompatable!";
				return false;
			}
			return pfirst != it.pfirst;
		}
		friend vector <T,Alloc>;
	};
	iterator begin()
	{
		return iterator(this,_first);
	}
	iterator end()
	{
		return iterator(this,_last);
	}

	iterator insert(iterator it,const T& val)
	{
		//1.不考虑扩容 
		//2.不考虑it.ptr指针合法性
		verify(it.pfirst - 1,_last);
		T* p = _last;
		while (p > it.pfirst)
		{
			_allo.construct(p, *(p-1));
			_allo.destory(p - 1);
			p--;
		}
		_allo.construct(p, val);
		_last++;
		return iterator(this,p);
	}

	iterator erase(iterator it)
	{
		//1.不考虑扩容 
		//2.不考虑it.ptr指针合法性
		verify(it.pfirst - 1, _last);
		_allo.destory(it.pfirst);
		T* p = it.pfirst + 1;
		for (;p != _last;p++)
		{
			_allo.construct(p-1, *p);
			_allo.destory(p);
		}
		_last--;
		return iterator(this, it.pfirst);
	}


	struct Iterator_Base
	{
		Iterator_Base(iterator* c = nullptr, Iterator_Base* n = nullptr)
			:_cur(c), _next(n)
		{}
		iterator* _cur; //迭代器指针
		Iterator_Base* _next; //
	};
	Iterator_Base _head;

	void verify(T* first, T* last)
	{
		Iterator_Base* pre = &this->_head;
		Iterator_Base* it = this->_head._next;
		while (it != nullptr)
		{
			if (it->_cur->pfirst > first && it->_cur->pfirst <= last)
			{
				//迭代器失效 把iterator持有容器指针置nullptr
				it->_cur->_pVec = nullptr;
				//删除当前迭代器节点，继续判断后面的迭代节点是否失效
				pre->_next = it->_next;
				delete it;
				it = pre->_next;
			}
			else
			{
				pre = it;
				it = it->_next;
			}
		}
	}
};


int main()
{
	vector<int> vec(200);
	for (int i = 0; i < 20; i++)
	{
		vec.push_back(rand() % 100);
	}
	
	for (int val : vec)
	{
		cout << val << " ";
	}
	cout << endl;
	cout << "--------------------------------" << endl;
	auto it = vec.begin();
	for (; it != vec.end();)
	{
		if (*it % 2 == 0)
		{
			it = vec.erase(it);
		}
		else
		{
			++it;
		}
	}

	for (int val : vec)
	{
		cout << val << " ";
	}
	cout << endl;

#if 0
	for (int i = 0; i < vec.size(); i++)
	{
		cout << vec[i] << " ";
	}
	cout << endl;

	vector<int>::iterator it = vec.begin();
	while (it != vec.end())
	{
		cout << *it << " ";
		++it;
	}
	cout << endl;

	for (int val : vec)
	{
		cout << val << " ";
	}
	cout << endl;
#endif
	//auto it1 = vec.end();
	//vec.pop_back();
	//auto it2 = vec.end();
	//cout << (it1 != it2) << endl;
	//return 0;
}

#endif

#if 0
/*迭代器失效问题？
1.迭代器为什么会失效？
a.当容器调用erase之后，当前位置到容器末尾所有元素的所有迭代器失效
b.当容器调用insert之后，当前位置到容器末尾元素所有的迭代器全部失效

            迭代器依然有效        迭代器失效
首元素    ->   插入点/删除点     ->   末尾元素
c:insert来说,如果引起容器内存扩容
原来容器的所有迭代器全部失效

首元素    ->   插入点/删除点     ->    末尾元素

d.不同容器迭代器是不能进行比较运算的

2.迭代器失效后，问题怎么解决？
对删除/插入进行更新操作
*/

#include<vector>
int  main()
{
	//把迭代器所有偶数全部删除掉
	vector<int> vec;
	for (int i = 0; i < 20; i++)
	{
		vec.push_back(rand() % 100);
	}

	cout << "---------------------" << endl;
	for (int val : vec)
	{
		cout << val << " ";
	}
	cout << endl;

	auto it = vec.begin();
	while (it != vec.end())
	{
		if (*it % 2 == 0)
		{
			it = vec.erase(it);
		}
		else
			it++;
	}

	cout << "---------------------" << endl;
	for(int val : vec)
	{
		cout << val << " ";
	}
	cout << endl;

	
	//把迭代器所有偶数后面插入偶数+1
	vector<int> vec1;
	for (int i = 0; i < 20; i++)
	{
		vec1.push_back(rand() % 100);
	}
	auto it1 = vec1.begin();
	for (; it1 != vec1.end(); it1++)
	{
		if (*it1 % 2 == 0)
		{
			it1 = vec1.insert(it1,*it1 + 1);
			it1++;
		}
	}

	cout << "---------------------" << endl;
	for (int val : vec1)
	{
		cout << val << " ";
	}

	return 0;
}
#endif

#if 0

template<typename T>
struct Allocator
{
	T* allocate(int size)
	{
		return (T*)malloc(size * sizeof(T));
	}

	void construct(T* p, const T& val)
	{
		new (p) T(val);
	}

	void destory(T* p)
	{
		p->~T();
	}

	void deallocate(T* p)
	{
		free(p);
	}
};

template<typename T,typename Alloc = Allocator<T>>
class vector
{
private:
	T* _first;
	T* _last;
	T* _end;
	Alloc _alloc;
public:
	vector(int size = 10)
	{
		_first = _alloc.allocate(size);
		_last = _first;
		_end = _first + size;
	}

	vector(const vector& vec)
	{
		_first = _alloc.allocate(vec.size());
		for (int i = 0; i < vec.length(); i++)
		{
			_alloc.construct(_first + i, vec._first[i]);
		}
		_last = _first + vec.length();
		_end = _first + vec.size();
	}

	vector& operator= (const vector& vec)
	{
		if (this == &vec)
			return *this;

		for (int i = 0; i < vec.length(); i++)
		{
			_alloc.destory(_first + i);
		}
		_alloc.deallocate(_first);

		_first = _alloc.allocate(vec.size());
		for (int i = 0; i < vec.length(); i++)
		{
			_alloc.construct(_first + i,vec._first[i]);
		}
		_last = _first + vec.length();
		_end = _first + vec.size();
		return *this;
	}

	~vector()
	{
		T* temp = _first;
		for (; temp != _last; temp++)
		{
			_alloc.destory(temp);
		}
		_alloc.deallocate(_first);
		_first = _last = _end = nullptr;
	}

	void push_back(const T& val)
	{
		if (full())
			resize();
		_alloc.construct(_last,val);
		_last++;
	}

	void pop_back()
	{
		if (empty())
			return;
		verify(_last-1, _last);
		_alloc.destory(--_last);
	}

	T& operator[](int index)
	{
		return _first[index];
	}

	T& back() const
	{
		return *(_last - 1);
	}

	int size() const
	{
		return _end - _first;
	}

	int length() const
	{
		return _last - _first;
	}

	bool full() const
	{
		return _last == _end;
	}

	bool empty() const
	{
		return _last == _first;
	}

	void resize()
	{
		T* temp = _alloc.allocate(2 * size());
		for (int i = 0; i < length(); i++)
		{
			_alloc.construct(temp + i, _first[i]);
		}

		for (int i = 0; i < length(); i++)
		{
			_alloc.destory(_first + i);
		}
		_alloc.deallocate(_first);
		_first = temp;
		_last = _first + length();
		_end = _first + 2 * size();
	}

	class iterator
	{
	private:
		T* pfirst;
		vector<T, Alloc>* pVec;
		friend vector<T, Alloc>;
	public:
		iterator(vector<T, Alloc>* vec = nullptr, T* first = nullptr)
			:pfirst(first), pVec(vec)
		{
			Iterator_Base* base = new Iterator_Base(this, pVec->_head._next);
			pVec->_head._next = base;
		}
		
		T& operator*()
		{
			if (pVec == nullptr)
				throw "iterator invalid!";
			return *(pfirst);
		}

		void operator++()
		{
			if (pVec == nullptr)
				throw "iterator invalid!";
			++pfirst;
		}

		bool operator !=(const iterator& it) const
		{
			if (pVec == nullptr || pVec != it.pVec)
			{
				throw "iterator incompatable!";
				return false;
			}
			return pfirst != it.pfirst;
		}
	};

	struct Iterator_Base
	{
		Iterator_Base(iterator* c = nullptr, Iterator_Base* n = nullptr)
			:_cur(c), _next(n)
		{}
		iterator* _cur;
		Iterator_Base* _next;
	};

	iterator begin()
	{
		return iterator(this, _first);
	}

	iterator end()
	{
		return iterator(this, _last);
	}

	iterator insert(iterator it, const T& val)
	{
		verify(it.pfirst - 1, _last);
		T* temp = _last;
		for (; temp != it.pfirst; temp--)
		{
			_alloc.construct(temp, *(temp - 1));
			_alloc.destory(temp-1);
		}
		_alloc.construct(temp, val);
		_last++;
		return iterator(this, temp);
	}


	iterator erase(iterator it)
	{
		verify(it.pfirst - 1, _last);
		_alloc.destory(it.pfirst);
		for (T* temp = it.pfirst + 1; temp != _last; temp++)
		{
			_alloc.construct(temp-1, *temp);
			_alloc.destory(temp);
		}
		_last--;
		return iterator(this, it.pfirst);
	}

	void verify(T* first, T* last)
	{
		Iterator_Base* pre = &_head;
		Iterator_Base* it = _head._next;
		T* temp = it->_cur->pfirst;
		while (it)
		{
			if (it->_cur->pfirst > first && it->_cur->pfirst <= last)
			{
				it->_cur->pVec = nullptr;
				pre->_next = it->_next;
				delete it;
				it = pre->_next;
			}
			else
			{
				pre->_next = it;
				it = it->_next;
			}
		}
	}
	Iterator_Base _head;
};



int main()
{
	vector<int> vec(200);
	for (int i = 0; i < 20; i++)
	{
		vec.push_back(rand() % 100);
	}

	for (int val : vec)
	{
		cout << val << " ";
	}
	cout << endl;
	cout << "--------------------------------" << endl;
	auto it = vec.begin();
	for (; it != vec.end();)
	{
		if (*it % 2 == 0)
		{
			it = vec.erase(it);
		}
		else
		{
			++it;
		}
	}

	for (int val : vec)
	{
		cout << val << " ";
	}
	cout << endl;
	cout << "--------------------------------" << endl;
	it = vec.begin();
	for (; it != vec.end();++it)
	{
		*it = rand() % 100;
	}

	for (int val : vec)
	{
		cout << val << " ";
	}
	cout << endl;


	cout << "--------------------------------" << endl;
	it = vec.begin();
	for (; it != vec.end();++it)
	{
		if (*it % 2 == 0)
		{
			it = vec.insert(it,*it + 100);
			++it;
		}
	}
	for (int val : vec)
	{
		cout << val << " ";
	}
	cout << endl;



	return 0;
}
#endif


#if 0
/*
* 1.继承本质和原理
* 本质:a.代码的复用 b.
* 类和类之间关系：
* 组合：一部分关系
* 继承：一种关系
* 继承方式         基类访问限定         派生类访问限定       (main)外部范文限定      
  public             public               public					Y
                     protected            protected					N
					 private	      不可见 (自己、友元)             N

  protected(基类访问限定,在派生类是不可能超过继承方式 )			 
  
					  public				 protected				 N
					  protected				 protected				 N	
					  private				  不可见             N

  private             public               private                   N
					  protected            private	
					  private			   不可见 		


总结：
1.外部只能访问对象public成员，protected和private的成员无法直接访问
2.在继承结构中，派生类可以直接继承private成员，但是派生类无法直接访问
3.private和protected的区别？
在基类定义中的成员，想被派生类访问，但是不想被外部访问，那么在基类中，把相关
成员定义成protected;如果派生类和外部都不打算访问，那么在基类中，把相关
成员定义成private

默认继承方式是什么？
要看派生类是用class定义的还是struct定义的？
class定义派生类默认private
struct默认public
*/

class A
{
public:
	int ma;
protected:
	int mb;
private:
	int mc;
};

class B:public A
{
public:
	int md;
protected:
	int me;
private:
	int mf;
};



int main()
{

	return 0;
}

#endif


#if 0
/*派生类构造过程
*派生类怎么初始化从基类继承来的成员变量呢？
* 1.派生类从继承可以继承来所有的变量（变量和方法），除构造函数和析构函数
* 派生类怎么初始化从基类继承来的成员变量呢？
* 通过调用基类相关构造函数来初始化
* 
* 派生类的构造函数和析构函数，负责初始化和清理派生类部分
* 派生类从基类继承来的成员初始化和清理由基类构造函数和析构函数负责
*派生类对象构造和析构的过程是：
* 1.派生类调用基类构造函数，初始化从基类继承来的成员
* 2.调用自己构造函数，初始化自己成员
******派生类对象作用域到期
* 3.调用派生类析构函数，释放派生类成员可能占用外部资源（堆内存，文件）
* 4.调用基类析构函数，释放派生类内存中，从基类继承来的成员可能占用外部资源
*/

class Base
{
protected:
	int ma;
public:
	Base(int data) :ma(data) { cout << "Base()" << endl; }
	~Base() { cout << "~Base()" << endl; }
};


class Derive :public Base
{
private:
	int mb;
public:
	//“Base” : 没有合适的默认构造函数可用

	Derive(int data) :Base(data), mb(data)
	{
		cout << "Derive()" << endl;
	}
	~Derive() { cout << "~Derive()" << endl; }
};

int main()
{
	Derive d(20);
	return 0;
}
#endif

#if 0
/*重载、隐藏、覆盖
* 1.重载关系
* 一组函数重载，必须处于同一作用域当中；而且函数名字相同，参数列表不同
* void show(int) 不在Derive作用域中Derive d(20);成员d调用不了show(int)函数 d.Base::show(10);才有用
* 2.隐藏关系
* 在继承结构当中，派生类的同名成员，把基类的同名成员给隐藏了
* 
* 
* ===============================================================================
* 1.把继承结构，也说成从上(基类)到下的结构
* 2.
* 基类对象    ->     派生类对象
* 派生类对象  ->     基类对象
* 
*/

class Base
{
protected:
	int ma;
public:
	Base(int data = 10) :ma(data) {}
	void show() { cout << "Base::show()" << endl; }
	void show(int) { cout << "Base::show(int)" << endl; }
};


class Derive :public Base
{
private:
	int mb;
public:
	//“Base” : 没有合适的默认构造函数可用

	Derive(int data = 20) :Base(data), mb(data)
	{
	}
	void show() { cout << "Derive::show()" << endl; }
};

int main()
{

#if 0 
	Derive d(20);
	d.show();国社会各阶级的分析湖南考察报告
	d.Base::show(10);
#endif

	Base b(10);
	Derive d(20);
	//基类对象         <-   派生类对象         类型从下到上的转换   Y
	b = d;
	//派生类对象       <-   基类对象           类型从上到下的转换   N
	
	//基类指针（引用）  <-   派生类对象			 类型从下到上的转换   Y 
	Base* p = &d;
	p->show(20);

	//派生类指针（引用） <-  基类对象          类型从上到下的转换   N
	//在继承结构中进行上下类型转换，默认只支持从上到下的类型转换 ok
	Derive* p1 = (Derive * )&b;
	p1->show();
	return 0;
}
#endif


#if 0
/*
1.malloc和new的区别？
a.malloc按字节开辟内存，new开辟内存是需要指定类型，new int []
所以malloc开辟内存时返回的都是void*
b.malloc只开辟内存，new不仅开辟空间还可以进行数据初始化
new int(20)  new int[20]()
c.malloc开辟内存失败返回nullptr，new抛出异常bad_alloc类型的异常
2.free 和 delete区别
delete 先调用析构然后free

new ->operator new
delete ->operator delete

new和delete能混用吗？
自定义类型的时候，有析构函数，为了调用正确析构函数，那么开辟对象数组的时候
会多开辟4个字节，记录对象的个数
*/

void* operator new(size_t size)
{
	void* p = malloc(size);
	if (p == nullptr)
		throw bad_alloc();
	cout << "operator new adr:" << p << endl;
	return p;
}

void operator delete(void* p)
{
	free(p);
	cout << "operator delete adr:" << p << endl;
}

class Test
{
public:
	Test(int data = 10){ cout << "Test()" << endl; }
	~Test() { cout << "~Test()" << endl;}
};


int main()
{

#if 0
	try {
		int* a = new int(10);
		delete a;
	}
	catch(const bad_alloc& error)
	{
		cerr << error.what() << endl;
	}
#endif
	
	int* p2 = new int[5];//内置类型会直接开辟5*sizeof(int)=20个字节
	delete p2;

	return 0;
}
#endif


#if 0
/*
继承本质：a.代码的复用  b.
类与类之间的关系：
组合：a part of    一部分关系
继承：a kind of    一种关系

继承方式       基类访问限定            派生类访问限定          （main）外部范文限定
public
			  public                 public						ok  
			  protected				 protected					no	
			  private				 派生类访问不了继承私有成员	no		

			  
protected     public                 protected					no  
			  protected				 protected					no	
			  private				 派生类访问不了继承私有成员	no	



private		  public                 private					no  
			  protected				 private					no	
			  private				 派生类访问不了继承私有成员	no		

私有成员只有自己或者友元能访问，
基类的成员访问限定，在派生类里面是不可能超过继承方式

总结：
1.外部只能访问对象public的成员，protected和private成员无法直接访问
2.在继承结构中，派生类从基类可以继承private成员，但是派生类无法直接访问
3.protected和private区别？在基类成员中,想被派生类访问，但是不想被外部访问
可以将相关成员定义为protected；如果派生类和类外都不想访问基类成员，那么在基类
中，把相关成员定义为private

默认继承方式是什么？
要看派生类是用class还是struct定义的？
class定义派生类，默认继承的就是private
struct定义派生类，默认是public  struct B:A
*/

class A 
{
private:
	int mc;
protected:
	int mb;
public:
	int ma;
	A(int a = 0, int b = 0, int c = 0):ma(a),mb(b),mc(c) {}
};

class B:private A
{
private:
	int me;
protected:
	int mf;
public:
	int mg;
	void show()
	{
		cout << mb << endl;
	}
};


class C :public B
{
	//在C里面，ma的访问限定是什么？ma在B是私有，所以C访问不了ma
public:
	void show()
	{
		cout << ma << endl;
	}
};

int main()
{
	B b;
	b.show();
	
	return 0;
}
#endif


#if 0
/*
* 1.派生类怎么初始化从基类继承来的成员变量？
* 派生类从基类继承来所有成员（变量和方法），除了构造函数和析构函数
* 2.派生类怎么初始化从基类继承过来的成员变量呢？
* 通过调用基类相应的构造函数来初始化基类继承过来的成员变量
* 3.派生类的构造函数和析构函数，负责初始化和清理派生类生成部分
* 派生类从基类继承过来的成员变量的初始化和清理谁来负责呢？
* 是由基类的构造函数和析构函数来负责
* 4.派生类对象构造和析构过程是：
* a.派生类调用基类构造函数，初始化从基类继承过来成员变量。
* b.派生类调用自己构造函数，初始化派生类自己特有成员
* ..............派生类对象作用域到期
* c.调用派生类析构函数，释放派生类成员可能占用外部资源（堆内存，文件）
* d.调用基类析构函数，释放派生类内存中从基类继承来的成员变量可能占用的外部资源。
*/


class Base
{
private:
	int ma;
public:
	Base(int data = 10) :ma(data) { cout << "Base()" << endl; }
	~Base() { cout << "~Base()" << endl; }
};

class Derive:public Base
{
private:
	int mb;
public:
	Derive(int data = 20) :Base(data),mb(data) { cout << "Derive()" << endl; }
	~Derive() { cout << "~Derive()" << endl; }
};


int main()
{
	Derive d;
	return 0;
}
#endif


#if 0
/*
重载、隐藏、覆盖
Derive没有show函数 d.show();d.show(10);都可以直接调用 调用的结果都是基类的show
Derive有show函数 d.show(10);报错 d.show();是派生类函数show
为什么派生类有show报错，因为派生类show把基类show给隐藏了一定调用的是自己的show
优先找的是派生类自己作用域的show名字成员；没有的话才去基类寻找
1.重载关系
一组函数要重载，必须在同一作用域当中，而且函数名相同，参数列表不同
本例子中重载关系:1,2 隐藏关系 1,3和2,3
2.隐藏关系
在继承结构中，派生类的同名成员，把基类的同名成员给隐藏调用了
d.show();
d.Base::show(10);
d.Base::show();

===================================================================================
1.把继承结构，也说成从上(基类)到下(派生类)的结构
2.
基类对象  -> 派生类对象
派生类对象-> 基类对象

基类指针(引用) ->  派生类对象
派生类指针(引用) -> 基类对象

总结:
在继承结构中进行上下类型转换，默认只支持从下到上的类型转换 ok
*/


class Base
{
private:
	int ma;
public:
	Base(int data = 10) :ma(data) {}
	void show() { cout << "Base::show()" << endl; }  //#1
	void show(int) { cout << "Base::show(int)" << endl; }//#2
	~Base() {}
};

class Derive :public Base
{
private:
	int mb;
public:
	Derive(int data = 20) :Base(data), mb(data) {}
	void show() { cout << "Derive::show()" << endl; }//#3
	~Derive() {}
};


int main()
{
	Base b;
	Derive d;
	//基类对象 <- 派生类对象  类型从下到上转换  Y
	b = d;
	//派生类对象 <- 基类对象  类型从上到下转换  N
	//d = b;
	//基类指针(引用) <- 派生类对象 类型从下到上转换  Y 
	//什么类型指针访问什么内存Base* pb只能访问Base内存部分
	Base* pb = &d;
	pb->show();
	pb->show(10);

	//派生类指针(引用) <- 基类对象 类型从上到下转换  N
	//内存非法访问 
	//Derive* pd = &b;
	return 0;
}
#endif

#if 0
#include<typeinfo>
/*
总结：
1.如果类里面定义虚函数，那么编译阶段，编译器会给这个类型产生唯一的vftable虚函数表，
虚函数表中主要存储内容是RTTI指针和虚函数地址。当程序运行时，每一张虚函数表都会加载到
内存的.rodata区
2.一个类定义了虚函数，那么这个类定义的对象，运行时，内存中多存储vfptr指针，
指向相应类型虚函数表vftable。一个类型定义的n个对象，指向的都是同一张虚函数表。
3.一个类里面虚函数的个数，不影响对象内存大小（vfptr），影响的是虚函数表的大小。
4.如果派生类中方法，和基类继承来的某个方法，返回值，函数名，参数列表都相同，而且基类的方法是
virtual虚函数，那么派生类这个方法，自动处理成虚函数。
*/


class Base
{
public:
	Base(int data = 10) :ma(data) {}
	virtual void show() { cout << "Base::show()" << endl; }
	virtual void show(int) { cout << "Base::show(int)" << endl; }
private:
	int ma;
};

class Derive :public Base
{
public:
	Derive(int data = 20) :Base(data),mb(data) {}
	void show() { cout << "Derive::show()" << endl; }
private:
	int mb;
};


int main()
{
	Derive d(50);
	Base* pb = &d;
	/*
	* pb->Base Base::show 如果发现show是普通函数，就进行静态绑定 call Base::show
	* pb->Base Base::show 如果发现show是虚函数,就进行动态绑定,  call ecx编译时期调用的
	* 是寄存器地址不知道是哪个函数，编译时期不知道调用的是哪个函数 动态绑定(运行时期才知道寄存器地址)
	*  mov         eax,dword ptr[pb] pb 
	   mov         ecx,dword ptr[eax]  
	   call		   ecx
	*/



	pb->show();//静态(编译时期)绑定(函数调用) call Base::show (0221046h)  
	//virtual Derive::show()
	//virtual Base::show(int) 虚函数 动态绑定
	pb->show(10);//Base::show(int)			call Base::show (0231514h)
	
	cout << sizeof(Base) << endl;//4    virtual 8
	cout << sizeof(Derive) << endl;//8          12 

	cout << typeid(pb).name() << endl;//class Base*    
	cout << typeid(*pb).name() << endl;//class Base virtual class Derive
	/*
	* pb类型：Base -> 有没有虚函数
	* 如果Base没有虚函数,*pb识别的就是编译时期类型， *pb <=> Base类型
	* 如果Base有虚函数,*pb识别的就是运行时期类型，RTTI类型
	*/
	return 0;
}

#endif

#if 0
/*
问题1:那些函数不能实现成虚函数？

虚函数依赖：
1.虚函数能产生地址，存储在vfptr中
2.对象必须存在(vfptr->vftable->虚函数地址)

构造函数(因为对象都没有，RTTI地址都不知道，fptr虚表地址，虚表都没有 无法实现动态绑定)
1.virtual+构造函数 No  
2.构造函数中(调用任何函数，都是静态绑定)调用虚函数，也不会发生动态绑定

static静态成员方法 virtual+static No (没有this指针，在static时候都不需要对象)

问题2:虚析构函数  析构函数调用的时候，对象是存在的，所以虚析构是可以
什么时候基类虚构函数必须实现程序函数？
基类指针（引用）指向堆上new出来的派生类对象时候，delete pb(基类指针)，它调用析构函数
时候，必须发生动态绑定，否则会导致派生类析构函数无法调用
*/

class Base
{
private:
	int ma;
public:
	Base(int data = 10) :ma(data) { cout << "Base()" << endl; }
	virtual void show() { cout << "Base::show()" << endl; }
	virtual ~Base() { cout << "~Base()" << endl; }
};

class Derive :public Base
{
private:
	int mb;
public:
	Derive(int data = 20) :Base(data), mb(data) { cout << "Derive()" << endl; }
	void show() { cout << "Derive::show()" << endl; }
	//基类析构函数是virtual函数，那么派生类的析构函数自动成为虚函数
	~Derive() { cout << "~Derive()" << endl; }
};

int main()
{
	Base* pb = new Derive(10);
	pb->show();//动态绑定 pb Base*  *pb Derive
	delete pb;//派生类的析构函数没有被调用只释放了Base 内存泄漏
	/*
	pb->Base Base::~Base 没有virtual对于析构函数的调用，就是静态绑定
	pb->Base Base::~Base virtual对于析构函数的调用，就是动态绑定
	pb-> Derive vfptr vftable ~Derive 
	*/
	return 0;
}

#endif


#if 0
/*
* 问题：是不是虚函数调用一定就是动态绑定？ 肯定不是的
* 在类的构造函数当中，调用虚函数，也是静态绑定（构造函数中调用其他函数（虚），不会发生动态绑定）
* 如果不是通过指针或者引用变量调用虚函数，那就是静态绑定
*/

class Base
{
private:
	int ma;
public:
	Base(int data = 10):ma(data){}
	virtual void show() { cout << "Base::show()" << endl; }
};

class Derive:public Base
{
private:
	int md;
public:
	Derive(int data = 10) :Base(data),md(data) {}
	void show() { cout << "Derive::show()" << endl; }
};

int main()
{
	Base b;
	Derive d;
	
	//静态绑定，用对象本身调用虚函数，是静态绑定
	b.show();//call Base::show
	d.show();//call Derive::show


	//动态绑定，必须由指针或者引用调用虚函数,才会发生动态绑定
	Base* pb = &b;
	pb->show();
	Derive* pd = &d;
	pd->show();

	Base& rb = b;
	rb.show();
	Base& rd = d;
	rd.show();

	Derive* pd2 = (Derive*)&b;
	pd2->show(); //Base::show RTTI是base

	return 0;
}

#endif


#if 0

/*
* 如何解释多态？
* 静态（编译时期）的多态：函数重载、模板（函数模板和类模板）
* bool compare(int,int)
* bool compare(double,double)
* comapre_int_int 编译期间就确定好调用函数版本
* 
* 
* template<typename T>
* bool compare(T a,T b)
* 
* compare(10,20)函数推演 实例化 compare<int> 
* compare<int>(10,20) 
* 
* 
* 动态（运行时期）的多态：
* 在继承结构中，基类指针（引用）指向派生对象，通过该指针(引用)调用同名覆盖方法（虚函数）
* 基类指针指向哪个派生类对象，就会调用哪个派生类对象的覆盖方法，称为多态
* pbase->show()
* 多态底层是通过动态绑定实现的
* 
* 继承好处？
* 1.可以做代码复用
* 2.在基类中给所有派生类提供统一的虚函数接口，让派生类进行重写，然后就可以使用多态
*/

class Animal
{
protected:
	string _name;
public:
	Animal(string name):_name(name) {}
	virtual void bark() {}
};

class Dog:public Animal
{
public:
	Dog(string name) :Animal(name) {}
	void bark() { cout << _name << " bark:汪汪" << endl; }
};

class Cat :public Animal
{
public:
	Cat(string name) :Animal(name) {}
	void bark() { cout <<_name <<" bark:喵喵" << endl; }
};

class Pig :public Animal
{
public:
	Pig(string name) :Animal(name) {}
	void bark() { cout << _name << " bark:哼哼" << endl; }
};

void bark(Animal* animal)
{
	animal->bark();
}

int main()
{
	Cat cat("cat");
	Dog dog("dog");
	Pig pig("pig");
	bark(&cat);
	bark(&dog);
	bark(&pig);
	return 0;
}
#endif


#if 0

/*
* 抽象类和普通类有啥区别？
* 一般把什么类设计为抽象类？ 基类
*/

/*
* 定义Animal初衷，并不是让Animal抽象某个实体类型
* 1.string _name 让所有动物实体类通过继承Animal直接复用该属性
* 2.给所有派生类留统一覆盖/重写接口
* 
* 拥有纯虚函数的类，叫做抽象类！
* Animal a;No
* 抽象类不能再实例化对象，但是可以定义指针和引用变量
*/

class Animal
{
protected:
	string _name;
public:
	Animal(string name) :_name(name) {}
	//纯虚函数
	virtual void bark() = 0;
};

class Dog :public Animal
{
public:
	Dog(string name) :Animal(name) {}
	void bark() { cout << _name << " bark:汪汪" << endl; }
};

class Cat :public Animal
{
public:
	Cat(string name) :Animal(name) {}
	void bark() { cout << _name << " bark:喵喵" << endl; }
};

class Pig :public Animal
{
public:
	Pig(string name) :Animal(name) {}
	void bark() { cout << _name << " bark:哼哼" << endl; }
};

void bark(Animal* animal)
{
	animal->bark();
}


class Car
{
protected:
	string _name;
	double _oil;
	virtual double getMilesPer() = 0;
public:
	Car(string name, double oil) :_name(name), _oil(oil){}
	//获取汽车剩余油量还能跑的公里数
	void show()
	{
		cout << "name:" << _name << "," << "miles:" << getLeftMiles() << endl;
	}
	double getLeftMiles()
	{
		return _oil * getMilesPer();
	}
	string getName() const
	{
		return _name;
	}
};

class Bnze :public Car
{
public:
	Bnze(string name, double oil) :Car(name,oil) {}
	double getMilesPer()
	{
		return 20.0;
	}
};

class Audi :public Car
{
public:
	Audi(string name, double oil) :Car(name, oil) {}
	double getMilesPer()
	{
		return 15.0;
	}
};

class BMW :public Car
{
public:
	BMW(string name, double oil) :Car(name, oil) {}
	double getMilesPer()
	{
		return 18.5;
	}
};

double getLeftMiles(Car& car)
{
	return car.getLeftMiles();
}

int main()
{
	Bnze bnze("奔驰",50.0);
	Audi audi("奥迪", 50.0);
	BMW bmw("宝马", 50.0);
	bnze.show();
	audi.show();
	bmw.show();
	return 0;
}

#endif

#if 0

class Animal
{
public:
	virtual void bark() = 0;
	Animal(string name) :_name(name) {};
protected:
	string _name;
};

class Dog:public Animal
{
public:
	Dog(string name) :Animal(name) {}
	void bark()
	{
		cout << _name << "bark: wang wang" << endl;
	}
};

class Cat :public Animal
{
public:
	Cat(string name) :Animal(name) {}
	void bark()
	{
		cout << _name << "bark: miao miao" << endl;
	}
};

class Pig :public Animal
{
public:
	Pig(string name) :Animal(name) {}
	void bark()
	{
		cout << _name << "bark: heng heng" << endl;
	}
};

int main()
{
	Animal* p1 = new Cat("加菲猫");//vfptr -> Dog vftable 
	Animal* p2 = new Dog("二哈");//vfptr -> Cat  vftable
	int* p11 = (int*)p1;
	int* p22 = (int*)p2;
	int temp = p11[0];// p11[0]访问就是Cat前4个字节 交换
	p11[0] = p22[0];
	p22[0] = temp;

	p1->bark();//p1 -> Cat vfptr -> Dog vftbale bark  bark: wang wang
	p2->bark();//bark: miao miao
	
	delete p1;
	delete p2;


	return 0;
}


#endif


#if 0

class Base
{
public:
	virtual void show(int i = 10)
	{
		cout << "call Base::show i:" << i << endl;
	}
};

class Derive:public Base
{
private:
	void show(int i = 20)
	{
		cout << "call Derive::show i:" << i << endl;
	}
};

int main()
{
	Base* p = new Derive();
	//成员方法能不能调用，就是说方法的访问权限是不是public的，是在编译阶段就确定好的
	//最终能调用Derive::show实在运行期间确定好的
	p->show();//call Derive::show i:10
	//编译阶段由于p是Base类型所以会先找到Base::show，然后形参压栈编译阶段是public是可以编译的
	//运行的时候call ecx ecx装的谁的地址就调谁
	delete p;
	return 0;
	/*
	* 编译阶段由于p是Base类型所以会先找到Base::show，然后形参压栈
	* 然后观察到virtual虚函数，动态绑定
	* push 0Ah =>函数调用参数压栈在编译时期就是确定好的
	* mov eax，dword ptr[p]
	* mov ecx, dword ptr[eax]
	* call ecx
	* 然后就是根据虚表指针调用虚表中虚函数
	* 因此，基类和派生类虚函数默认参数最好是一致的，不一致也没用 
	*/

}

#endif


#if 0

class Base
{
public:
	Base()
	{
		cout << "call Base()" << endl;
		clear();
	}
	virtual void show()
	{
		cout << "call Base::show()" << endl;
	}
	void clear()
	{
		memset(this, 0, sizeof(*this));
	}
};


class Derive :public Base
{
public:
	Derive()
	{
		cout << "call Derive()" << endl;
	}
	void show()
	{
		cout << "call Derive::show()" << endl;
	}
};

int main()
{
	cout << sizeof(Base) << endl;
	cout << sizeof(Derive) << endl;
	Base* pb1 = new Base();
	pb1->show();
	delete pb1; 

	//错误Base(){时候会生成栈帧，生成栈空间初始化为0xcccccccc,然后生成fptr，
	//但是clear()将整个Base初始化为0，fptr装的ftable地址也初始化为0，
	// pb1->show()在调用直接报错
	Base* pb2 = new Derive();
	pb2->show();
	delete pb2;
	//先Base(),和上面一致，这一步是初始化列表，然后Derive(){时候，生成栈帧，
	//生成栈空间初始化为0xcccccccc,然后生成fptr，生成fptr，这个fptr还存在

	return 0;
}

#endif

#if 0
/* 
多重继承：代码复用   一个派生类有多个基类

抽象类(有纯虚函数的类)/虚基类
virtual
1.修饰成员方法是虚函数
2.修饰继承方式，是虚继承。被虚继承的类，称做虚基类
*/

class A
{
public:
	//virtual void func() { cout << "call A::func" << endl; }
	void operator delete(void* p)
	{
		cout << "operator delete p:" << p << endl;
		free(p);
	}
protected:
	int ma;
};

class B :public A
{
public:
	virtual void func() { cout << "call B::func" << endl; }
	void* operator new(size_t size)
	{
		void* p = malloc(size);
		cout << "operator new p:" << p << endl;
		return p;
	}
protected:
	int mb;
};

/*
A a;4个字节 虚 8
B b;8个字节    12
*/

int main()
{
	A* p = new B();
	delete p;

	return 0;
}

#endif

#if 0
/*菱形继承 多重继承 问题：派生类有多份间接基类数据 设计问题
* C++多重继承好处
* 1.可以更多代码服用 
* 2.
*/

class A
{
protected:
	int ma;
public:
	A(int data) :ma(data) { cout << "A()" << endl; }
	~A(){ cout << "~A()" << endl; }
};

class B:virtual public A
{
protected:
	int mb;
public:
	B(int data) :A(data),mb(data) { cout << "B()" << endl; }
	~B() { cout << "~B()" << endl; }
};

class C :virtual public A
{
protected:
	int mc;
public:
	C(int data) :A(data), mc(data) { cout << "C()" << endl; }
	~C() { cout << "~C()" << endl; }
};

class D :public B, public C
{
protected:
	int md;
public:
	D(int data) :B(data),C(data), md(data),A(data) { cout << "D()" << endl; }
	~D() { cout << "~D()" << endl; }
};

int main()
{
	D d(10);
	return 0;
}
#endif

#if 0

/*
c++语言级别提供四种类型强转：
const_cast：去掉常量属性类型转换
static_cast：提供编译器认为安全的类型转换 (指针之间没有任何联系强转无效) 
int*p = nullptr; double* p2 = const_cast<double*>(p);转换不行
A a(10); B* p3 = static_cast<B*>(p); 可以
reinterpret_cast：类似C风格的强制转换
dynamic_cast：主要用于继承结构中，可以支持RTTI类型识别的上下转换
*/
class Base
{
public:
	virtual void func() = 0;
};

class Derive1:public Base
{
public:
	void func() { cout << "call Derive1::func" << endl; }
};

class Derive2 :public Base
{
public:
	void func() { cout << "call Derive2::func" << endl; }

	//Derive2实现新功能的API接口函数
	void derive02func()
	{
		cout << "call Derive2::derive02func" << endl;
	}
};

//实现新功能 不调用Derive2::func()而是调用derive02func()
//Derive2* p1 = dynamic_cast<Derive2*>(p);转换成功直接调用 p1 != nullptr

void show(Base* p)
{
	Derive2* p1 = dynamic_cast<Derive2*>(p);
	if (p1)
	{
		p1->derive02func();
	}
	else
	{
		p->func();
	}
}

int main()
{
	Derive1 d1;
	Derive1 d2;
	show(&d1);
	show(&d2);
	return 0;
}

#endif

#if 0
/*
* 一.标准容器
* 1.顺序容器 
* vector
* deque
* list
* 2.容器适配器
* stack
* queue
* priority_queue
* 3.关联容器
* 无序关联容器  链式哈希表   增删改查O(1)
* unordered_set
* unordered_multiset
* unordered_map
* unordered_multimap
* 有序关联容器  红黑树   增删改查O(log2n) 2是底数(树的层数，树的高度)
* set
* multiset
* map
* multimap
* 
* 二.近容器
* 数组，string，bitset
* 
* 三.迭代器
* iterator和const_iterator
* reverse_iterator和const_reverse_iterator
* 
* 四.函数对象
* greater，less
* 
* 五.泛型算法
* sort，find，find_if，binary_search，for_each
*/

#include<iostream>
#include<vector>
using namespace std;
/*
vector:向量容器
底层数据结构:动态开辟的数组，每次以原来空间大小的2倍进行扩容

vector<int> vec;
增加：
vec.push_back(20)；末尾添加元素O(1)  导致容器扩容
vec.insert(it,20); o(n) 导致容器扩容

删除:
vec.pop_back()  o(1)
vec.erase(it)   o(n)

查询:
operator[] 下标随机访问 o(1)
iterator
find
for_each

注意:对容器进行连续插入或者删除操作，一定要更新迭代容器，否则第一次insert或者erase完成，迭代器就失效

常用方法:
size()
empty()
reserve(20) 预留空间 只给容器底层开辟空间，但是不会添加新元素
resize(20) 容器扩容  不仅给容器开辟指定大小的内存空间还会添加新的元素 int() = 0
swap 元素交换
*/

int main()
{
	vector<int> vec;//0 1 2 4 8 16 32
	for (int i = 0; i < 20; i++)
	{
		vec.push_back(rand() % 100 + 1);
	}
	int size = vec.size();
	for(int i = 0;i<size;i++)
	{
		cout << vec[i] << " ";
	}
	cout << endl;

	//把vec容器所有偶数删除
	vector<int>::iterator it = vec.begin();
	while (it != vec.end())
	{
		if (*it % 2 == 0)
		{
			it = vec.erase(it);
		}
		else
		{
			it++;
		}
	}
	for (vector<int>::iterator it = vec.begin(); it != vec.end(); it++)
	{
		cout << *it << " ";
	}
	cout << endl;
	//把vec容器所有奇数都添加一个小于奇数1的偶数
	for (it = vec.begin(); it != vec.end(); it++)
	{
		if (*it % 2 == 1)
		{
			it = vec.insert(it, *it - 1);
			it++;
		}
	}
	
	for (int val : vec)
	{
		cout << val << " ";
	}
	cout << endl;

	return 0;
}



#endif


#if 0
#include<iostream>
#include<deque>
#include<list>
using namespace std;

/*
* deque双端队列容器
* 底层数据结构:动态开辟二维数组，一维数组从2开始，以2倍的方式进行扩容，每次扩容之后
* 原来第二位数组，从新的第一位数组下标oldsize/2开始存放，上下都预留相同空行，
* 方便deque首尾元素添加
*
* deque<int> deq;
* 增加:
* deq.push_back(20); o(1)
* deq.push_front(20);
* deq.insert(it,20) o(n)
* 
* 删除:
* deq.pop_back(); o(1)
* deq.pop_front();o(1)
* deq.erase(it); o(n)
* 
* 查询搜索:
* iterator
* find
* 
* list:链表容器
* 底层数据结构：双向循环链表 pre data next
* list<int> mylist;
* 增加:
* mylist.push_back(20); o(1)
* mylist.push_front(20);
* mylist.insert(it,20) o(1)
* 
* 删除:
* mylist.pop_back(); o(1)
* mylist.pop_front();o(1)
* mylist.erase(it); o(1)
* 
* 查询搜索:
* iterator o(n)
* find
* 
* deque和list比vector容器多出来的增加删除函数接口:
* push_front和pop_front
* deque resize这个内存扩容为什么地址不变？
* 
*/

/*
* vector和deque之间区别？
* 
* vector：动态数组，连续内存，2倍式扩容，1,2,4,8,16,32, reserve 扩容内存
* deque: 动态开辟二维数组空间，第一维数组进行2倍扩容，第二维固定长度数组空间。
* 分段连续，
* 区别：
* 1.底层数据结构
* 2.前后插入删除元素时间复杂度：中间末尾都是O(1)头插入vector是O(n)deque是O(1)
* 3.对内存的使用效率:vector需要内存空间必须是连续的，deque对内存使用效率更高
* 4.中间进行insert和erase，vector和deque它们效率谁更好点?
*  vector更方便移动点，因为vector是连续的，deque是分段连续，所以在deque中间插入或者删除元素
*  造成元素移动时比vector要慢
* 
* vector和list之间区别？
* 1.底层数据结构:数组 双向循环链表
* 2.插入删除元素时间复杂度：vector是O(n) list O(1)
* 3.随机访问：vector是O(1) list O(n)
* 
*/

#include<iostream>
#include<deque>
#include<list>
using namespace std;

int main()
{
	deque<int> de;
	list<int> ls;
	for (int i = 0; i < 200; i++)
	{
		de.push_back(1);
	}


#if 0 
	int size = de.size();
	for (int i = 0; i < size; i++)
	{
		cout << de[i] << " ";
	}
	cout << endl;

	deque<int>::iterator it = de.begin();
	while (it != de.end())
	{
		if (*it % 2 == 0)
		{
			it = de.erase(it);
		}
		else
			it++;
	}
	for (int val : de)
	{
		cout << val << " ";
	}
	cout << endl;

	for (it = de.begin(); it != de.end(); it++)
	{
		if (*it % 2 == 1)
		{
			it = de.insert(it,*it - 1);
			it++;
		}
	}

	for (it = de.begin(); it != de.end(); it++)
	{
		cout << *it << " ";
	}
	cout << endl;
#endif

	return 0;
}
#endif


#if 0
/*
* 关联容器
* 无序关联容器  ->  链式哈希表   增删查O(1)
* set:集合 key  map:映射表{key,value}
* unordered_set 单重集合			无序不可重复
* unordered_multiset 多重集合	无序可重复
* unordered_map 单重映射表		无序不可重key
* unordered_multimap 多重映射表	无序可重key
*/

#include<unordered_set>
#include<unordered_map>


int main()
{

#if 0
	unordered_set<int> set1;//单重无序集合:key不会重复且无序
	for (int i = 0; i < 50; i++)
	{
		set1.insert(rand() % 20 + 1);
	}
	cout << set1.size() << endl;//18 
	cout << set1.count(15) << endl;//15 只有1个

	for (int i = 0; i < 50; i++)
	{
		set1.insert(i);
	}
	unordered_set<int>::iterator it = set1.begin();
	for (; it != set1.end(); it++)
	{
		cout << *it << " ";
	}
	cout << endl;
	
	set1.erase(20);//删除元素

	for (it = set1.begin(); it != set1.end(); it++)
	{
		cout << *it << " ";
	}
	cout << endl;

	it = set1.begin();
	while (it != set1.end())
	{
		if (*it % 2 == 0)
		{
			it = set1.erase(it);
		}
		else
		{
			it++;
		}
	}
	for (it = set1.begin(); it != set1.end(); it++)
	{
		cout << *it << " ";
	}
	cout << endl;


	it = set1.find(11);
	if (it != set1.end())
	{
		set1.insert(it, 2);
	}

	for (it = set1.begin(); it != set1.end(); it++)
	{
		if (*it % 2 == 1)
		{
			set1.insert(it, *it + 1);
		}
	}

	for (it = set1.begin(); it != set1.end(); it++)
	{
		cout << *it << " ";
	}
	cout << endl;
#endif
	//处理海量数据查重；去重时候
	const int ARR_LEN = 20;
	int arr[ARR_LEN] = { 0 };
	for (int i = 0; i < ARR_LEN; i++)
	{
		arr[i] = rand() % 20 + 1;
	}

	//unordered_multiset<int> set1;
	unordered_multimap<int, int> mp1;
	for (int v : arr)
	{
		mp1.insert({ v,v });
	}

	for (unordered_multimap<int, int>::iterator it = mp1.begin(); it != mp1.end(); it++)
	{
		cout << it->first << "," << it->second << endl;
	}
	cout << endl;


#if 0
	unordered_map<int, int> mp1;
	for (int i = 0; i < ARR_LEN; i++)
	{
		mp1[arr[i]]++;
	}

	for (int v : arr)
	{
		auto it = mp1.find(v);
		if (it == mp1.end())
			mp1.insert({ v,1 });
		else
			it->second++;
	}

	for (const pair<int, int>& p : mp1)
	{
		if (p.second > 1)
		{
			cout << p.first << "," << p.second << endl;
		}
	}
	cout << endl;


	

	/*
	* [key,value]
	* struct pair
	* {
	* first;
	* second;
	* };
	* map的operator[]运算符重载
	* 1.查询
	* 2.如果key不存在，他会插入一堆数据[key,string()]
	*/
	unordered_map<int, string> mp;
	mp.insert(make_pair(1000,"张三"));
	mp.insert({ 1001, "李四" });
	mp.insert({ 1002, "王五" });
	
	mp.insert(make_pair(1000, "王凯"));//first相同插不进 

	for (unordered_map<int, string>::iterator it = mp.begin(); it != mp.end();it++)
	{
		cout << it->first << "," << it->second << endl;
	}
	cout  << endl;
#endif
	return 0;
}
#endif

#if 0

#include<set>
#include<map>
#include<iostream>
using namespace std;

class Student
{
private:
	string _name;
	int _id;
	friend ostream& operator <<(ostream& os, const Student& st);
public:
	Student(int id=0, string name="") :_name(name), _id(id) {}
	bool operator<(const Student& st) const
	{
		return _id < st._id;
	}
};

ostream& operator <<(ostream& os, const Student& st)
{
	os << "id:" << st._id << ",name:" << st._name << endl;
	return os;
}

int main()
{
	//set有重复后面就不会加入insert进来id:1000,name:李广 id:1010, name : 张雯
	//multiset重复后面也会加入id:1000,name:李广 id:1000, name : 张三 id : 1010, name : 张雯 id : 1010, name : 李四
	multiset<Student> set1;
	set1.insert(Student(1010, "张雯"));
	set1.insert(Student(1000, "李广"));
	set1.insert(Student(1000, "张三"));
	set1.insert(Student(1010, "李四"));

	for (auto it = set1.begin(); it != set1.end(); it++)
	{
		cout << *it;
	}
	cout << "--------------------------------" << endl;
	//map<int, Student> stuMap;//map排序是根据key排序 这个不需要
	//stuMap.insert({ 1010,Student(1010, "张雯") });
	//stuMap.insert({1000, Student(1000, "李广")});
	//stuMap.insert({ 1020, Student(1020, "张三") });
	//stuMap.insert({ 1030, Student(1030, "李四") });
	map<Student,int> stuMap;//这个就必须要operator <
	stuMap.insert({ Student(1010, "张雯"),1010 });
	stuMap.insert({ Student(1000, "李广"),1000});
	stuMap.insert({ Student(1020, "张三"),1020 });
	stuMap.insert({ Student(1030, "李四"),1030 });


	for (auto it = stuMap.begin(); it != stuMap.end(); it++)
	{
		cout << it->second << "," << it->first;
	}
	cout << stuMap[Student(1010, "张雯")];//必须有默认构造 map 没有key=1040时候会自动{1040,Student{}}
	return 0;
}
#endif


#if 0
//iterator:普通正向迭代器
//const_iterator: 常量正向迭代器  只能读 不能写
//reverse_iterator：普通反向迭代器
//const_reverse_iterator:常量反向迭代器
#include<iostream>
#include<vector>
using namespace std;


int main()
{
	vector<int> vec;
	for (int i = 0; i < 20; i++)
	{
		vec.push_back(rand() % 100);
	}

	vector<int>::const_iterator it = vec.begin();
	for (; it != vec.end(); it++)
	{
		cout << *it << " ";
	}
	cout << endl;


	//rbegin():返回最后一个元素的反向迭代器
	//rend():返回首元素前驱位置的迭代器表示
	vector<int>::const_reverse_iterator rit = vec.rbegin();
	for (; rit != vec.rend(); rit++)
	{
		cout << *rit << " ";
	}
	cout << endl;

	return 0;
}


#endif


#if 0
/*
* 函数对象 =>  C语言函数指针
* 
*/

//使用c的函数指针解决方案
template<typename T>
bool mygreater(T a, T b)
{
	return a > b;
}

template<typename T>
bool myless(T a, T b)
{
	return a < b;
}

/*1.通过函数对象调用operator(), 可以省略函数调用开销，比通过函数指针调用函数(不能够inline内联调用)效率高
* 2.因为函数对象是类生成的，所以可以添加相关成员变量，记录函数对象使用时更多信息
*/
template<typename T>
class mygreaterclass
{
public:
	bool operator()(T a, T b)
	{
		return a > b;
	}
};

template<typename T>
class mylessclass
{
public:
	bool operator()(T a, T b)
	{
		return a < b;
	}
};


//C++库函数模板
template<typename T,typename Compare>
bool compare(T a, T b,Compare comp)
{
	return comp(a,b);//通过函数指针调用函数，是没有办法内联的，效率很低，因为有函数调用开销
}

#if 0
int main()
{
	//这比的是大于比较 要是小于还得重写
	cout << compare(10, 20, mygreater<int>) << endl;
	cout << compare('a', 'i',myless<char>) << endl;
	cout << compare(10, 20, mygreaterclass<int>()) << endl;//函数对象
	cout << compare('a', 'i', mylessclass<char>()) << endl;
	return 0;
}
#endif

#include<iostream>
#include<vector>
#include<queue>
#include<set>

int main()
{
	priority_queue<int> que1;//大根堆队列
	for (int i = 0; i < 20; i++)
	{
		que1.push(rand() % 100);
	}
	while (!que1.empty())
	{
		cout << que1.top() << " ";
		que1.pop();
	}
	cout << endl;
	
	//小根堆
	//<=>typedef priority_queue<int, vector<int>, greater<int>> Minheap;
	using Minheap = priority_queue<int, vector<int>, greater<int>>; 
	Minheap que2;
	for (int i = 0; i < 20; i++)
	{
		que2.push(rand() % 100);
	}
	while (!que2.empty())
	{
		cout << que2.top() << " ";
		que2.pop();
	}
	cout << endl;

	set<int> set1;
	for (int i = 0; i < 20; i++)
	{
		set1.insert(rand() % 100);
	}

	for (int v : set1)
	{
		cout << v << " ";
	}
	cout << endl;

	set<int,greater<int>> set2;
	for (int i = 0; i < 20; i++)
	{
		set2.insert(rand() % 100);
	}

	for (int v : set2)
	{
		cout << v << " ";
	}
	cout << endl;

	return 0;
}



#endif

#if 0
/*
* 泛型算法 = template + iterator + 函数对象
* 特点一：泛型算法参数接收的都是迭代器
* 特点二：泛型算法参数还可以接收函数对象（c函数指针）
* sort，find，find_if，binnary_search，for_each
* 
* 绑定器+二元函数对象 => 一元函数对象
* bind1st：把二元函数对象的operator()的第一个形参绑定起来
* bind2nd: 把二元函数对象的operator()的第二个形参绑定起来
*/

#include<iostream>
#include<functional>
#include<algorithm>
#include<vector>
using namespace std;


int main()
{
	int arr[] = {12,4,78,9,21,43,56,52,42,31};
	vector<int> vec(arr, arr + sizeof(arr)/ sizeof(arr[0]));
	for (int v : vec)
	{
		cout << v << " ";
	}
	cout << endl;

	sort(vec.begin(),vec.end());
	for (int v : vec)
	{
		cout << v << " ";
	}
	cout << endl;

	bool ok = binary_search(vec.begin(),vec.end(),21);
	if (ok)
	{
		cout << "21存在" << endl;
	}

	sort(vec.begin(), vec.end(),greater<int>());
	for (int v : vec)
	{
		cout << v << " ";
	}
	cout << endl;

	auto it = find(vec.begin(), vec.end(), 21);
	if (it != vec.end())
	{
		cout << it - vec.begin() << endl;
	}

	//78 56 52 43 42 31 21 12 9 4 将48插入52 43之间 找到第一个小于48的数
	//find_if需要的是一个一元函数对象 greater a > b ; less a < b
	//auto it1 = find_if(vec.begin(), vec.end(), bind1st(greater<int>(),48));
	//vec.insert(it1, 48);

	//auto it1 = find_if(vec.begin(), vec.end(), bind2nd(less<int>(), 48));
	//vec.insert(it1, 48);

	auto it1 = find_if(vec.begin(), vec.end(), [](int a)->bool { return a < 48; });
	vec.insert(it1,48);

	for (int v : vec)
	{
		cout << v << " ";
	}
	cout << endl;

	//for_each可以遍历容器所有元素，可以自行添加合适的函数对象对容器进行过滤
	for_each(vec.begin(), vec.end(), [](int val)->void
		{
			if(val % 2 == 0)
				cout << val << " ";
		});
	cout << endl;


	return 0;
}

#endif


#if 0

/*
* 标准容器-容器适配器
* 怎么理解适配器？
* 1.适配器底层没有自己的数据结构，他是另一个容器的封装，它的方法全部由底层依赖的容器实现
* 2.没有实现自己的迭代器
* 
* template<typename T,typename Container = deque<T>>
* class Stack
* {
* public:
* void push(const T& val) { con.push_back(val); }
* void pop() { con.pop_back(); }
* T top() const { return con.back(); }
* private:
* Container con;
* };
* 
* stack:push 入栈  pop出栈  top栈顶元素   empty判断栈空  size元素个数
* queue:push 入队  pop出队  front队头元素  back队尾元素 empty判断队空  size元素个数
* priority_queue: push 入队  pop出队  top队顶元素 empty判断队空  size元素个数 默认：大根堆
* 
* stack、queue为什么依赖deque不依赖vector?
* 1.vector初始内存使用效率太低，vector 0-1-2-4-8-16-32要不断扩容，但是deque有1024个数组空间不需要一开始扩容操作
* 2.对于queue来说，需要为不插入队头删除，deque的话是O(1)但是vector的话，尾部插入是O(1)头部的话是O(n)出队效率低
* 3.vector需要大片连续内存，deque只需分段内存，需要储存大量数据时，显然deque内存利用率更好些
* 
* priority_queue为什么依赖vector？
* 底层默认是大根堆结构，在一个内存连续的数组上构建一个大根堆或者小跟堆 大根堆下标关系
*/
#include<stack>
#include<queue>
#include<iostream>
using namespace std;


int main()
{
	//push 入栈  pop出栈  top栈顶元素   empty判断栈空  size元素个数
 	stack<int> s1;
	for (int i = 0; i < 20; i++)
	{
		s1.push(rand() % 100 + 1);
	}
	cout << s1.size() << endl;
	while (!s1.empty())
	{
		cout << s1.top() << " ";
		s1.pop();
	}
	cout << endl;

	cout << "-------------------------------" << endl;
	queue<int> que;
	for (int i = 0; i < 20; i++)
	{
		que.push(rand() % 100 + 1);
	}
	while (!que.empty())
	{
		cout << que.front() << " ";
		que.pop();
	}
	cout << endl;

	cout << "-------------------------------" << endl;
	priority_queue<int> que1;//大端队列
	for (int i = 0; i < 20; i++)
	{
		que1.push(rand() % 100 + 1);
	}
	while (!que1.empty())
	{
		cout << que1.top() << " ";
		que1.pop();
	}
	cout << endl;

	cout << "-------------------------------" << endl;
	priority_queue<int,vector<int>,greater<int>> que2;//小端队列
	for (int i = 0; i < 20; i++)
	{
		que2.push(rand() % 100 + 1);
	}
	while (!que2.empty())
	{
		cout << que2.top() << " ";
		que2.pop();
	}
	cout << endl;


	return  0;
}
#endif