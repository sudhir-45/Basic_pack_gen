#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <filesystem>

using namespace std;
namespace fs = std::filesystem;

int read_int(const string &prompt, bool required)
{
    string line;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, line))
            return 0;
        if (line.empty() && !required)
            return 0;
        istringstream iss(line);
        int val;
        if (iss >> val)
            return val;
        cout << "Invalid input. Please enter a number.\n";
    }
}

int read_int_ranged(const string &prompt, int minVal, int maxVal)
{
    string line;
    int val;
    while (true)
    {
        cout << prompt;
        getline(cin, line);

        istringstream iss(line);
        if (iss >> val && val >= minVal && val <= maxVal)
            return val;

        cout << "Invalid input. Try again.\n";
    }
}

void create_main_folders(int pack_type, string pack_name)
{
    try
    {
        string bp_folder = pack_name + "/" + pack_name + " BP";
        string rp_folder = pack_name + "/" + pack_name + " RP";
        if (pack_type == 1)
        {
            fs::create_directory(pack_name);
            fs::create_directory(bp_folder);
            fs::create_directory(rp_folder);
        }
        else if (pack_type == 2)
        {
            fs::create_directory(bp_folder);
        }
        else
        {
            fs::create_directory(rp_folder);
        }
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
    }
}

int main()
{

    int pack_type = read_int_ranged("What pack are you making 1(bp + rp),2(bp),3(rp): ", 1, 3);
    string pack_name, pack_desc;
    cout << "Enter the name of the pack: ";
    cin >> pack_name;
    cout << "Enter the description of pack: ";
    cin >> pack_desc;
    create_main_folders(pack_type, pack_name);
    
    // select files for bp/rp
    cout << "Choose the folders for bp" << endl;
    cout << "" << endl;
    cout << "" << endl;

    return 0;
}

// heres a plan today's goal make the basic folder structure gen
/*
1. Get input about which pack type(string) and what files to include(? )

*/
