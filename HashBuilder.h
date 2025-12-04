#pragma once
#include "HashTable.h"
#include "IHistogramBuilder.h"
#include "Bin.h"
#include "Person.h"

using namespace std;

class HashBuilder : IHistogramBuilder {
private:
	int bin_width;
	HashTable<int, Bin> hash_table;
public:
	HashBuilder(int min_age, int max_age, int bin_count) : IHistogramBuilder(min_age, max_age, bin_count), bin_width(0)
	{
		bin_width = calculateBinWidth();
	}

	void build(const vector<Person>& people) {
		hash_table.clear();
		for(const auto& person : people)
	}
};