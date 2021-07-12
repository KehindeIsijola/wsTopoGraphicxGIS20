#pragma once
using namespace System;
using namespace System::Collections::Generic;
using namespace System::Reflection;

namespace TopoGraphicxGIS
{
	namespace Reflection
	{


		public ref class CPropertyInfo : PropertyInfo
		{

			/// <summary>
			/// Gets the first member in the enumerable collection of property info with the specified name.
			/// </summary>
			/// <param name="self"></param>
			/// <param name="name"></param>
			/// <returns></returns>
		public:
			static PropertyInfo ^GetFirst(IEnumerable<PropertyInfo^> ^self, String ^name);

			/// <summary>
			/// Determines whether there is a member with the specified name
			/// </summary>
			/// <param name="self"></param>
			/// <param name="name"></param>
			/// <returns></returns>
			static bool Contains(IEnumerable<PropertyInfo^> ^self, String ^name);


		};
	}
}
