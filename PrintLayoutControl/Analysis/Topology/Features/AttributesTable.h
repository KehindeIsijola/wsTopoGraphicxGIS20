#pragma once

#include "IAttributesTable.h"

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/  Alternately, you can access an earlier version of this content from
// the Net Topology Suite, which is protected by the GNU Lesser Public License
// http://www.gnu.org/licenses/lgpl.html and the sourcecode for the Net Topology Suite
// can be obtained here: http://sourceforge.net/projects/nts.
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from the Net Topology Suite
//
// The Initial Developer to integrate this code into MapWindow 6.0 is Ted Dunsford.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections;
using namespace System::Data;
using namespace System::Diagnostics;
using namespace System::Text;

namespace MapWindow
{
	namespace GoingOut
	{
		/// <summary>
		/// Stores all attributes associated with a single <c>Geometry</c> feature.
		/// </summary>
		[Serializable]
		public ref class AttributesTable : IAttributesTable
		{
		private:
			literal String ^IndexField = "_NTS_ID_";
			static constexpr int IndexValue = 0;

			Hashtable ^attributes = gcnew Hashtable();

			/// <summary>
			/// Initialize a new attribute table.
			/// </summary>
		public:
			AttributesTable();

			/// <summary>
			/// 
			/// </summary>
			property int Count
			{
				virtual int get();
			}

			/// <summary>
			/// Returns a <c>string</c> array containing 
			/// all names of present attributes.
			/// </summary>
			/// <returns></returns>
			virtual array<String^> ^GetNames();

			/// <summary>
			/// Returns a <c>object</c> array containing 
			/// all values of present attributes.
			/// </summary>
			/// <returns></returns>
			virtual array<Object^> ^GetValues();

			/// <summary>
			/// Verifies if attribute specified already exists.
			/// </summary>
			/// <param name="attributeName"></param>
			/// <returns></returns>
			virtual bool Exists(String ^attributeName);

			/// <summary>
			/// Build a field with the given value and add it to attributes table.        
			/// </summary>
			/// <param name="attributeName">Name of the new attribute.</param>        
			/// <param name="attributeValue">Value for attribute (can be null).</param>
			/// <exception cref="ArgumentException">If attribute already exists.</exception>
			virtual void AddAttribute(String ^attributeName, Object ^attributeValue);

			/// <summary>
			/// Delete the specified attribute from the table.
			/// </summary>
			/// <param name="attributeName"></param>       
			virtual void DeleteAttribute(String ^attributeName);

			/// <summary>
			/// Return the <c>System.Type</c> of the specified attribute, 
			/// useful for casting values retrieved with GetValue methods.
			/// </summary>
			/// <param name="attributeName"></param>
			/// <returns></returns>
			virtual Type ^GetType(String ^attributeName);

			/// <summary>
			/// Get the value of the specified attribute.
			/// </summary>
			/// <param name="attributeName"></param>
			/// <returns></returns>
		protected:
			virtual Object ^GetValue(String ^attributeName);

			/// <summary>
			/// Set the value of the specified attribute.
			/// </summary>
			/// <param name="attributeName"></param>
			/// <param name="attributeValue"></param>
			virtual void SetValue(String ^attributeName, Object ^attributeValue);

			/// <summary>
			/// Get / Set the value of the specified attribute.
			/// </summary>
			/// <param name="attributeName"></param>
			/// <returns></returns>
		public:
			property Object ^default[String^]
			{
				virtual Object ^get(String ^attributeName);
				virtual void set(String ^attributeName, Object ^value);
			}
		};
	}
}
