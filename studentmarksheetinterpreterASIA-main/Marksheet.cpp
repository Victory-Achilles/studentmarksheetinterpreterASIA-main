#include <iostream> // lets us use cout (print to terminal)
#include <string>   // lets us use string, find(), substr(), to_string(), etc.
#include <fstream>  // lets us use ifstream (read files) and ofstream (write files)
#include <vector>   // lets us use vector (a resizable list/array)
using namespace std;

// to run this program on macbook use the line below on terminal
// clang++ TT6L_G04_main.cpp -o test && ./test


// Helper function: removes spaces, tabs, and newlines from the start and end of a string
// Example: "   hello world \n " becomes "hello world"
string trim(string str)
{
    // remove the front whitespaces
    // keep deleting index 0 while the string isn't empty and starts with whitespace
    while (!str.empty() && (str[0] == ' ' || str[0] == '\t' || str[0] == '\n' || str[0] == '\r'))
    {
        str.erase(0, 1); // delete 1 character starting at position 0
    }

    // remove the back whitespaces
    // str.back() looks at the last character; pop_back() deletes it
    while (!str.empty() && (str.back() == ' ' || str.back() == '\t' || str.back() == '\n' || str.back() == '\r'))
    {
        str.pop_back();
    }

    return str;
}

// Adam's helper: convert uppercase letters to lowercase (e.g. "INT" -> "int", "STR" -> "str")
// Why? So our program accepts both "int" and "INT" without rejecting valid input.
string toLower(string str)
{
    // Loop through every character in the string one by one
    for (size_t i = 0; i < str.length(); i++)
    {
        // Only touch uppercase English letters ('A' to 'Z')
        if (str[i] >= 'A' && str[i] <= 'Z')
        {
            // In ASCII code, 'A' is 65 and 'a' is 97 (difference is 32).
            // Adding 32 shifts any uppercase letter to its lowercase version.
            str[i] = str[i] + 32;
        }
    }
    return str;
}

