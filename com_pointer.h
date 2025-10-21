#pragma once
#include "WinHead.h"
#include <type_traits>

template <class T>
class com_pointer {
public:
	com_pointer() {
		// static_assert(std::is_base_of<IUnknown, *resource>::value, "com_pointer must inherit from IUnknown");
	}
	~com_pointer() {
		reset();
	}
	T** operator&() {
		return &resource;
	}
	T* get() { return resource; }
	T* operator->() const { return resource; }
	operator T* () const { return resource; }
	inline void reset() {
		if (resource) {
			IUnknown* ptr = dynamic_cast<IUnknown*>(resource);
			ptr->Release();
		}
		resource = nullptr;
	}
private:
	T* resource = nullptr;
};

template<class Interface>
inline void SafeRelease(
	Interface** ppInterfaceToRelease)
{
	if (*ppInterfaceToRelease != NULL)
	{
		(*ppInterfaceToRelease)->Release();
		(*ppInterfaceToRelease) = NULL;
	}
}