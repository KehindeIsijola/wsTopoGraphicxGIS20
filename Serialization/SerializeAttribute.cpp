#include "SerializeAttribute.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Serialization
	{

		SerializeAttribute::SerializeAttribute(String ^name)
		{
			Name = name;
			ConstructorArgumentIndex = -1;
		}
	}
}
