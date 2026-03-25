#pragma once

#include <string>
#include <fstream>

void w_header(std::ofstream &file, std::string packname, std::string description, std::string header_uuid);
void w_modules(std::ofstream &file, int packtype, int needscript);
void w_script(std::ofstream &file);
void w_dependencies(std::ofstream &file, int scripting_servers, std::string linked_pack);
void w_bio(std::ofstream &file);

std::string generate_uuid();

void manifest_gen(std::string packname, std::string description, int packtype, int needscript, int needdependencies, int needbio, int linked_manifest, std::string base_path_bp, std::string base_path_rp);
