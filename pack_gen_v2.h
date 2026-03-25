#pragma once

#include <string>
#include <vector>

void pack_gen();
void create_main_folders(int pack_type, std::string pack_name);
std::vector<std::string> select_subfolders(const std::string& pack_type, const std::vector<std::string>& default_folders);
void create_sub_folders(const std::string& base_path, const std::vector<std::string>& folders);
