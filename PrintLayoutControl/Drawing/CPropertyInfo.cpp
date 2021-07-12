#include "CPropertyInfo.h"


namespace TopoGraphicxGIS
{
	namespace Reflection
	{

		PropertyInfo ^CPropertyInfo::GetFirst(IEnumerable<PropertyInfo^> ^self, String ^name)
		{
			//C# TO C++ CONVERTER TODO TASK: Lambda expressions and anonymous methods are not converted by C# to C++ Converter if local variables of the outer method are referenced within the anonymous method:
			Func<PropertyInfo^, bool> ^criteria = [](current)
			{
				(current->Name == name);
			};
			return self->First(criteria);
		}

		bool CPropertyInfo::Contains(IEnumerable<PropertyInfo^> ^self, String ^name)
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
