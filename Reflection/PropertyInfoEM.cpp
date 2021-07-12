#include "PropertyInfoEM.h"

using namespace System;
using namespace System::Collections::Generic;
//using namespace System::Linq;
using namespace System::Reflection;

namespace TopoGraphicxGIS
{
	namespace Reflection
	{

		[ExtensionAttribute()]
		PropertyInfo ^PropertyInfoEM::GetFirst(cli::array<PropertyInfo^> ^self, String ^name)
		{
//C# TO C++ CONVERTER TODO TASK: Lambda expressions and anonymous methods are not converted by C# to C++ Converter if local variables of the outer method are referenced within the anonymous method:
		//	Func<PropertyInfo^, bool> ^criteria = [] current ->
		//	{
		//		(current->Name == name);
		//	};
		//	return self->First(criteria);
			PropertyInfo ^criteria;
			for each (PropertyInfo ^current in self)
			{
				criteria = current;
				if (current->Name == name)
					break;
			}
			return self->Find(criteria);
	
		}

		[ExtensionAttribute()]
		bool PropertyInfoEM::Contains(cli::array<PropertyInfo^> ^self, String ^name)
		{
			for each (PropertyInfo ^info in self)
			{
				if (info->Name == name)
				{
					return true;
				}
			}
			return false;
		}
	}
}
