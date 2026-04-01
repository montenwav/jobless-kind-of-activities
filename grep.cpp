#include <fstream>
#include <iostream>

int main(int argc, char *argv[]) {
  if (argc < 3) {
    std::cout << "usage: grep <pattern> <fileName>" << std::endl;
    return 1;
  }

  std::string pattern = argv[1];
  std::ifstream file(argv[2]);

  std::string line;

  while (std::getline(file, line)) {
    if (line.find(pattern) != std::string::npos) {
      std::cout << line << std::endl;
    }
  }
}
