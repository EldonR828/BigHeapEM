#pragma once
#include <cstddef>
#include <iostream>
#include <stdexcept>

class HeapSorter
{
private: 
	int* array; //dynamically allocated array
	std::size_t n; //number of elements

	// Helper: heapify subtree rooted at index i for heap size heapSize.
	// If ascending == true, build a max-heap (so final result is ascending).
	// If ascending == false, build a min-heap (so final result is descending).
	void heapify(std::size_t heapSize, std::size_t i, bool ascending);

	//swap two elements in the array
	void swap(std::size_t i, std::size_t j);

public:
	//Constructor
	HeapSorter();

	//Destructor
	~HeapSorter();

	//Construct and Copy from external array
	HeapSorter(const int* data, std::size_t size);

	//Non-copyable to prevent accidental copies
	HeapSorter(const HeapSorter&) = delete;
	HeapSorter& operator = (HeapSorter&& other) noexcept;

	//adds data to our class's array // Setter
	void setData(const int* data, std::size_t size);

	//sorting
	void sortAscending();
	void sortDescending();
	void sort(bool ascending);

	//getters
	std::size_t getSize() const;
	const int* getData() const;

	//print method
	void print(std::ostream& outstream) const;

	//gives the class's array to the calling function and resets the array
	int* releaseData();

};

