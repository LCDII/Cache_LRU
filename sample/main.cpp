#include"CacheLRU.h"


int main()
{
	CacheLRU<string, int> cache(4);
	cache.set("A", 1);
	cout << cache << endl;
	cache.set("B", 2);
	cout << cache << endl;
	cache.set("C", 3);
	cout << cache << endl;
	cache.set("D", 4);
	cout << cache<<endl;
	cache.set("E", 5);
	cout << cache << endl;
	try
	{
		cache.get("B");
	}
	catch (...)
	{
		cout << "Error: not found";
	}
	cout << cache << endl;
}