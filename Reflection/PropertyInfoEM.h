#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 6/2/2009 3:29:27 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
//using namespace System::Linq;
//using namespace System::Reflection;
using namespace System::Runtime::CompilerServices;

namespace TopoGraphicxGIS
{
	namespace Reflection
	{


		/// <summary>
		/// PropertyInfoEM
		/// </summary>
		[ExtensionAttribute]
		public ref class PropertyInfoEM sealed abstract
		{

			/// <summary>
			/// Gets the first member in the enumerable collection of property info with the specified name.
			/// </summary>
			/// <param name="self"></param>
			/// <param name="name"></param>
			/// <returns></returns>
		public:
		[ExtensionAttribute()]
		static PropertyInfo ^GetFirst(cli::array<PropertyInfo^> ^self, String ^name);

			/// <summary>
			/// Determines whether there is a member with the specified name
			/// </summary>
			/// <param name="self"></param>
			/// <param name="name"></param>
			/// <returns></returns>
		[ExtensionAttribute()]
		static bool Contains(cli::array<PropertyInfo^> ^self, String ^name);


		};
	}
}
