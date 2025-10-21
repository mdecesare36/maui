#include "Res.h"
#include "Exception.h"

using namespace MAUI;

static BOOL Enumresnameproc(HMODULE hModule, LPCWSTR lpType, LPTSTR lpName, LPARAM lParam)
{
	std::wstring type;
	std::wstring name;

	if (IS_INTRESOURCE(lpType))
	{
		type = std::to_wstring((int)lpType);
	}
	else
	{
		type = std::wstring(lpType);
	}

	if (IS_INTRESOURCE(lpName))
	{
		name = std::to_wstring((int)lpName);
	}
	else
	{
		name = std::wstring(lpName);
	}

	std::wstring msg = L"Type: " + type + L", Name: " + name;

	MessageBox(NULL, msg.c_str(), L"Hello!", MB_OK);

	return TRUE;
}

Resource::Resource(HMODULE hModule, ResourceName res, ResourceType type)
{
	// DEBUG

	/*EnumResourceNamesW(
		hModule, L"PNG", Enumresnameproc, NULL
	);*/

	//

	resourceHandle = FindResourceW(hModule, res, type);

	if (!resourceHandle) WINTHROW;

	size = SizeofResource(hModule, resourceHandle);

	if (!size) WINTHROW;

	dataHandle = LoadResource(hModule, resourceHandle);

	if (!dataHandle) WINTHROW;

	data = LockResource(dataHandle);

	if (!data) WINTHROW;
}

Resource::~Resource()
{
	FreeResource(dataHandle);
}