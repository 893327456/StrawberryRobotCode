#include "myini.h"

int write_ini(string configPath, string saction, string key, string context)
{
	CString c = CString(configPath.c_str());
	CString s = CString(saction.c_str());
	CString k = CString(key.c_str());
	CString ct = CString(context.c_str());
	WritePrivateProfileString(s, k, ct, c);
	return 0;
}


string read_ini(string configPath, string saction, string key)
{

	CString left;
	TCHAR pDir[MAX_PATH + 1] = _T("");
	CString k1 = CString(saction.c_str());
	CString k2 = CString(key.c_str());
	CString cf = CString(configPath.c_str());
	GetPrivateProfileString(k1, k2, NULL, pDir, 100, cf);
	left.Format(pDir);
	std::string str(CT2A(left.GetBuffer()));
	return str;

}
