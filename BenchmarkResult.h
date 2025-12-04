#pragma once
#include <string>
#include <map>
#include <sstream>
#include <iomanip>
#include "Bin.h"

struct BenchmarkResult {
	long long vector_time_ns = 0;
	long long tree_time_ns = 0;
	long long hash_time_ns = 0;

	size_t vector_comparisons = 0;
	size_t tree_comparisons = 0;
	size_t hash_comparisons = 0;

	size_t vector_memory = 0;
	size_t tree_memory = 0;
	size_t hash_memory = 0;

	double hash_load_factor = 0.0;
	size_t hash_bucket_count = 0;

	size_t dataset_size = 0;
	int min_age = 0;
	int max_age = 0;
	int bin_count = 0;

	std::map<int, Bin> vector_histogram;
	std::map<int, Bin> tree_histogram;
	std::map<int, Bin> hash_histogram;

	void reset(){
		vector_time_ns = tree_time_ns = hash_time_ns = 0;
		vector_comparisons = tree_comparisons = hash_comparisons = 0;
		vector_memory = tree_memory = hash_memory = 0;
		hash_load_factor = 0.0;
		hash_bucket_count = 0;
		dataset_size = 0;
		vector_histogram.clear();
		tree_histogram.clear();
		hash_histogram.clear();
	}
	bool areHistogramsEqual() const {
		if (vector_histogram.size() != tree_histogram.size() ||
			vector_histogram.size() != hash_histogram.size()) {
			return false;
		}
		for (const auto& [key, bin] : vector_histogram) {
			auto it_tree = tree_histogram.find(key);
			auto it_hash = hash_histogram.find(key);

			if (it_tree == tree_histogram.end() || it_hash == hash_histogram.end()) {
				return false;
			}

			if (bin.getCount() != it_tree->second.getCount() ||
				bin.getCount() != it_hash->second.getCount()) {
				return false;
			}
		}
		return true;
	}
	std::string toCSV() const {
		std::stringstream ss;
		ss << "Algorithm,Time_ns,Comparisons,Memory,LoadFactor\n";
		ss << "Vector," << vector_time_ns << "," << vector_comparisons << "," << vector_memory << ",N/A\n";
		ss << "Tree," << tree_time_ns << "," << tree_comparisons << "," << tree_memory << ",N/A\n";
		ss << "Hash," << hash_time_ns << "," << hash_comparisons << "," << hash_memory << "," << hash_load_factor << "\n";
		return ss.str();
	}
	std::string toString() const {
		std::stringstream ss;
		ss << std::fixed << std::setprecision(3);
		ss << "=== Benchmark Results ===\n";
		ss << "Dataset: " << dataset_size << " people\n";
		ss << "Bins: " << bin_count << " [" << min_age << "-" << max_age << "]\n\n";
		ss << "Algorithm | Time (ms) | Comparisons | Memory (KB) | LoadFactor\n";
		ss << "----------|-----------|-------------|-------------|----------\n";

		auto ms_vec = vector_time_ns / 1'000'000.0;
		auto ms_tree = tree_time_ns / 1'000'000.0;
		auto ms_hash = hash_time_ns / 1'000'000.0;

		ss << "Vector   | " << std::setw(9) << ms_vec
			<< " | " << std::setw(11) << vector_comparisons
			<< " | " << std::setw(11) << vector_memory / 1024
			<< " | N/A\n";
		ss << "Tree     | " << std::setw(9) << ms_tree
			<< " | " << std::setw(11) << tree_comparisons
			<< " | " << std::setw(11) << tree_memory / 1024
			<< " | N/A\n";
		ss << "Hash     | " << std::setw(9) << ms_hash
			<< " | " << std::setw(11) << hash_comparisons
			<< " | " << std::setw(11) << hash_memory / 1024
			<< " | " << hash_load_factor << "\n";

		return ss.str();
	}

};