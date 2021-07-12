#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class Descriptor; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 6/2/2009 3:10:43 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Reflection;
//using namespace TopoGraphicxGIS::Reflection;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// CopyBase
		/// </summary>
		public ref class CopyBase : ICloneable
		{
			#pragma region Private Variables

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of CopyBase
			/// </summary>
		protected:
			CopyBase();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Creates a duplicate of this descriptor using MemberwiseClone
			/// </summary>
			/// <returns>A clone of this object as a duplicate</returns>
		public:
			virtual Object ^Clone() sealed = ICloneable::Clone;


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// PropertyInfo returns overridden members as separate entries.  We would rather work with each members
			/// only one time.
			/// </summary>
			/// <param name="allProperties">All the properties, including duplicates created by overridden members</param>
			/// <returns>An Array of PropertyInfo members</returns>
		protected:
			static array<PropertyInfo^> ^DistinctNames(IEnumerable<PropertyInfo^> ^allProperties);

			/// <summary>
			/// This occurs during the Copy method and is overridable by sub-classes
			/// </summary>
			/// <param name="copy">The duplicate descriptor</param>
			virtual void OnCopy(Descriptor ^copy);




			#pragma endregion



		};
	}
}
