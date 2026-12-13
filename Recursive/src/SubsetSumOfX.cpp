#include <fstream>
#include <iostream>
#include <istream>
#include <ostream>
#include <vector>

int SubsetSum(std::vector<int> &arr, int arrSize, int start, int target);

void PrintUsage(std::ostream &output, const char *programName) {
  output << "Usage: " << programName << " [input-file]\n";
  output << "Input format:\n";
  output << "  number-of-test-cases\n";
  output << "  array-size target\n";
  output << "  array values\n";
}

int main(int argc, char *argv[]) {
  if (argc > 2) {
    PrintUsage(std::cerr, argv[0]);
    return 1;
  }

  std::ifstream inputFile;
  std::istream *input = &std::cin;

  if (argc == 2) {
    inputFile.open(argv[1]);
    if (!inputFile) {
      std::cerr << "Could not open input file: " << argv[1] << "\n";
      return 1;
    }
    input = &inputFile;
  }

  int testCount;
  if (!(*input >> testCount) || testCount < 1) {
    std::cerr << "Invalid test count\n";
    PrintUsage(std::cerr, argv[0]);
    return 1;
  }

  for (int test = 1; test <= testCount; ++test) {
    int arrSize;
    int target;
    if (!(*input >> arrSize >> target) || arrSize < 0 || target < 0) {
      std::cerr << "Invalid input for test case " << test << "\n";
      return 1;
    }

    std::vector<int> arr(arrSize);
    for (int i = 0; i < arrSize; ++i) {
      if (!(*input >> arr[i]) || arr[i] < 0) {
        std::cerr << "Invalid array value for test case " << test << "\n";
        return 1;
      }
    }

    int result = SubsetSum(arr, arr.size(), 0, target);
    std::cout << "Test " << test << ": Result=" << result << "\n";
  }

  return 0;
}

int SubsetSum(std::vector<int> &arr, int arrSize, int start, int target) {
  // base case
  if (arrSize == 0 || start >= static_cast<int>(arr.size())) {
    if (target == 0) {
      return 1;
    } else {
      return 0;
    }
  }

  // recursive case
  int include = SubsetSum(arr, arrSize - 1, start + 1, target - arr[start]);
  int exclude = SubsetSum(arr, arrSize - 1, start + 1, target);

  return include + exclude;
}
