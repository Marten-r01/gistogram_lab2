#pragma once
#include <vector>
#include <string>
#include <random>
#include <sstream>     // Для парсинга CSV
#include <fstream>     // Для чтения файлов
#include <stdexcept>
#include "Person.h"

using namespace std;
class DataGenerate {
private:
	mt19937 rng;
	bool is_seeded = false;
	void initRng() {
		if (!is_seeded) {
			rng.seed(random_device{}());
			is_seeded = true; 
		}
	}
public:
	vector<Person> generateUniform(size_t count_people, int min_age, int max_age) {
		if (min_age > max_age) {
			throw invalid_argument("min_age>max_age");
		}

		initRng();
		vector<Person> result;
		result.reserve(count_people);
		uniform_int_distribution<int> dist(min_age, max_age);

		for (size_t i = 0; i < count_people; i++) {
			int age = dist(rng);  

			string name = "Person_" + to_string(i);

			result.emplace_back(name, age);
		}

		return result;
	}
	
	vector<Person> generteNormal(size_t count, double mean, double dev) {
		initRng();

		vector<Person> result;
		result.reserve(count);

		normal_distribution<double> dist(mean,dev);

		for (size_t i = 0; i < count; i++) {
			int age;

			do {
				age = static_cast<int>(round(dist(rng)));
			} while (age < 0 || age > 120);

			result.emplace_back("Person_" + to_string(i), age);
		}

		return result;
	
	}

	vector<Person> generateExtreme(size_t count, int min_age, int max_age) {
		initRng();

		vector<Person> result;
		result.reserve(count);

		int low_end = min_age + (max_age - min_age) * 0.2;  
		int high_start = max_age - (max_age - min_age) * 0.2;

		uniform_int_distribution<int> dist_low(min_age, low_end);
		uniform_int_distribution<int> dist_high(high_start, max_age);
		uniform_int_distribution<int> dist_mid(low_end + 1, high_start - 1);

		for (size_t i = 0; i < count; i++) {
			int age;

			if (i % 5 == 0) { 
				age = dist_mid(rng);
			}
			else { 
				age = (i % 2 == 0) ? dist_low(rng) : dist_high(rng);
			}

			result.emplace_back("Person_" + to_string(i), age);
		}

		return result;
	}

	vector<Person> loadFromCSV(const string& filename){
		vector<Person> result;
		ifstream file(filename);

		if (!file.is_open()) {
			throw runtime_error("Cannot open file: " + filename);
		}

		string line;
		getline(file, line); 

		size_t i = 0;
		while (getline(file, line)) {
			stringstream ss(line);
			string name;
			string age_str;

			getline(ss, name, ',');
			getline(ss, age_str);

			int age = stoi(age_str);

			result.emplace_back(name, age);
			i++;
		}

		return result;
	}

	void setSeed(unsigned int seed){
		rng.seed(seed);      
		is_seeded = true;
	}

};