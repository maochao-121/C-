#pragma warning(disable: 4996)
#include<iostream>
#include<atltime.h>
#include<vector>
using namespace std;

#if 0
int main()
{
	vector<int> vec;
	for (int i = 0; i < 20; i++)
	{
		vec.push_back(rand() % 100);
	}
	
	for(int val : vec)
	{
		cout << val << " ";
	}
	cout << endl;
	
	vector<int>::iterator it = vec.begin();

#if 0
	//把vec容器偶数全部删除 直接删除vec.erase(it);不管会报错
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

	for (int val : vec)
	{
		cout << val << " ";
	}
	cout << endl;
#endif

	//把vec容器偶数插入数
	for (; it != vec.end(); it++)
	{
		if (*it % 2 == 0)
		{
			it = vec.insert(it,*it + 1);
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

