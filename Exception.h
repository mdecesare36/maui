#pragma once

#include "WinHead.h"
#include <comdef.h>
#include <strsafe.h>
#include <string>
#include <sstream>
#include <iostream>
#include <fstream>

#define WIDE2(x) L##x
#define WIDE1(x) WIDE2(x)
#define WFILE WIDE1(__FILE__)

#define WFUNC WIDE1(__FUNCTION__)

#define WINTHROW {Exception(WFILE, __LINE__, WFUNC).displayErrorBox(); ExitProcess(-1);}
#define COMTHROW {if (FAILED(hr)) {Exception(hr, WFILE, __LINE__, WFUNC).displayErrorBox(); ExitProcess(-1);}}
#define CUSTTHROW(msg) {Exception(WIDE1(msg), WFILE, __LINE__, WFUNC).displayErrorBox(); ExitProcess(-1);}
#define CUSTASSERT(cond) { if (!(cond)) throw Exception(L"Assert failed", WFILE, __LINE__, WFUNC); }

#define ERR_BUFF_LEN 256

class Exception
{
public:
	Exception(HRESULT hr, std::wstring file, int line, std::wstring function); // COM error
	Exception(std::wstring file, int line, std::wstring function); // Win32 system error
	Exception(std::wstring errorMessage, std::wstring file, int line, std::wstring function); // Custom error message
	void displayErrorBox();

private:
	std::wstring eMsg;
};