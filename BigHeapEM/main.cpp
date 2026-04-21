#include "HeapSorter.h"
#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <cstdlib>


static void printUsage(const char* BigHeapEM) {
	std::cerr << "Usage: \n"
			<< " " << BigHeapEM << " [-a| -d] <input_file> <output_file>\n\n"
			<< "Options:\n"
			<< " -a		sort ascending (default)\n"
			<< " -d		sort descending \n"
			<< "If outputfile is provided, sorted output is written to that file only.\n"
			<< "without a specified output file, program will write to the console.";
}

int main(int argc, char* argv[]) {
	if (argc < 2) {
		printUsage(argv[0]);
		return EXIT_FAILURE;
	}
	
	bool ascending = true;
	int argIndex = 1;

	if (std::strcmp(argv[argIndex], "-a") == 0) {
		ascending = true;
		++argIndex;
	}
	else if (std::strcmp(argv[argIndex], "-d") == 0) {
		ascending = false;
		++argIndex;
	}

	if (argIndex >= argc) {
		std::cerr << "Error: missing input filename.\n";
		printUsage(argv[0]);
		return EXIT_FAILURE;
	}
	
	const char* inputFileName = argv[argIndex];
	const char* outputFileName = nullptr;
	if (argIndex + 1 < argc) {
		outputFileName = argv[argIndex + 1];
	}

	std::ifstream inFile(inputFileName);
	if (!inFile) {
		std::cerr << "Error: could not open input file '" << inputFileName << "'\n";
		return EXIT_FAILURE;
	}

	std::size_t count = 0;
	int temp;
	while (inFile >> temp) {
		++count;
	}
	inFile.close();

	if (count == 0) {
		std::cerr << "Warning: input file contains no integer.";
	}

	int* data = nullptr;
	if (count > 0) {
		data = new int[count];
		std::ifstream inFile2(inputFileName);
		if (!inFile2) {
			std::cerr << "Error: could not reopen input file '" << inputFileName << "'\n";
			delete[] data;
			return EXIT_FAILURE;
		}
		std::size_t idx = 0;
		while (inFile2 >> data[idx]) {
			++idx;
			if (idx >= count) break;
		}
		inFile2.close();
	}

	if (outputFileName == nullptr) {
		std::cout << "Input:";
		if (count == 0) {
			std::cout << " (empty)";
		}
		else {
			std::cout << ' ';
			for (std::size_t i = 0; i < count; ++i) {
				std::cout << data[i];
				if (i + 1 < count) std::cout << ' ';
			}
		}
		std::cout << '\n';
	}

	HeapSorter sorter;
	if (count > 0) sorter.setData(data, count);

	if (ascending) sorter.sortAscending();
	else sorter.sortDescending();

	if (outputFileName != nullptr) {
		std::ofstream outFile(outputFileName);
		if (!outFile) {
			std::cerr << "Error: could not open output file '" << outputFileName << "' for writing\n";
			delete[] data;
			return EXIT_FAILURE;
		}
		
		for (std::size_t i = 0; i < sorter.getSize(); ++i) {
			outFile << sorter.getData()[i];
			if (i + 1 < sorter.getSize()) outFile << ' ';
		}
		outFile << '\n';
		outFile.close();
	}
	else {
		std::cout << "Sorted:";
		if (sorter.getSize() == 0) {
			std::cout << " (empty)";
		}
		else {
			std::cout << ' ';
			for (std::size_t i = 0; i < sorter.getSize(); ++i) {
				std::cout << sorter.getData()[i];
				if (i + 1 < sorter.getSize()) std::cout << ' ';
			}
		}
		std::cout << '\n';
	}



	
	delete[] data;
	return 0;
}