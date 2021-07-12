#include "FieldInfo.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Linq;
using namespace System::Reflection;
namespace TopoGraphicxGIS
{
	namespace Reflection
	{

		FieldInfo ^FieldInfoEM::GetFirst(IEnumerable<FieldInfo^> ^self, String ^name)
		{
//C# TO C++ CONVERTER TODO TASK: Lambda expressions and anonymous methods are not converted by C# to C++ Converter if local variables of the outer method are referenced within the anonymous method:
			Func<FieldInfo^, bool> ^criteria = (current) =>
			{
				(current->Name == name);
			};
			return self->First(criteria);
		}

		bool FieldInfoEM::Contains(IEnumerable<FieldInfo^> ^self, String ^name)
		{
			for each (FieldInfo ^info in self)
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
