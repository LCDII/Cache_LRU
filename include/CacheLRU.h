#pragma once
#include"LinkedList.h"
#include<unordered_map>

template<class Key, class Value>
class ICache
{
public:
	virtual ~ICache() = default;
	virtual void init(int maxSize) = 0;
	virtual Value get(Key key) = 0;
	virtual bool set(Key key, Value value) = 0;
	virtual int getSize() const = 0;
};


template<class Key, class Value>
class CacheLRU : public ICache<Key, Value>
{
	int maxSize;
	DoublyLinkedList<Key, Value> valueList;
	unordered_map<Key, Node<Key, Value>*> valueHashTable;
	bool evictOneEntry()
	{
		if (valueHashTable.empty())
			return false;
		Node<Key, Value>* n = valueList.pop_back();
		valueHashTable.erase(n->key);
		delete n;
		return true;
	}
public:
	CacheLRU() = default;
	CacheLRU(int maxSize)
	{
		this->maxSize = maxSize;
	}
	~CacheLRU() {
		clear();
	}
	void clear()
	{
		valueHashTable.clear();
		valueList.clear();
	}
	void init(int maxSize)
	{
		this->maxSize = maxSize;
		clear();
	}
	Value get(Key key)
	{
		try
		{
			Node<Key, Value>* n = valueHashTable.at(key);
			valueList.move_to_front(n);
			return n->value;
		}
		catch (...)
		{
			throw std::out_of_range("Not Found");
		}
	}
	bool set(Key key, Value value)
	{
		try
		{
			Node<Key, Value>*n = valueHashTable.at(key);
			n->value = value;
			valueList.move_to_front(n);
			return false; //cache-hit
		}
		catch (...)
		{
			if (getSize() >= maxSize)
				evictOneEntry();
			Node<Key, Value>* nn = valueList.push_front(key, value);
			valueHashTable[key] = nn;
			
			return true; //cache-miss
		}

	}
	int getSize() const
	{
		return valueList.getSize();
	}

	std::string toString() const {
		std::stringstream ss;
		ss << "CacheLRU[capacity=" << maxSize
			<< ", size=" << getSize()
			<< ", usage=" << getSize() << "/" << maxSize
			<< "]";

		if (getSize() > 0) {
			ss << "\nContents (most recent first):\n";

			ss << valueList.toString();
		}
		else {
			ss << "\n[Cache is empty]";
		}

		return ss.str();
	}

	friend ostream& operator<< (ostream& ostr, CacheLRU<Key, Value>& cache)
	{
		ostr << cache.toString();
		return ostr;
	}
};