int main()
{

    // this is my base code of file opening and closing hshshs
    string filename1 = "fileInput1.ms";
    string OpenFailed = "The file is failed to open";
    string OpenSucceed = "The file succesfully opened";

    ifstream inputFile;        // create an input file reader object
    inputFile.open(filename1); // open "fileInput1.ms"

    if (inputFile.is_open())
    {
        cout << OpenSucceed << endl;
    }
    else
    {
        cout << OpenFailed << endl;
        return 1; // Terminate the program if the input file cannot be opened (1 = error exit)
    }

    // Chapter 1 : File reading

    vector<string> outputLines; // stores every valid line we want written to the output file later
    string outputFilename = ""; // will be filled when Salah sees "CREATE FILE ..."

    // --- Adam's variables (declared outside the loop so data persists across commands) ---
    // Ayman (INSERT INTO) and Irsyad (PRINT) can read and use these directly.
    const int MAX_COLUMNS = 10;    // rule: maximum of 10 columns allowed (const = cannot change)
    string markbookName = filename1; // rule: 1 markbook name (defaults to input filename)
    string marksheetName = "";     // rule: 1 marksheet name (starts empty until created)
    string colNames[MAX_COLUMNS];  // stores column headers, e.g. ["id", "name", "score"]
    string colTypes[MAX_COLUMNS];  // stores matching types,  e.g. ["int", "str", "int"]
    int colCount = 0;              // how many columns are currently used (0 to 10)
    bool hasMarksheet = false;     // tracks whether CREATE MARKSHEET has already succeeded once
    vector<vector<string>> rows;   // a 2D list (table of rows): empty now, Ayman will add student rows here

    string command;
    // Read from inputFile one chunk at a time, stopping at every ';' character.
    // This means multi-line commands (spread over several lines before ';') still stay together!
    while (getline(inputFile, command, ';'))
    {
        // buang unnecessary whitespaces (like the newline after the previous ';')
        command = trim(command);
        if (command.empty())
        {
            continue; // skip empty chunks (e.g. extra blank lines at the end of the file)
        }


        // command test: echo the command we just read to screen AND save it for the output file
        string testLine = "> " + command + ";";
        cout << testLine << endl;
        outputLines.push_back(testLine); // add testLine to the end of outputLines

        // --- Command Dispatcher: check what the command starts with ---
        // Note: .find("...") == 0 means the text is found right at index 0 (the very start).

        // part salah ni
        if (command.find("CREATE FILE") == 0)
        {
            // "CREATE FILE" is 11 characters long (indexes 0..10).
            // substr(11) grabs everything AFTER "CREATE FILE".
            outputFilename = trim(command.substr(11));

            if (outputFilename.empty())
            {
                cout << " -> [ERROR] Output filename is missing" << endl;
            }
            else if (outputFilename == filename1)
            {
                cout << " -> [ERROR] Output filename cannot be the same as input filename" << endl;
                outputFilename = ""; // reset so Chapter 2 doesn't overwrite the input file
            }
            else
            {
                cout << " -> [Dispatcher] salah: output file set to [" << outputFilename << "]" << endl;
            }
        }

        // ==================== ADAM'S PART 1: CREATE MARKSHEET ====================
        // Expected format: CREATE MARKSHEET tableName (col1 type1, col2 type2, ...);
        else if (command.find("CREATE MARKSHEET") == 0)
        {
            // Step 1: Check rule — only one marksheet is allowed in the whole program
            if (hasMarksheet)
            {
                cout << "[ERROR] Only one marksheet is allowed" << endl;
                continue; // stop checking this command and jump to the next ';' command
            }

            // Step 2: Find the opening '(' and closing ')' around the column list
            // find('(') searches from the left; rfind(')') searches from the right
            size_t openParen = command.find('(');
            size_t closeParen = command.rfind(')');

            // string::npos means "not found".
            // Also make sure ')' comes AFTER '(', not before it.
            if (openParen == string::npos || closeParen == string::npos || closeParen <= openParen)
            {
                cout << "[ERROR] Invalid CREATE MARKSHEET format. Use: CREATE MARKSHEET name (col type, ...);" << endl;
                continue;
            }

            // Step 3: Make sure there is no leftover junk text after ')'
            if (!trim(command.substr(closeParen + 1)).empty())
            {
                cout << "[ERROR] Unexpected text after closing parenthesis ')'" << endl;
                continue;
            }

            // Step 4: Extract the marksheet name sitting between "CREATE MARKSHEET" and '('
            // "CREATE MARKSHEET" is 16 characters long (indexes 0..15).
            // substr(start, length): start at 16, take (openParen - 16) characters.
            string tempName = trim(command.substr(16, openParen - 16));
            if (tempName.empty())
            {
                cout << "[ERROR] Marksheet name is missing" << endl;
                continue;
            }
            // Reject names containing any space, tab, or newline character
            if (tempName.find_first_of(" \t\r\n") != string::npos)
            {
                cout << "[ERROR] Marksheet name cannot contain spaces" << endl;
                continue;
            }

            // Step 5: Extract everything INSIDE the parentheses: "col1 type1, col2 type2, ..."
            // Start at openParen + 1 (skip '('), length is (closeParen - openParen - 1) (stop before ')')
            string columnsPart = trim(command.substr(openParen + 1, closeParen - openParen - 1));
            if (columnsPart.empty())
            {
                cout << "[ERROR] Marksheet must have at least one column" << endl;
                continue;
            }

            // Step 6: Validate every column into TEMPORARY arrays first (all-or-nothing rule).
            // If column #4 has an error, columns #1-#3 won't pollute the real colNames/colTypes arrays.
            string tempColNames[MAX_COLUMNS];
            string tempColTypes[MAX_COLUMNS];
            int tempColCount = 0;
            bool validColumns = true; // assume valid until any error switches this to false

            // Split columnsPart by commas ',' one column definition at a time
            size_t startPos = 0; // tracks where the current column starts in columnsPart
            // Using '<=' ensures we still run for the final column (or edge case like a trailing comma)
            while (startPos <= columnsPart.length())
            {
                // Look for the next ',' starting at startPos
                size_t commaPos = columnsPart.find(',', startPos);
                string colDef;

                if (commaPos == string::npos)
                {
                    // No more commas left -> grab from startPos to the end of the string
                    colDef = columnsPart.substr(startPos);
                    startPos = columnsPart.length() + 1; // push startPos past length to end the loop next check
                }
                else
                {
                    // Comma found -> grab the text between startPos and commaPos
                    colDef = columnsPart.substr(startPos, commaPos - startPos);
                    startPos = commaPos + 1; // next loop iteration starts right after this comma
                }

                colDef = trim(colDef); // clean spaces around this column pair, e.g. " name str " -> "name str"
                if (colDef.empty())
                {
                    cout << "[ERROR] Empty column definition found" << endl; // catches stuff like "(id int, , name str)" or trailing comma
                    validColumns = false;
                    break; // exit the column-parsing while loop immediately
                }

                // Check rule: max 10 columns (when tempColCount reaches 10, indexes 0..9 are full)
                if (tempColCount >= MAX_COLUMNS)
                {
                    cout << "[ERROR] Maximum of 10 columns allowed" << endl;
                    validColumns = false;
                    break;
                }

                // Split colDef into column name + data type at the first whitespace
                // Example: "score   int" -> firstSpace points at the first space after "score"
                size_t firstSpace = colDef.find_first_of(" \t\r\n");
                if (firstSpace == string::npos)
                {
                    // Only one word was written (no space separating name and type)
                    cout << "[ERROR] Missing data type for column [" << colDef << "]" << endl;
                    validColumns = false;
                    break;
                }

                string cName = trim(colDef.substr(0, firstSpace));               // left side: "score"
                string cType = toLower(trim(colDef.substr(firstSpace + 1)));     // right side: trim removes extra spaces, toLower turns "INT" -> "int"

                // If cType still contains a space, too many words were entered (e.g. "score int extra")
                if (cType.find_first_of(" \t\r\n") != string::npos)
                {
                    cout << "[ERROR] Invalid column format [" << colDef << "]" << endl;
                    validColumns = false;
                    break;
                }

                // Check rule: only "str" and "int" data types are supported
                if (cType != "str" && cType != "int")
                {
                    cout << "[ERROR] Invalid data type [" << cType << "]. Only str and int are allowed" << endl;
                    validColumns = false;
                    break;
                }

                // Check for duplicate column names by comparing against columns already saved in tempColNames
                for (int i = 0; i < tempColCount; i++)
                {
                    if (tempColNames[i] == cName)
                    {
                        cout << "[ERROR] Duplicate column name [" << cName << "]" << endl;
                        validColumns = false;
                        break; // exits this inner for loop
                    }
                }
                if (!validColumns)
                {
                    break; // also exit the outer while loop if a duplicate was found
                }

                // Column passed every check -> save it into the temp arrays and advance the counter
                tempColNames[tempColCount] = cName;
                tempColTypes[tempColCount] = cType;
                tempColCount++;
            }

            // Step 7: All columns were valid! Copy from temp arrays into the REAL marksheet variables.
            if (validColumns && tempColCount > 0)
            {
                marksheetName = tempName;
                colCount = tempColCount;
                for (int i = 0; i < colCount; i++)
                {
                    colNames[i] = tempColNames[i];
                    colTypes[i] = tempColTypes[i];
                }
                rows.clear();        // make sure the table starts completely empty for Ayman
                hasMarksheet = true; // lock so another CREATE MARKSHEET cannot overwrite it

                // to_string() turns the integer colCount into text so we can join it with '+'
                string msg = "Marksheet [" + marksheetName + "] created with " + to_string(colCount) + " columns";
                cout << msg << endl;
                outputLines.push_back(msg); // save message so Chapter 2 writes it to the output file
            }
        }

        // ==================== ADAM'S PART 2: MARKBOOKS ====================
        // Displays the single markbook name (exact match, no extra arguments)
        else if (command == "MARKBOOKS")
        {
            if (markbookName.empty())
            {
                cout << "[ERROR] No markbook found" << endl;
            }
            else
            {
                string msg = "Markbook: " + markbookName;
                cout << msg << endl;
                outputLines.push_back(msg);
            }
        }

        // ==================== ADAM'S PART 3: MARKSHEETS ====================
        // Displays the single marksheet name (only works after CREATE MARKSHEET succeeded)
        else if (command == "MARKSHEETS")
        {
            if (!hasMarksheet)
            {
                cout << "[ERROR] No marksheet created yet" << endl;
            }
            else
            {
                string msg = "Marksheet: " + marksheetName;
                cout << msg << endl;
                outputLines.push_back(msg);
            }
        }
        else if (command.find("INSERT INTO") == 0)
        {
            // Ayman: validate values against colNames/colTypes/colCount and push rows into `rows`
            cout << "INSERT INTO" << endl;
        }
        else if (command.find("PRINT") == 0)
        {
            // Irsyad: format and display headers (colNames) + student records (rows)
            cout << "PRINT" << endl;
        }
        else
        {
            cout << "[ERROR] Unknown command!" << endl;
        }

    }


    inputFile.close(); // always close the input file when done reading

    // Chapter 2: output file writing

    if (!outputFilename.empty())
    {
        ofstream outputFile;         // create an output file writer object
        outputFile.open(outputFilename); // create/overwrite the output file (e.g. fileOutput1.txt)

        if (outputFile.is_open())
        {
            // Write every saved line from outputLines into the output file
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

    return 0; // 0 tells the operating system the program finished with no errors
}


// indexes || kamus dewan

// .find_first_not_of()
// This finds the position of the first character that isn't part of a specified set of characters.

// .find_last_not_of()
// This finds the position of the last character that isn't part of a specified set of characters.

// .find_first_of(" \t\r\n")
// This finds the position of the FIRST character that IS any space, tab, or newline.

// .find(text, startPos)
// Searches for `text` starting from `startPos` (left to right) and returns its index.

// .rfind(text)
// "Reverse find" — searches from the RIGHT end of the string backwards and returns its index.

// string::npos
// A special constant returned by find()/rfind() when the thing you searched for was NOT found.

// .substr(start, length)
// Extracts part of a string starting at `start` for `length` characters (if no length, goes to the end).

// to_string(number)
// Converts an int (like 3) into a string (like "3") so it can be combined with '+' text.

// .push_back(item)
// Adds a new item to the end of a vector (like appending a new line to outputLines).

// .clear()
// Empties everything inside a vector (makes rows have 0 items).

// size_t
// Acts like int for storing positions/lengths, but cannot hold negative values.

// continue vs break
// `continue` skips the rest of the current loop turn and moves to the next turn.
// `break` completely exits the innermost loop it is inside.