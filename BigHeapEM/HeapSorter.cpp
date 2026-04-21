#include "HeapSorter.h"

HeapSorter::HeapSorter() : array(nullptr), n(0) {

}

HeapSorter::HeapSorter(const int* data, std::size_t size) :
	array(nullptr), n(0)	{
	
	setData(data, size);
}

HeapSorter& HeapSorter::operator = (HeapSorter&& other) noexcept {
	if (this != &other) {
		delete[] array;
		array = other.array;
		n = other.n;
		other.array = nullptr;
		other.n = 0;
	}
	return *this;
}

HeapSorter::~HeapSorter()
{
	delete[] array;
}

void HeapSorter::setData(const int* data, std::size_t size)
{
	delete[] array;
	if (size == 0) {
		array = nullptr;
		n = 0;
		return;
	}
	array = new int[size];
	for (std::size_t i = 0; i < size; ++i) {
		array[i] = data[i];
	}
	n = size;
}

void HeapSorter::swap(std::size_t i, std::size_t j)
{
	int tmp = array[i];
	array[i] = array[j];
	array[j] = tmp;
}

void HeapSorter::heapify(std::size_t heapSize, std::size_t i, bool ascending)
{
	int largestOrSmallest = static_cast<int>(i);
	int left = static_cast<int>(2 * i + 1);
	int right = static_cast<int>(2 * i + 2);

	if (ascending) {
		//max-heap
		if (static_cast<std::size_t>(left) < heapSize && array[left] > array[largestOrSmallest]) {
			largestOrSmallest = left;
		}
		if (static_cast<std::size_t>(right) < heapSize && array[right] > array[largestOrSmallest]) {
			largestOrSmallest = right;
		}
	}
	else {
		//min-heap
		if (static_cast<std::size_t>(left) < heapSize && array[left] < array[largestOrSmallest]) {
			largestOrSmallest = left;
		}
		if (static_cast<std::size_t>(right) < heapSize && array[right] < array[largestOrSmallest]) {
			largestOrSmallest = right;
		}
	}

	if (largestOrSmallest != static_cast<int>(i)) {
		swap(static_cast<std::size_t>(i), static_cast<std::size_t>(largestOrSmallest));
		heapify(heapSize, static_cast<std::size_t>(largestOrSmallest), ascending);
	}
}

void HeapSorter::sort(bool ascending) {
	if (n <= 1 || array == nullptr) return;

	//build-heap, max for ascending, min for descending
	for (int i = static_cast<int>(n / 2) - 1; i >= 0; --i) {
		heapify(n, static_cast<std::size_t>(i), ascending);
	}

	//extract from heap
	for (std::size_t end = n - 1; end > 0; --end) {
		//move root to end
		swap(0, end);
		//call heapify on reduced heap
		heapify(end, 0, ascending);
	}
}

void HeapSorter::sortAscending()
{
	sort(true);
}

void HeapSorter::sortDescending()
{
	sort(false);
}

std::size_t HeapSorter::getSize() const
{
	return n;
}

const int* HeapSorter::getData() const
{
	return array;
}

void HeapSorter::print(std::ostream& outstream) const
{
	for (std::size_t i = 0; i < n; ++i) {
		outstream << array[i];
		if (i + 1 < n) outstream << ' ';
	}
	outstream << '\n';
}

int* HeapSorter::releaseData()
{
	int* tmp = array;
	array = nullptr;
	n = 0;
	return tmp;
}