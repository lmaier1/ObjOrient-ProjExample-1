Runtime Environment and Execution Instructions
This project is written in C++ and designed to be compiled and executed in a Linux-based command-line environment. A Makefile is included to simplify compilation and execution.

Option 1: Github Codespaces (recommended)
The project can be compiled and executed directly through GitHub Codespaces without installing additional software on your local machine.
1. Navigate to the GitHub repository.
2. Select the green Code button.
3. Select the Codespaces tab.
4. Select Create codespace on main.
5. Once the environment has loaded, open the terminal and follow execution instructions

Option 2: Local Execution
1. Download or clone the repository and navigate to the project directory using a terminal.
2. If GNU Make is unavailable on your machine compile program manually 

Compilation/Execution Instructions

1. Easiest (use existing makefile)
   Requirements
   a. C++ compiler (GCC/g++)
   b. GNU Make (optional)
   c. All provided source, header, data files

From project directory execute
make 
make run

2. Manual Compulation
   If GNU Make is unavailable, compile project manually  
   g++ -Wall -g Airport.cpp Route.cpp Navigator.cpp proj3.cpp -o proj3
   .\proj3.exe proj3_data.txt
