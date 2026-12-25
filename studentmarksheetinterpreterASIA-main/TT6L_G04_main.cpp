#include <iostream>
#include <string>
#include <fstream>
#include <vector>
using namespace std;

// to run this program on macbook use the line below on terminal
// clang++ TT6L_G04_main.cpp -o test && ./test


string trim(string str)
{
    // remove the front whitespaces
    while (!str.empty() && (str[0] == ' ' || str[0] == '\t' || str[0] == '\n' || str[0] == '\r'))
    {
        str.erase(0, 1);
    }

    // remove the back whitespaces
    while (!str.empty() && (str.back() == ' ' || str.back() == '\t' || str.back() == '\n' || str.back() == '\r'))
    {
        str.pop_back();
    }

    return str;
}

int main()
{

    // this is my base code of file opening and closing hshshs
    string filename1 = "fileInput1.ms";
    string OpenFailed = "The file is failed to open";
    string OpenSucceed = "The file succesfully opened";

    ifstream inputFile;
    inputFile.open(filename1);

    if (inputFile.is_open())
    {
        cout << OpenSucceed << endl;
    }
    else
    {
        cout << OpenFailed << endl;
        return 1; // Terminate the program if the input file cannot be opened
    }

    // Chapter 1 : File reading

    vector<string> outputLines;
    string outputFilename = "";

    string command;
    while (getline(inputFile, command, ';'))
    {
        // buang unnecessary whitespaces
        command = trim(command);
        if (command.empty())
        {
            continue;
        }

        
        // command test
        string testLine = "> " + command + ";";
        cout << testLine << endl;
        outputLines.push_back(testLine);

        // part salah ni
        if (command.find("CREATE FILE") == 0) 
        {
            outputFilename = trim(command.substr(11));

            if (outputFilename.empty())
            {
                cout << " -> [ERROR] Output filename is missing" << endl;
            }
            else if (outputFilename == filename1)
            {
                cout << " -> [ERROR] Output filename cannot be the same as input filename" << endl;
                outputFilename = "";
            }
            else
            {
                cout << " -> [Dispatcher] salah: output file set to [" << outputFilename << "]" << endl;
            }
        }

        else if (command.find("CREATE MARKSHEET") == 0)
        {
            // Adam
            cout << "CREATE MARKSHEET" << endl;
        }
        else if (command == "MARKBOOKS")
        {
            // Adam
            cout << "MARKBOOKS" << endl;
        }
        else if (command == "MARKSHEETS")
        {
            // Adam
            cout << "MARKSHEETS" << endl;
        }
        else if (command.find("INSERT INTO") == 0)
        {
            // Ayman
            cout << "INSERT INTO" << endl;
        }
        else if (command.find("PRINT") == 0)
        {
            // Irsyad
            cout << "PRINT" << endl;
        }
        else
        {
            cout << "[ERROR] Unknown command!" << endl;
        }

    }


    inputFile.close();

    // Chapter 2: output file writing

    if (!outputFilename.empty())
    {
        ofstream outputFile;
        outputFile.open(outputFilename);

        if (outputFile.is_open())
        {
            for (int i = 0; i < outputLines.size(); i++)
            {
                outputFile << outputLines[i] << endl;
            }
            outputFile.close();
            cout << "Output successfully written to " << outputFilename << endl;
        }

        else
        {
            cout << "Failed to create output file " << outputFilename << endl;
        }
    }

    return 0;
}


// indexes || kamus dewan 

// .find_first_not_of()
// This finds the position of the first character that isn't part of a specified set of characters.

// .find_last_not_of()
// This finds the position of the last character that isn't part of a specified set of characters.

// .substr()
// This extracts part of a string starting from a specified position.

// size_t 
// act like int but does not accept negative value
