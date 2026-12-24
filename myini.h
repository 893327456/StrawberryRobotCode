#pragma once

#include<Windows.h>
#include<iostream>
#include<atlstr.h>

using namespace std;
int write_ini(string configPath, string saction, string key, string context);

string read_ini(string configPath, string saction, string key);

