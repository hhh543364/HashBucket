#include<iostream>
#include<vector>
using namespace std;
template<class K,class V>
struct HashNode {
	HashNode<K,V>* next;
	pair<K,V> data;
	HashNode(const pair<K,V>& _data)
		:data(_data)
		,next(nullptr)
	{ }
};
template<class K>
struct HashFunc
{
	size_t operator()(const K& key)const
	{
		return size_t(key);
	}
};
template<>
struct HashFunc<string> {
	size_t operator()(const string& key)const
	{
		size_t hash = 0;
		for (auto c : key)
		{
			hash *= 131;
			hash += c;
		}
		return hash;
	}
};
template<class K,class V,class Hash=HashFunc<K>>
class HashBucket {
	typedef HashNode<K,V> Node;
public:
	HashBucket()
		:size(0)
	{
		_table.resize(_stl_hash_next_size(0));
	}
	~HashBucket()
	{
		for (int i = 0; i < _table.size(); ++i)
		{
			Node* cur = _table[i];
			while (cur)
			{
				Node* next = cur->next;
				delete _table[i];
				cur=next;
			}
			_table[i] = nullptr;
		}
	}
	bool Insert(const pair<K,V>& _data)
	{
		if (find(_data.first))return false;
		if (_table.size() == size)
		{
			vector<Node*> newnode(_stl_hash_next_size(_table.size()),nullptr);
			for (int i = 0; i < _table.size(); ++i)
			{
				Node* cur = _table[i];
				while (cur)
				{
					Node* next = cur->next;
					size_t index = Hash()(cur->data.first) % newnode.size();
					cur->next = newnode[index];
					newnode[index] = cur;
					cur = next;
				}
				_table[i] = nullptr;
			}
			_table.swap(newnode);
		}
		size_t index = Hash()(_data.first) % _table.size();
		Node* newnode = new Node(_data);
		newnode->next = _table[index];
		_table[index] = newnode;
		++size;
		return true;
	}
	Node* Find(const K& key)
	{
		size_t index = Hash()(key) % _table.size();
		Node* cur = _table[index];
		while (cur)
		{
			if (cur->data.first = key)
				return cur;
			else cur = cur->next;
		}
		return nullptr;
	}
	bool Erase(const K& key)
	{
		size_t index = Hash()(key) % _table.size();
		Node* cur = _table[index];
		Node* prev = nullptr;
		while (cur)
		{
			if (cur->data.first == key)
			{
				if (prev == nullptr)
				{
					_table[index] = cur->next;
				}
				else
				{
					prev->next = cur->next;
				}
				delete cur;
				--size;
				return true;
			}
			else
			{
				prev = cur;
				cur = cur->next;
			}
		}
		return false;
	}
	inline unsigned long _stl_hash_next_size(unsigned long n)
	{
		static const unsigned long __stl_hash_size = 28;
		static const unsigned long __stl_hash_primes[__stl_hash_size]=
		{
			53ul, 97ul, 193ul, 389ul, 769ul,
			1543ul, 3079ul, 6151ul, 12289ul, 24593ul,
			49157ul, 98317ul, 196613ul, 393241ul, 786433ul,
			1572869ul, 3145739ul, 6291469ul, 12582917ul, 25165843ul,
			50331653ul, 100663319ul, 201326611ul, 402653189ul, 805306457ul,
			1610612741ul, 3221225473ul, 4294967291ul
		};
		for (int i = 0; i < __stl_hash_size; ++i)
		{
			if (__stl_hash_primes[i] > n)return __stl_hash_primes[i];
		}
		return __stl_hash_primes[__stl_hash_size - 1];
	}
private:
	vector<Node*> _table;
	size_t size = 0;
};