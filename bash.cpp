#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <sstream>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

int main() {
  std::string curr_path = std::filesystem::current_path();

  while (1) {
    std::cout << "$ ";

    std::string cmd;
    std::getline(std::cin, cmd);
    const char *home = getenv("HOME");

    if (!home) {
      home = "/";
    }

    if (cmd == "exit")
      return 0;

    std::string temp;
    std::vector<char *> args;
    std::stringstream ss(cmd);

    while (ss >> temp) {
      args.push_back(strdup(temp.c_str()));
    }

    args.push_back(nullptr);

    if (args.size() > 0 && strcmp(args[0], "cd") == 0) {
      std::string current = std::filesystem::current_path();

      if (args.size() == 2) {
        chdir(home);
      } else if (strcmp(args[1], "-") == 0) {
        chdir(curr_path.c_str());
      } else {
        if (args[1][0] == '~') {
          std::string new_str =
              ((std::string)args[1]).replace(0, 2, ((std::string)home + "/"));
          chdir(new_str.c_str());
        }
        chdir(args[1]);
      }

      curr_path = current;
      continue;
    }

    pid_t pid = fork();

    if (pid == 0) {
      execvp(args[0], args.data());
      perror("exec failed");
      exit(1);
    } else {
      wait(nullptr);
    }

    for (char *arg : args) {
      free(arg);
    }
  }

  return 0;
}
