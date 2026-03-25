#include <iostream>
#include <fstream>
#include <sstream>
#include <random>
#include <iomanip>
#include <filesystem>
#include "manifest_gen_v1.h"
#include "input_handling.h"

using namespace std;
namespace fs = std::filesystem;

string generate_uuid()
{
  static random_device rd;
  static mt19937 gen(rd());
  static uniform_int_distribution<> dis(0, 15);
  static uniform_int_distribution<> dis2(8, 11);

  stringstream ss;
  ss << hex;

  for (int i = 0; i < 8; i++)
    ss << dis(gen);
  ss << "-";
  for (int i = 0; i < 4; i++)
    ss << dis(gen);
  ss << "-4"; // UUID version 4
  for (int i = 0; i < 3; i++)
    ss << dis(gen);
  ss << "-";
  ss << dis2(gen); // UUID variant
  for (int i = 0; i < 3; i++)
    ss << dis(gen);
  ss << "-";
  for (int i = 0; i < 12; i++)
    ss << dis(gen);

  return ss.str();
}

void w_header(ofstream &file, string packname, string description, string header_uuid)
{
  file <<
      R"({
  "format_version": 2,
  "header": {
    "name": ")"
       << packname << R"(",
    "description": ")"
       << description << R"(",
    "uuid": ")"
       << header_uuid << R"(",
    "version": [
      1,
      0,
      0
    ],
    "min_engine_version": [1, 21, 0]
  },)";
}

void w_modules(ofstream &file, int packtype, int needscript)
{
  string modules_uuid = generate_uuid();
  file << R"(
  "modules": [
    {
      "type": ")";
  if (packtype == 1)
  {
    file << "data";
  }
  else
  {
    file << "resources";
  }
  file << R"(",
      "description": "",
      "uuid": ")"
       << modules_uuid << R"(",
      "version": [
        1,
        0,
        0
      ]
    })";
  if (needscript == 1)
  {
    w_script(file);
  }
  else
  {
    file << R"(
  ])";
  }
}

void w_script(ofstream &file)
{
  string script_uuid = generate_uuid();
  file << R"(,
    {
      "type": "script",
      "language": "javascript",
      "uuid": ")"
       << script_uuid << R"(",
      "entry": "scripts/main.js",
      "version": [
        1,
        0,
        0
      ]
    }
  ])";
}

void w_dependencies(ofstream &file, int scripting_servers, string linked_pack)
{
  file << R"(,
  "dependencies": [
    {
      "uuid": ")"
       << linked_pack << R"(",
      "version": [
        1,
        0,
        0
      ]
    })";
  if (scripting_servers == 1)
  {
    file << R"(,
    {
			"module_name": "@minecraft/server",
			"version": "2.1.0"
		})";
  }
  file << R"(
  ])";
}

void w_bio(ofstream &file)
{
  file << R"(,
  "metadata":{
		"product_type": "addon",
    "authors": [""],
    "url": ""
	})";
}

void manifest_gen(string packname, string description, int packtype, int needscript, int needdependencies, int needbio, int linked_manifest, string base_path_bp, string base_path_rp)
{
    cout<<"Generating manifest:\n";

    fs::path fs_base_path_bp = base_path_bp + "/" + "manifest.json";
    fs::path fs_base_path_rp = base_path_rp + "/" + "manifest.json";
    
    fs::path fs_single_path;
    if (packtype == 2) {
        fs_single_path = fs_base_path_bp;
    } else if (packtype == 3) {
        fs_single_path = fs_base_path_rp;
    } else {
        fs::create_directories(packname + "/" + packname); // Ensures the directory exists 
        fs_single_path = packname + "/" + packname + "/" + "manifest.json";
    }

    if (linked_manifest != 1)
    {
        if (packtype == 1)
        {
            needscript = read_int("Want to use scripts yes(1),no(any int): ");
        }
    }
    needbio = read_int("Want to add bio in pack: ");

    if (linked_manifest != 1)
    {
        ofstream file(fs_single_path);

        if (!file.is_open())
        {
            cout << "Failed to create manifest \n";
            return;
        }
        string temp1 = generate_uuid();
        string temp2 = "";
        w_header(file, packname, description, temp1);
        w_modules(file, packtype, needscript);
        if (needdependencies == 1)
        {
            w_dependencies(file, needscript, temp2);
        }
        if (needbio == 1)
        {
            w_bio(file);
        }

        file << R"(
})";
        file.close();

        cout << "Manifest Generated Successfully";
    }
    else
    {
        string bp_uuid = generate_uuid();
        string rp_uuid = generate_uuid();
        ofstream bpfile(fs_base_path_bp);

        w_header(bpfile, packname, description, bp_uuid);
        w_modules(bpfile, 1, 1);
        w_dependencies(bpfile, needscript, rp_uuid);
        w_bio(bpfile);
        bpfile << R"(
})";
        bpfile.close();

        ofstream rpfile(fs_base_path_rp);

        w_header(rpfile, packname, description, rp_uuid);
        w_modules(rpfile, 0, 0);
        w_dependencies(rpfile, 0, bp_uuid);
        w_bio(rpfile);
        rpfile << R"(
})";
        rpfile.close();
    }
}
