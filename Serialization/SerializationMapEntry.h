#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Serialization { ref class SerializeAttribute; } }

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
// The Initial Developer of this Original Code is Darrel Brown. Created 9/10/2009
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Reflection;

namespace TopoGraphicxGIS
{
	namespace Serialization
	{
		/// <summary>
		/// Contains the information needed to serialize a single property or field.
		/// </summary>
		public ref class SerializationMapEntry
		{
			/// <summary>
			/// The <see cref="FieldInfo"/> or <see cref="PropertyInfo"/> instance for the associated member.
			/// </summary>
		public:
			property MemberInfo ^Member;

			/// <summary>
			/// The attribute that contains more details about how to serialize this member.
			/// </summary>
			property SerializeAttribute ^Attribute;

			/// <summary>
			/// Creates a new SerializationMapEntry instance.
			/// </summary>
			/// <param name="memberInfo">Info about the field or property to serialize.</param>
			/// <param name="attribute">Details about how to serialize this member.</param>
			SerializationMapEntry(MemberInfo ^memberInfo, SerializeAttribute ^attribute);

			/// <summary>
			/// Assigns the constructor argument index of this entry's attribute.
			/// </summary>
			/// <param name="index">The constructor argument index to assign</param>
			SerializationMapEntry ^AsConstructorArgument(int index);

			/// <summary>
			/// Assigns the formatter value of this entry's attribute.
			/// </summary>
			/// <param name="formatterType">The serialization formatter to use for the associated member.</param>
			SerializationMapEntry ^WithFormatterType(Type ^formatterType);

			/// <summary>
			/// Overrides the normal equality test to take into account serialization 
			/// </summary>
			/// <param name="obj"></param>
			/// <returns></returns>
			virtual bool Equals(Object ^obj) override;

			/// <summary>
			/// Returns a numeric hash code austensibly uniquishly controlled by the member and attribute hash code.
			/// </summary>
			/// <returns></returns>
			virtual int GetHashCode() override;
		};
	}
}
