#pragma once
#include "IHistogramBuilder.h"
#include <vector>
#include "Bin.h"
#include "Person.h"

using namespace std;

class VectorBuilder : public IHistogramBuilder {
private:
	vector<Bin> bins;
	int bin_width;

	Bin* findBin(int age) {
		if (!isAgeInRange(age)) { return nullptr; }

		for (size_t i = 0; i < bins.size(); i++) {
			incrementComparisonCount();  
			if (bins[i].contains(age)) {
				return &bins[i];  
			}
		}
		return nullptr;  
	}
	
public:
	VectorBuilder(int min_age, int max_age, int bin_count) : IHistogramBuilder(min_age, max_age, bin_count), bin_width(0) {
		bin_width = calculateBinWidth();

		int start, end;
		for (int i = 0; i < bin_count; i++) {
			start = min_age + i * bin_width;
			end = (start + bin_width - 1 > max_age) ? max_age : start + bin_width - 1;
			bins.emplace_back(start, end, 0);
		}
	}

	void build(const vector<Person>& people) {
		for (auto& bin : bins) {
			bin.resetCount();
		}
		resetComparisonCount();

		for (auto& person : people) {
			int age = person.getAge();
			Bin* bin = findBin(age);
			if (bin) {
				bin->increment();
			}
		}
	}

	map<int, Bin> getResult() const {
		map<int, Bin> result;
		for (size_t i = 0; i < bins.size(); ++i) {
			result[static_cast<int>(i)] = bins[i];
		}
		return result;
	}

	string getName() const {
		return "Vector Sequential Search";
	}
};