#pragma once
#include <iostream>
using namespace std;

template <typename K, typename V>
class HashTable {
private:
	struct HashNode {
		V value;
		K key;
		HashNode* next;
		HashNode* prev;

		HashNode(V val, K ky, HashNode* nt = nullptr, HashNode* pr = nullptr) 
			: value(val), key(ky), next(nt), prev(pr) {}
	};
	HashNode** buckets;
	size_t buckets_count;
	size_t element_count = 0;
	static constexpr double MAX_LOAD_FACTOR = 0.7;

	size_t hashFunc(const K& key) const {
		return key % buckets_count;
	}
	double getLoadFactor() const {
		return static_cast<double>(element_count) / buckets_count;
	}
	void rehash() {
		size_t new_backet_count = buckets_count * 2;
		HashNode** new_buckets = new HashNode * [new_backet_count]();

		for(sizze_t i=0; i<buckets_count;i++){
			HashNode* cur = buckets[i];
			while(cur!=nullptr){
				HashNode* next = cur->next;
				size_t new_index = cur->key % new_backet_count;

				cur->next = new_buckets[new_index];
				cur->prev = nullptr;

				if (new_buckets[new_index] != nullptr){
					new_buckets[new_index]->prev = cur;
				}

				new_buckets[new_index] = cur;
				curr = next;  
			}
		}

		delete[] buckets;

		
		buckets = new_buckets;
		buckets_count = new_backet_count;

		delete[] new_buckets;
		new_backet_count = 0;

	}
public:
	HashTable():buckets_count(0), element_count(0){}
	HashTable(size_t bucket) :buckets_count(bucket), element_count(0) {
		buckets = new Node * [buckets_count]();
	}

	void insert(const K& key, const V& value) {
		if (getLoadFactor() > MAX_LOAD_FACTOR) {
			rehash();  
		}
		HashNode* new_node = new HashNode(key, value);
		size_t index = hashFunc(key);

		if (buckets[index] != nullptr) {
			buckets[index]->prev = new_node;
		}
		new_node->next = buckets[index];
		buckets[index] = new_node;

		++element_count;
	}

	V* find(const K& key) {
		size_t index = hashFunc(key);
		HashNode* cur = buckets[index];

		while (cur) {
			if (cur->key == key) return &(cur->value);
			cur = cur->next;
		}
		return nullptr;
	}
	bool contains(const K& key) const {
		return const_cast<HashTable<K, V>*>(this)->find(key) != nullptr;
	}

	void removeKey(const K& key) {
		size_t index = hashFunc(key);
		HashNode* current = buckets[index];

		while (current) {
			if (current->key == key) {
				// Разрываем связи
				if (current->prev) {
					current->prev->next = current->next;
				}
				else {
					// Это головной узел
					buckets[index] = current->next;
				}

				if (current->next) {
					current->next->prev = current->prev;
				}

				delete current;
				--element_count;
				return;  // Удален один элемент
			}
			current = current->next;
		}

	}

	void clear() {
		for (size_t i = 0; i < buckets_count; i++) {
			HashNode* cur = buckets[i];
			while (cur) {
				HashNode* del = cur;
				cur = cur->next;
				delete del;
			}
			buckets[i] = nullptr;
		}
		element_count = 0;

	}
	~HashTable() {
		clear();
		delete[] buckets;
	}
};