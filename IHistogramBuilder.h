#pragma once

#include <vector>
#include <map>
#include <string>
#include <stdexcept>

using namespace std;
class Person;
class Bin;

class IHistogramBuilder {
protected:
    int  min_age;
    int max_age;
    int bin_count;
    mutable size_t comparison_count = 0; 

public:
    IHistogramBuilder(int min_age, int max_age, int bin_count)
        :  min_age(min_age), max_age(min_age), bin_count(bin_count) {
        if (bin_count <= 0) throw invalid_argument("bin_count must be positive");
        if (min_age > max_age) throw invalid_argument("min_age > max_age");
    }

    virtual ~IHistogramBuilder() = default;

    IHistogramBuilder(const IHistogramBuilder&) = delete;
    IHistogramBuilder& operator=(const IHistogramBuilder&) = delete;

    virtual void build(const vector<Person>& people) = 0;
    virtual map<int, Bin> getResult() const = 0;
    virtual string getName() const = 0;

    virtual size_t getComparisonCount() const { return comparison_count; }
    virtual void resetComparisonCount() { comparison_count = 0; }

    int getMinAge() const { return  min_age; }
    int getMaxAge() const { return max_age; }
    int getBinCount() const { return bin_count; }
    virtual int calculateBinWidth() const {
        return (max_age -  min_age + bin_count - 1) / bin_count; 
    }

protected:
    void incrementComparisonCount() const { ++comparison_count; }
    bool isAgeInRange(int age) const { return age >=  min_age && age <= max_age; }
};