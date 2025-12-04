#pragma once
#include "IHistogramBuilder.h"
#include "BinaryTree.h"
#include "Bin.h"
#include "Person.h"

using namespace std;

class TreeBuilder : public IHistogramBuilder {
private:
	BinarySearchTree<int, Bin> tree;
	int bin_width;
public:
    TreeBuilder(int min_age, int max_age, int bin_count)
        : IHistogramBuilder(min_age, max_age, bin_count), bin_width(0) {

        bin_width = calculateBinWidth();

        for (int i = 0; i < bin_count; ++i) {
            int start = min_age + i * bin_width;
            int end = min(start + bin_width- 1, max_age);
            tree.insert(i, Bin(start, end, 0));
        }
    }
    void build(const vector<Person>& people) override {
        tree.resetComparisonCount();

        for (auto& person : people) {
            int age = person.getAge();
            if (!isAgeInRange(age)) continue;

            int bin_index = (age - min_age) / bin_width;
            Bin* bin = tree.find(bin_index);
            if (bin) {
                bin->increment();
            }
        }
    }

    map<int, Bin> getResult()const {
        map<int, Bin> result;
        auto items = tree.getAll();
        for (const auto& [key, bin] : items) {
            result[key] = bin;
        }
        return result;
    }
    
    string getName() const {
        return "Binary Search Tree";
    }
    ~TreeBuilder() = default;
};