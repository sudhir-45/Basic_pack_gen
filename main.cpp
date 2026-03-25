#include<iostream>
#include"pack_gen_v2.h"
#include"manifest_gen_v1.h"

using namespace std;

int main()
{
    cout << "Hello Welcome to Basic Pack Generator made by Sudhir for addon development" << endl;
    pack_gen();
    return 0;
}

/*
take common inputs like pack type ,pack name, description 
also store location in order to generate manifest

*/