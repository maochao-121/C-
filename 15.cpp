//#pragma warning(disable: 4996)
//#include<iostream>
//#include<atltime.h>
//using namespace std;
//
//class String
//{
//private:
//	char* m_data;
//public:
//	String(const char* data = nullptr);
//	String(const String& data);
//	String& operator= (const String& data);
//	~String();
//	friend ostream& operator<< (ostream& os, const String& data);
//};
//
//ostream& operator<< (ostream& os,const String& data)
//{
//	os << data.m_data;
//	return os;
//}
//
//这里为什么要在data == nullptr时候 要给m_data一个空间 存放'\0'
//是为了后面不用一直去判断这个data是不是空，保证m_data始终有空间
//指针指向nullptr时候，strlen会报错因为这是在不可访问区
//const char* p = "\0"; strlen(p) = 0;这个可以运行
//String::String(const char* data)
//{
//	if (data)
//	{
//		m_data = new char[strlen(data) + 1];
//		strcpy(m_data, data);
//	}
//	else
//	{
//		m_data = new char[1];
//		m_data[0] = '\0';
//	}
//}
//
//String::String(const String& data)
//{
//	m_data = new char[strlen(data.m_data) + 1];
//	strcpy(m_data, data.m_data);
//}
//
//String& String::operator=(const String& data)
//{
//	if (this == &data)
//		return *this;
//	delete[] m_data;
//	m_data = new char[strlen(data.m_data) + 1];
//	strcpy(m_data, data.m_data);
//	return *this;
//}
//
//String::~String()
//{
//	delete[] m_data;
//	m_data = nullptr;
//}
//
//int main()
//{
//	String s;
//	String s1("123");
//	s = s1;
//	String s2(s1);
//	cout << s <<" "<< s2 << endl;
//	return 0;
//}