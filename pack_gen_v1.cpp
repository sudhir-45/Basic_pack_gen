#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <filesystem>
#include <vector>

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
        string bp_folder = pack_name + "/" + pack_name + "_BP";
        string rp_folder = pack_name + "/" + pack_name + "_RP";
        if (pack_type == 1)
        {
            fs::create_directories(bp_folder);
            fs::create_directories(rp_folder);
        }
        else if (pack_type == 2)
        {
            fs::create_directories(bp_folder);
        }
        else
        {
            fs::create_directories(rp_folder);
        }
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
    }
}

vector<string> bp_default_folders = {
    "animation_controllers", "animations", "blocks", "cameras", 
    "dialogue", "entities", "features", "feature_rules", "functions", 
    "items", "loot_tables", "recipes", "scripts", "spawn_rules", 
    "structures", "texts", "trading"
};

vector<string> rp_default_folders = {
    "animation_controllers", "animations", "attachables", "blocks", 
    "entity", "fogs", "font", "items", "materials", "models", "particles", 
    "render_controllers", "sounds", "texts", "textures", "ui"
};

vector<string> select_subfolders(const string& pack_type, const vector<string>& default_folders) {
    cout << "\nChoose the sub-folders for " << pack_type << " (space-separated numbers, or 'all'): \n";
    for (size_t i = 0; i < default_folders.size(); ++i) {
        cout << i + 1 << ". " << default_folders[i] << "\n";
    }
    cout << "Selection: ";
    
    string input;
    getline(cin, input);
    
    if (input == "all" || input == "ALL" || input == "All") {
        return default_folders;
    }
    
    vector<string> selected;
    istringstream iss(input);
    int idx;
    while (iss >> idx) {
        if (idx >= 1 && idx <= default_folders.size()) {
            selected.push_back(default_folders[idx - 1]);
        }
    }
    return selected;
}

void create_sub_folders(const string& base_path, const vector<string>& folders) {
    for (const auto& folder : folders) {
        fs::create_directories(base_path + "/" + folder);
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
    cin.ignore(10000, '\n'); // clear remaining newline from cin buffer

    create_main_folders(pack_type, pack_name);
    
    string bp_folder = pack_name + "/" + pack_name + "_BP";
    string rp_folder = pack_name + "/" + pack_name + "_RP";

    if (pack_type == 1 || pack_type == 2) {
        vector<string> bp_selected = select_subfolders("BP", bp_default_folders);
        create_sub_folders(bp_folder, bp_selected);
    }

    if (pack_type == 1 || pack_type == 3) {
        vector<string> rp_selected = select_subfolders("RP", rp_default_folders);
        create_sub_folders(rp_folder, rp_selected);
    }

    cout << "\nFolder generation complete!\n";

    return 0;
}