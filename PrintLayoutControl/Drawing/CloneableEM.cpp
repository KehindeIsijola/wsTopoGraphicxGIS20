#include "CloneableEM.h"

using namespace System;

namespace TopoGraphicxGIS
{

generic<typename T> where T: ref class, ICloneable
	T CloneableEM::Copy(T original)
	{
		if (original != nullptr)
		{
			return dynamic_cast<T^>(original->Clone());
		}
		return nullptr;
	}
}
