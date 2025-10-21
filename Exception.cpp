#include "Exception.h"

Exception::Exception(HRESULT hr, std::wstring file, int line, std::wstring function)
{
	// COM Error:
	_com_error error{ hr };
	std::wstring errorMessage {error.ErrorMessage()};
	std::wstring desc {error.Description().GetBSTR(), error.Description().length()};
	std::wstring source {error.Source().GetBSTR(), error.Source().length()};
	std::wostringstream oss;
	oss << L"Error Message: " << errorMessage << L"\nDescription: " << desc << L"\nSource: " << source;
	oss << L"\nFile: " << file << L"\nLine: " << line << L"\nFunction: " << function;

	eMsg = oss.str();
}

Exception::Exception(std::wstring file, int line, std::wstring function)
{
	// REMEMBER TO LOCALFREE BUFFER WHEN DONE
	DWORD lastError = GetLastError();
	LPTSTR errorDesc;

	FormatMessage(
		FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM,
		NULL,
		lastError,
		MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
		(LPTSTR)&errorDesc,
		0,
		NULL
	);

	std::wstring eDesc {errorDesc};
	std::wostringstream oss;
	oss << L"Description: " << eDesc << L"\nFile: " << file << L"\nLine: " << line << L"\nFunction: " << function;
	eMsg = oss.str();
	LocalFree(errorDesc);
}

void Exception::displayErrorBox()
{
	MessageBoxW(NULL, eMsg.c_str(), TEXT("Error"), MB_ICONERROR);
	// Write error to text file in case messagebox doesn't show
	std::wofstream file;
	file.open("errorLog.txt");
	file << eMsg.c_str();
	file.close();
}  

Exception::Exception(std::wstring errorMessage, std::wstring file, int line, std::wstring function)
{
	std::wostringstream oss;
	oss << L"Custom Error\nError Message: "<< errorMessage << L"\nFile: " << file << L"\nLine: " << line << L"\nFunction: " << function;
	eMsg = oss.str();
}