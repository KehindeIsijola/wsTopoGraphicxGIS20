#pragma once

#include "CopyBase.h"
#include "IDescriptor.h"
#include  "IMatchable.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
//namespace TopoGraphicxGIS { namespace Drawing { ref class IMatchable; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/29/2009 2:08:58 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::Reflection;
//using namespace TopoGraphicxGIS::Reflection;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// Descriptors are simple classes that are used for storing symbology or other basic characteristics.
		/// They are presumed to be made up of value types and other descriptors, and are expected to be serializable.
		/// This being said, some basic capabilities are supported for randomizing, copying and comparing the
		/// properties of descriptors.
		/// </summary>
		public ref class Descriptor : CopyBase, IDescriptor
		{
			#pragma region Private Variables

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of MatchableObject
			/// </summary>
		protected:
			Descriptor();

			#pragma endregion

			#pragma region Methods



			/// <summary>
			/// For each of the publicly accessible properties found on this object, this attempts
			/// to copy a public property from the source object of the same name, if it can find it.
			/// For each matching property name/type, it will attempt to copy the value.
			/// </summary>
			/// <param name="source">The</param>
		public:
			virtual void CopyProperties(Object ^source) sealed;



			/// <summary>
			/// Compares the properties of this object with the specified IMatchable other.
			/// This does not test every property of other, but does test every property
			/// of this item.  As long as the other item has corresponding properties
			/// for every property on this item, the items are said to match.
			/// The IMatchable interface allows custom definitions of matching.
			/// For collections to match, all of their sub-members must match.
			/// </summary>
			/// <param name="other"></param>
			/// <param name="mismatchedProperties"></param>
			/// <returns></returns>
			virtual bool Matches(IMatchable ^other, /*[System::Runtime::InteropServices::Out]*/ List<String^> ^mismatchedProperties) sealed;

			/// <summary>
			/// The default behavior is to cycle through all the properties of this
			/// object, and call Randomize on any that implement the IRandomizable interface.
			/// </summary>
			/// <param name="generator">The Random seed generator for controling how the random content is created</param>
			virtual void Randomize(Random ^generator) sealed;





			#pragma endregion

			#pragma region Protected Methods


			/// <summary>
			/// This occurs while copying properties from the specified source, and 
			/// is the default handling for subclasses
			/// </summary>
			/// <param name="source"></param>
		protected:
			virtual void OnCopyProperties(Object ^source);

			/// <summary>
			/// This gives sub-classes the chance to directly override, control or otherwise tamper 
			/// with the matching process.  This is also where normal matching is performed,
			/// so to replace it, simply don't call the base.OnMatch method.  To tweak the results,
			/// the base method should be performed first, and the results can then be modified.
			/// </summary>
			/// <param name="other"></param>
			/// <param name="mismatchedProperties"></param>
			/// <returns></returns>
			virtual bool OnMatch(IMatchable ^other, List<String^> ^mismatchedProperties);

			/// <summary>
			/// This allows overrideable behavior that can replace or extend the basic behavior, 
			/// which is to call Randomize on any public properties that are listed as randomizeable.
			/// This does nothing to normal properties or non public members and needs to be overriden
			/// to provide the special case functionality for sub-classes.
			/// </summary>
			/// <param name="generator">The random number generator to be used during randomization</param>
			virtual void OnRandomize(Random ^generator);

			#pragma endregion

			#pragma region Private Functions 

		private:
			static bool Match(Object ^originalValue, Object ^copyValue);






			#pragma endregion
		};
	}
}
