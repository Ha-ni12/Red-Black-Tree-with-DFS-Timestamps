#include "rbtree.h"

#include <fstream>
#include <iostream>
#include <string>

int main(int argc, char *argv[])
{
    RBTree tree;

    // Input file: default "input.txt", or the first CLI argument.
    std::string filename = (argc > 1) ? argv[1] : "input.txt";

    std::ifstream infile(filename);
    if (!infile.is_open())
    {
        std::cerr << "Error: Could not open the file '" << filename << "'" << std::endl;
        return 1;
    }

    std::string command;
    while (getline(infile, command))
    {
        command.erase(0, command.find_first_not_of(" \t"));
        command.erase(command.find_last_not_of(" \t") + 1);
        if (command.empty())
            continue;

        if (command.substr(0, 6) == "insert")
        {
            std::string key = command.substr(7);
            tree.insert(key);
            std::cout << "Inserted: " << key << std::endl;
        }
        else if (command.substr(0, 6) == "remove")
        {
            std::string key = command.substr(7);
            tree.remove(key);
            std::cout << "Removed: " << key << std::endl;
        }
        else if (command == "dfs")
        {
            tree.dfsTraversal();
        }
        else if (command == "verify")
        {
            std::cout << (tree.verifyInvariants() ? "OK: invariants hold" : "ERROR: invariants violated")
                      << std::endl;
        }
        else
        {
            std::cout << "Unknown command: " << command << std::endl;
        }
    }

    infile.close();
    return 0;
}